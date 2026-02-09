#include <cstdint>
#include <array>

// #pragma pack(push, 1) // 强制 1 字节对齐，禁用内存填充

// 对应 VFHeader.msg
struct VFHeader {
    uint16_t magic;              // 0xFEAC
    uint16_t version;            // 0x0301
    uint32_t packet_size;        // Header + Payload
    uint16_t header_size;        // Default 48 bytes
    uint8_t distance_ratio;      // Default 1
    uint8_t types;               // 0x00: dist, 0x01: dist+intens, 0x10: angle+dist
    uint16_t scan_number;        // Scan sequence
    uint16_t packet_number;      // Packet sequence
    uint32_t timestamp_decimal;  // NTP decimal part
    uint32_t timestamp_integer;  // NTP integer part
    uint16_t scan_frequency;     // Speed and direction
    uint16_t num_points_scan;    // Total points in full scan
    uint16_t iutput_status;      // Iutput status (保留原始 msg 文件中的拼写)
    uint16_t output_status;      // Output status
    uint32_t field_status;       // Field status
    uint16_t start_index;        //
    uint16_t end_index;          //
    uint16_t first_index;        //
    uint16_t num_points_packet;  // Points in this packet
    uint32_t status_flags;       //
};

// 对应 V2Header.msg
struct V2Header {
    uint32_t magic;          // 0xFEF0010F (注意 V2 是 uint32)
    uint16_t version;        // 0x0200
    uint8_t distance_ratio;  //
    std::array<uint8_t, 3> brand;
    std::array<uint8_t, 12> vommercial;
    uint16_t internal;        //
    uint16_t hardware;        //
    uint16_t software;        //
    uint32_t timestamp;       // ms or NTP fraction
    uint16_t scan_frequency;  // Speed and direction
    uint8_t safe_status;      //
    uint8_t error_status;     //
    uint32_t status_flags;    //
};

// #pragma pack(pop) // 恢复默认对齐