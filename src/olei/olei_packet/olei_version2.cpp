#include "olei/olei_packet/olei_version2.h"

size_t Olei2Packet::get_size()
{
    return header_size;
}

std::tuple<uint16_t, uint32_t, uint16_t> Olei2Packet::read_header(boost::shared_array<uint8_t> buffer)
{
    // 获取原始指针
    uint8_t* buf = buffer.get();
    if (buf != nullptr) {
        std::memcpy(&header, buf, sizeof(V2Header));
    }
    return std::tuple<uint16_t, uint32_t, uint16_t>(sizeof(V2Header), 0, 0);
}
