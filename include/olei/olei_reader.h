#pragma once
#include "handle_info.h"
#include "olei/olei_packet/olei_packet.h"
#include "olei/olei_packet/olei_vf_packet_a.h"
#include "olei/olei_packet/olei_vf_packet_b.h"
#include "olei/olei_packet/olei_vf_packet_c.h"
#include "olei/olei_packet/olei_version2_a.h"
#include "reader.h"
#include <cmath>
#include <cstdint>
#include <iostream>
#include <memory>

struct LaserScanMsg {
    // 对应 std_msgs/Header
    uint64_t timestamp;  // 使用 double 存储时间（秒），或者使用 uint64_t 存储纳秒
    // 对应 sensor_msgs/LaserScan 字段
    float scan_time;
    float angle_increment;
    float time_increment;
    float angle_min;
    float angle_max;
    float range_min;
    float range_max;

    std::vector<float> ranges;
    std::vector<float> intensities;

    // 构造函数，初始化必要的默认值
    LaserScanMsg() : scan_time(0), angle_increment(0),
                     angle_min(0), angle_max(0) {}
};
class OleiReader : public Reader<OleiPacket> {
public:
    OleiReader(std::function<void(const LaserScanMsg&)> publish_func, std::shared_ptr<HandleInfo> info)
        : publish_scan(publish_func), info_(info) {
        // 预分配环形缓冲区
        ring_buffer_.reserve(5);
        for (int i = 0; i < 5; ++i) {
            ring_buffer_.push_back(std::make_shared<LaserScanMsg>());
        }
        };
    virtual void read(std::unique_ptr<OleiPacket> packet);
    virtual bool start() {
        return true;
    }
    virtual bool stop() {
        return true;
    }
    void read(OleiVFPacket_A& packet) ;
    void read(OleiVFPacket_B& packet) ;
    void read(OleiVFPacket_C& packet) ;
    void read(Olei2Packet_A& packet) ;

    template <typename T>
    void to_msg_queue(T& packet, uint16_t layer_idx = 0, int layer_inclination = 0);

    template <typename T>
    void to_msg_queue2(T& packet, uint16_t layer_idx = 0, int layer_inclination = 0);

private:

    uint16_t azimuthLast_ = 0;
    // std::shared_ptr<ScanConfig> config_;

    // 环形缓冲区用于存储 LaserScanMsg 对象
    std::vector<std::shared_ptr<LaserScanMsg>> ring_buffer_;
    int ring_index_ = 0;

    // 回调函数用于发布扫描数据
    std::function<void(const LaserScanMsg&)> publish_scan;
    std::shared_ptr<HandleInfo> info_;
};

template <typename T>
void OleiReader::to_msg_queue(T& packet, uint16_t layer_idx, int layer_inclination) {
    // // 计算当前包的数据量
    // int actual_num = packet.header.end_index - packet.header.start_index;

    // // 1. 维护队列大小 (垃圾回收)
    // // 如果存储的是对象，pop_front 会自动析构对象，释放 vector 内存
    // if (d_queue_.size() > 5) {
    //     d_queue_.pop_front();
    // }

    // // 2. 检测到新的一圈扫描 (New Scan Started)
    // if (current_id > packet.header.first_index) {
    //     uint16_t frequency = packet.header.scan_frequency & 32767;
    //     const auto scan_time_sec = (1.0 / frequency) * 60;

    //     // 【修改点】：直接在队列尾部构造一个新对象
    //     d_queue_.emplace_back();
    //     LaserScanMsg& new_msg = d_queue_.back();  // 获取引用

    //     // 填充头部信息
    //     // 时间戳处理需要根据你的 LaserScanMsg 结构调整，这里假设存 double
    //     double pkt_time = packet.last_acquired_point_stamp;
    //     new_msg.timestamp = pkt_time - scan_time_sec;

    //     new_msg.scan_time = static_cast<float>(scan_time_sec);
    //     new_msg.angle_increment = (360.0 / packet.header.num_points_scan) * M_PI / 180.0;
    //     new_msg.time_increment = new_msg.scan_time / (float)packet.header.num_points_scan;
    //     new_msg.angle_min = packet.header.start_index * new_msg.angle_increment - M_PI;
    //     new_msg.angle_max = packet.header.end_index * new_msg.angle_increment - M_PI;
    //     new_msg.range_min = config_->range_min;
    //     new_msg.range_max = config_->range_max;

    //     // 预分配 vector 空间
    //     new_msg.ranges.resize(actual_num);
    //     if (!packet.intensity.empty())
    //         new_msg.intensities.resize(actual_num);

    //     idx = 0;  // 重置填充索引
    // }

    // // 更新上一包的索引记录
    // current_id = packet.header.first_index;

    // // 3. 安全检查：如果队列为空（说明还没收到这一帧的第一个包），直接返回
    // // 【修改点】：替代了原来的 if (!msg) return;
    // if (d_queue_.empty())
    //     return;

    // // 获取当前正在填充的消息引用
    // // 【修改点】：使用引用操作，而不是指针
    // LaserScanMsg& msg = d_queue_.back();

    // // 4. 填充数据
    // for (int i = 0; i < packet.header.num_points_packet; i++) {
    //     if (idx >= actual_num)
    //         break;

    //     float data;
    //     if (packet.distance[i] == 0xFFFFFFFF)
    //         data = std::numeric_limits<float>::quiet_NaN();
    //     else
    //         data = packet.distance[i] / 1000.0f;

    //     // 确保 vector 大小足够（处理动态扩容或异常情况）
    //     if (idx >= msg.ranges.size())
    //         msg.ranges.resize(idx + 1);

    //     msg.ranges[idx] = data;

    //     if (!packet.intensity.empty()) {
    //         if (idx >= msg.intensities.size())
    //             msg.intensities.resize(idx + 1);
    //         msg.intensities[idx] = packet.intensity[i];
    //     }
    //     idx++;
    // }

    // // 5. 帧完整性检查与发布
    // if (actual_num == idx) {
    //     // 时间戳校正
    //     if (config_->ntp) {
    //         // 假设 timestamp 是 double，需要自行转换 NTP 格式
    //         // msg.timestamp = ...
    //     } else {
    //         // msg.timestamp = ... (当前系统时间)
    //     }

    //     // 倒置处理
    //     if (config_->inverted) {
    //         std::reverse(msg.ranges.begin(), msg.ranges.end());
    //         if (!msg.intensities.empty())
    //             std::reverse(msg.intensities.begin(), msg.intensities.end());
    //     }

    //     // 【修改点】：发布函数需要适配 LaserScanMsg 类型
    //     // publish_scan(msg);
    //     // TODO: 实现 publish_scan 函数
    //     publish_scan(msg);
    //     // 移除已处理的消息
    //     d_queue_.pop_back();
    //     idx = 0;
    // }
}

template <typename T>
void OleiReader::to_msg_queue2(T& packet, uint16_t layer_idx, int layer_inclination) {
    
    // azimuthNow_ = packet.angle[0];
    // 检测新一圈扫描的开始
    if (azimuthLast_ > packet.angle[0]) {
        if (info_->inverted) {
            // 倒置处理
            std::reverse(ring_buffer_[ring_index_]->ranges.begin(), ring_buffer_[ring_index_]->ranges.end());
            if (!ring_buffer_[ring_index_]->intensities.empty()) {
                std::reverse(ring_buffer_[ring_index_]->intensities.begin(), ring_buffer_[ring_index_]->intensities.end());
            }
        }
        publish_scan(*ring_buffer_[ring_index_]);
        ring_index_ = (ring_index_ + 1) % ring_buffer_.size();
        auto& msg = ring_buffer_[ring_index_];

        uint16_t frequency = packet.header.scan_frequency & 32767;
        const auto scan_time_sec = (1.0 / frequency) * 60;
        // double pkt_time = packet.header.timestamp / 1000.0;
        msg->timestamp = packet.last_acquired_point_stamp;
        msg->scan_time = static_cast<float>(scan_time_sec);
        msg->angle_increment = (packet.angle[10] - packet.angle[0]) * M_PI / 180000.0;
        msg->time_increment = msg->scan_time / msg->ranges.size();
        msg->angle_min = packet.angle[0] * M_PI / 18000.0 - M_PI;
        msg->angle_max = packet.angle[0] * M_PI / 18000.0 - M_PI + msg->angle_increment * msg->ranges.size();
        msg->range_min = 0.0f;
        msg->range_max = 50.0f;
        msg->ranges.clear();
        msg->intensities.clear();
    }

    azimuthLast_ = packet.angle[0];
    auto& current_msg = ring_buffer_[ring_index_];
    // 填充数据
    for (size_t i = 0; i < packet.distance.size(); ++i) {
        //大于等于 等于 0xFF00，则表示本数据块无效， ，则表示本数据块无效， 必须忽略
        if (packet.angle[i]>0xFF00) {
            break;
        }
        float data;
        if (packet.distance[i] == 0xFFFFFFFF) {
            data = std::numeric_limits<float>::quiet_NaN();
        } else {
            data = packet.distance[i] / 1000.0f;
        }
        current_msg->ranges.push_back(data);
        if (!packet.intensity.empty()) {
            current_msg->intensities.push_back(packet.intensity[i]);
        }
    }

}

inline void OleiReader::read(std::unique_ptr<OleiPacket> packet) {
    if (info_->version == 2) {
        read(*static_cast<Olei2Packet_A*>(packet.get()));
    }else{
        if (info_->packet_type == HandleInfo::HANDLE_PACKET_A) {
            read(*static_cast<OleiVFPacket_A*>(packet.get()));
        } else if (info_->packet_type == HandleInfo::HANDLE_PACKET_B) {
            read(*static_cast<OleiVFPacket_B*>(packet.get()));
        } else if (info_->packet_type == HandleInfo::HANDLE_PACKET_C) {
            read(*static_cast<OleiVFPacket_C*>(packet.get()));
        } else {
            // 未知包类型处理
            std::cerr << "Unknown packet type received!" << std::endl;
        }
    }
}

inline void OleiReader::read(OleiVFPacket_A& packet) {
    // 处理 OleiVFPacket_A 数据包
    to_msg_queue(packet);
}

inline void OleiReader::read(OleiVFPacket_B& packet) {
    to_msg_queue<OleiVFPacket_B>(packet);
}

inline void OleiReader::read(OleiVFPacket_C& packet) {
    to_msg_queue<OleiVFPacket_C>(packet);
}

inline void OleiReader::read(Olei2Packet_A& packet) {
    to_msg_queue2<Olei2Packet_A>(packet);
}