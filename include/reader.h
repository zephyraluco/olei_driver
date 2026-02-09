#pragma once

#include<string>
#include <memory>

// struct ScanConfig
// {
//   bool watchdog = false;
//   uint watchdogtimeout = 0;
//   std::string packet_type = "";
//   int start_angle = -180;
//   int end_angle = 180;
//   int version = 2;
//   float range_min = 0.5;
//   float range_max = 20;
//   uint max_num_points_scan = 0;
//   uint skip_scans = 0;
//   bool inverted = false;
//   bool ntp = false;
// };


template <typename T>
class Reader
{
public:
  virtual void read(std::unique_ptr<T> packet) = 0;
  virtual bool start() = 0;
  virtual bool stop() = 0;
};