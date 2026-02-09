#pragma once

#include <string>

struct HandleInfo
{
  static const int HANDLE_TYPE_TCP = 0;
  static const int HANDLE_TYPE_UDP = 1;

  static const int HANDLE_PACKET_A = 0;
  static const int HANDLE_PACKET_B = 1;
  static const int HANDLE_PACKET_C = 2;

  int version;
  int packet_type;
  int handle_type;
  std::string hostname;
  std::string port;
  std::string handle;
  std::string endpoint;
  bool inverted;
  bool ntp;
};
