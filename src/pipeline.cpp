#include "pipeline.h"
#include "olei/olei_packet/olei_packet.h"
#include <atomic>
#include <iostream>


Pipeline::Pipeline(std::shared_ptr<Writer<OleiPacket>> writer, std::shared_ptr<Reader<OleiPacket>> reader, std::atomic<bool> &net_fail)
  : queue_{ 100 }
  , reader_(reader)
  , writer_(writer)
  , running_(false)
  , net_fail_(net_fail)
{
}

bool Pipeline::start()
{
  if (running_)
    return true;

  if (!writer_->start() || !reader_->start())
  {
    std::cerr << "Unable to establish connection" << std::endl;
    return false;
  }

  running_ = true;
  // shutdown_ = false;
  // ROS_INFO("Starting read-write pipeline!");

  reader_thread_ = std::thread(&Pipeline::run_reader, this);
  writer_thread_ = std::thread(&Pipeline::run_writer, this);
  return true;
}

void Pipeline::terminate()
{
  writer_->stop();
  reader_->stop();

  running_ = false;

  if (reader_thread_.joinable() && writer_thread_.joinable())
  {
    reader_thread_.join();
    writer_thread_.join();
  }
}

bool Pipeline::is_running()
{
    return running_;
}

void Pipeline::run_writer()
{
  std::vector<std::unique_ptr<OleiPacket>> packets;
  while (running_)
  {     
    if (!writer_->get(packets))  // packets are already parsed here
    {
      break;
    }
    for (auto& p : packets)
    {
      if (!queue_.try_enqueue(std::move(p)))
        // RCLCPP_DEBUG(rclcpp::get_logger("pipeline"), "Queue overflow!");
        std::cerr << "Queue overflow!" << std::endl;
    }
    packets.clear();
  }

  running_ = false;
  // notify main thread about network failure
  net_fail_ = true;
}

void Pipeline::run_reader()
{
  std::unique_ptr<OleiPacket> packet;
  while (running_)
  {
    if (!queue_.wait_dequeue_timed(packet, std::chrono::milliseconds(100)))
    {
      // TODO: reader needs to handle if no packet is received
      std::cerr << "No packet received in the last 100 ms" << std::endl;
      continue;
    }
    if (packet)
    {
      reader_->read(std::move(packet));  // here the scans will be published
    }
  }
}
