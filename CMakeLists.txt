cmake_minimum_required(VERSION 3.28)
project(olei_driver VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Boost REQUIRED COMPONENTS  thread system)
include_directories(include)

add_library(olei_lidar_api SHARED
    lib/olei_lidar_api.cpp
    src/pipeline.cpp
    src/olei/olei_packet/olei_packet.cpp
    src/olei/olei_packet/olei_vf_packet.cpp
    src/olei/olei_packet/olei_vf_packet_a.cpp
    src/olei/olei_packet/olei_vf_packet_b.cpp
    src/olei/olei_packet/olei_vf_packet_c.cpp
    src/olei/olei_packet/olei_version2_a.cpp
    src/olei/olei_packet/olei_version2.cpp
    src/communication/udp_transport.cpp
    src/communication/tcp_transport.cpp
)
# set_target_properties(olei_lib PROPERTIES
#     INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/lib"
# )
install(TARGETS olei_lidar_api
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/lib/olei_lidar_api.h
    DESTINATION include/olei_driver)
