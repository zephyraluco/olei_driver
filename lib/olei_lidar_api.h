#ifndef OLEI_LIDAR_API_H
#define OLEI_LIDAR_API_H
// #include "communication/tcp_transport.h"
// #include "handle_info.h"
// #include "olei/olei_parser.h"
// #include "pipeline.h"

#include <cstddef>
#include <cstdint>
#ifdef __cplusplus
extern "C" {
#endif
// 定义雷达类型枚举
typedef enum {
    BS = 0,  // Olei 1BS 系列
    VF = 1,  // Olei VF
} Olei_LidarType;

typedef enum {
    TCP = 0,
    UDP = 1
} ConnectionType;
typedef enum {
    A = 0,
    B = 1,
    C = 2
} PacketType;
struct OleiScanConfig {
    Olei_LidarType lidar_type;       // 雷达类型
    ConnectionType connection_type;  // 连接类型
    PacketType packet_type;
    int version = 2;
    bool inverted = false;
    bool ntp = false;
};
typedef struct Olei_Instance_t* OLEI_Handle;
// 定义回调函数类型
typedef void (*OLEI_ScanCallback)(const float* distances, size_t dist_len,
                                  const float* amplitudes, size_t amp_len,
                                  uint64_t timestamp);

/**
 * @brief 初始化 olei 雷达驱动实例
 *
 * @param ip_address 雷达 IP 地址
 * @param port 雷达端口
 * @param params 扫描配置参数
 * @return OLEI_Handle 成功返回句柄，失败返回 NULL
 */
OLEI_Handle olei_lidar_init(const char* ip_address, int port, OleiScanConfig config);

/**
 * @brief 启动雷达数据接收和处理线程
 *
 * @param handle 雷达句柄
 * @return true 启动成功
 * @return false 启动失败
 */
bool olei_lidar_start(OLEI_Handle handle);

/**
 * @brief 停止雷达数据接收
 *
 * @param handle 雷达句柄
 * @return true 停止成功
 * @return false 停止失败
 */
bool olei_lidar_stop(OLEI_Handle handle);

/**
 * @brief 销毁雷达实例并释放资源
 *
 * @param handle 雷达句柄
 */
void olei_lidar_destroy(OLEI_Handle handle);

/**
 * @brief 设置接收数据的回调函数
 *
 * @param handle 雷达句柄
 * @param callback 用户定义的回调函数
 */
void olei_lidar_set_callback(OLEI_Handle handle, OLEI_ScanCallback callback);

#ifdef __cplusplus
}
#include <functional>
using OLEI_ScanCallbackCpp = std::function<void(const std::vector<float>& distances,
                                                const std::vector<float>& intensities,
                                                uint64_t timestamp_sec,float scan_time,float time_increment,float angle_increment)>;

/**
 * @brief 设置 C++ 回调函数 (支持 Lambda, std::bind)
 * @note 此接口接收的数据已经是 float 类型（单位：米）
 */
void olei_lidar_set_callback(OLEI_Handle handle, OLEI_ScanCallbackCpp callback);
#endif

#endif  // OLEI_LIDAR_API_H