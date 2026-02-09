// #include"olei/olei_writer.h"
#include "olei_lidar_api.h"
#include "communication/tcp_transport.h"
#include "communication/udp_transport.h"
#include "handle_info.h"
#include "olei/olei_parser.h"
#include "olei/olei_reader.h"
#include "olei/olei_writer.h"
#include "parser.h"
#include "pipeline.h"
#include "reader.h"
#include <iostream>

struct Olei_Instance_t {
    // PacketType packet_type;
    std::shared_ptr<HandleInfo> info_;
    // std::shared_ptr<OleiScanConfig> config_;
    // std::unique_ptr<Transport> transport_;
    std::unique_ptr<Pipeline> pipeline_;
    std::atomic<bool> net_fail_;
    std::function<void(const LaserScanMsg&)> callback_;
};

OLEI_Handle olei_lidar_init(const char* ip_address, int port, OleiScanConfig config) {
    // 创建内部实例
    Olei_Instance_t* handle = new Olei_Instance_t();
    handle->info_ = std::make_shared<HandleInfo>();
    handle->info_->hostname = ip_address;
    handle->info_->port = std::to_string(port);
    handle->info_->inverted = config.inverted;
    handle->info_->ntp = config.ntp;

    if (config.connection_type == TCP) {
        handle->info_->handle_type = HandleInfo::HANDLE_TYPE_TCP;
    } else if (config.connection_type == UDP) {
        handle->info_->handle_type = HandleInfo::HANDLE_TYPE_UDP;
    } else {
        throw std::runtime_error("Unsupported connection type");
    }
    if (config.packet_type == A) {
        handle->info_->packet_type = HandleInfo::HANDLE_PACKET_A;
    } else if (config.packet_type == B) {
        handle->info_->packet_type = HandleInfo::HANDLE_PACKET_B;
    } else if (config.packet_type == C) {
        handle->info_->packet_type = HandleInfo::HANDLE_PACKET_C;
    } else {
        throw std::runtime_error("Unsupported packet type");
    }
    handle->net_fail_ = false;
    handle->info_->version = config.version;
    return handle;
}

bool olei_lidar_start(OLEI_Handle handle) {
    std::shared_ptr<Parser<OleiPacket>> parser;
    std::shared_ptr<Reader<OleiPacket>> reader;
    std::shared_ptr<Writer<OleiPacket>> writer;

    std::unique_ptr<Transport> transport;

    if (handle->info_->handle_type == HandleInfo::HANDLE_TYPE_TCP) {
        transport = std::make_unique<TCPTransport>(handle->info_->hostname);
        transport->set_port(handle->info_->port);
    } else if (handle->info_->handle_type == HandleInfo::HANDLE_TYPE_UDP) {
        transport = std::make_unique<UDPTransport>(handle->info_->hostname, handle->info_->port);
        handle->info_->endpoint = transport->get_host_ip();
        handle->info_->port = transport->get_port();
    }
    if (handle->info_->version == 3) {
        std::cout << "PacketType is: " << handle->info_->packet_type << std::endl;
        if (handle->info_->packet_type == HandleInfo::HANDLE_PACKET_A) {
            parser = std::unique_ptr<Parser<OleiPacket>>(new OleiVFPacket_A_Parser);
        } else if (handle->info_->packet_type == HandleInfo::HANDLE_PACKET_B) {
            parser = std::unique_ptr<Parser<OleiPacket>>(new OleiVFPacket_B_Parser);
        } else if (handle->info_->packet_type == HandleInfo::HANDLE_PACKET_C) {
            parser = std::unique_ptr<Parser<OleiPacket>>(new OleiVFPacket_C_Parser);
        }
    } else if (handle->info_->version == 2) {
        parser = std::unique_ptr<Parser<OleiPacket>>(new Olei2Packet_A_Parser);
    }
    if (!parser) {
        return false;
    }
    reader = std::shared_ptr<Reader<OleiPacket>>(new OleiReader(handle->callback_, handle->info_));
    writer = std::shared_ptr<Writer<OleiPacket>>(new OleiWriter<OleiPacket>(std::move(transport), parser));

    handle->pipeline_ = std::make_unique<Pipeline>(writer, reader, handle->net_fail_);
    handle->pipeline_->start();
    return true;
}
bool olei_lidar_stop(OLEI_Handle handle) {
    if (handle && handle->pipeline_) {
        handle->pipeline_->terminate();
        return true;
    }
    return false;
}

void olei_lidar_destroy(OLEI_Handle handle) {
    if (handle) {
        olei_lidar_stop(handle);
        delete handle;
    }
}

void olei_lidar_set_callback(OLEI_Handle handle, OLEI_ScanCallback callback) {
    if (handle) {
        handle->callback_ = [callback](const LaserScanMsg& msg) {
            callback(msg.ranges.data(), msg.ranges.size(),
                     msg.intensities.data(), msg.intensities.size(),
                     msg.timestamp);
        };
    }
}

void olei_lidar_set_callback(OLEI_Handle handle, OLEI_ScanCallbackCpp callback) {
    if (handle) {
        handle->callback_ = [callback](const LaserScanMsg& msg) {
            callback(msg.ranges,msg.intensities,msg.timestamp, msg.scan_time, msg.time_increment, msg.angle_increment);
        };
    }
}