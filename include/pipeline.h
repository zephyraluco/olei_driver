#pragma once

#include <chrono>
#include <condition_variable>
#include <functional>
#include <thread>
#include <vector>
#include <memory>
#include "queue/readerwriterqueue.h"
#include "writer.h"
#include "reader.h"

class OleiPacket;

class Pipeline
{
public:
  Pipeline(std::shared_ptr<Writer<OleiPacket>> writer, std::shared_ptr<Reader<OleiPacket>> reader, std::atomic<bool>& net_fail);

  bool start();

  void terminate();

  bool is_running();

private:
  moodycamel::BlockingReaderWriterQueue<std::unique_ptr<OleiPacket>> queue_;  // the queue basically stored scan data
  std::shared_ptr<Reader<OleiPacket>> reader_;
  std::shared_ptr<Writer<OleiPacket>> writer_;
  std::atomic<bool> running_;
  std::thread reader_thread_, writer_thread_;

  std::atomic<bool>& net_fail_;

  void run_writer();

  void run_reader();
};
