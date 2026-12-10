#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <cstddef>

namespace vip {

class FrameAcquisition {
public:
    explicit FrameAcquisition(const std::string& source);
    ~FrameAcquisition();
    bool start();
    void stop();
    bool getFrame(cv::Mat& frame);
    bool isRunning() const { return m_running; }
    bool isFinished() const { return m_finished; }

private:
    void loop();
    void demoLoop();
    bool publishFrame(const cv::Mat& frame);
    void finish();

    std::string m_source;
    cv::VideoCapture m_cap;
    std::thread m_thread;
    std::atomic<bool> m_running{false};
    std::atomic<bool> m_demoMode{false};
    std::atomic<bool> m_finished{false};
    static constexpr std::size_t kMaxQueuedFrames = 64;
    std::deque<cv::Mat> m_frames;
    std::mutex m_mutex;
    std::condition_variable m_framesAvailable;
    std::condition_variable m_queueSpaceAvailable;
};

} // namespace vip
