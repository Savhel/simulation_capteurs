#pragma once

#include <condition_variable>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <vector>
#include <chrono>

#include "config.hpp"
#include "types.hpp"

class Scheduler {
public:
    Scheduler(const SimulationConfig &config, std::function<void()> reset_virtual_times_cb);
    Scheduler(const SimulationConfig &config, std::function<void()> reset_virtual_times_cb,
              std::function<void(const std::string &)> log_callback,
              std::function<void(int)> enqueued_callback = {});

    bool enqueue(Request req);
    std::optional<Request> take(bool running);
    void stop();

private:
    void sortQueueLocked();
    void maybeSwitchPolicyLocked();
    void resetToPriorityLocked(const std::string &raison);
    void log(const std::string &msg) const;

    const SimulationConfig &config_;
    std::function<void()> reset_virtual_times_cb_;
    std::function<void(const std::string &)> log_callback_;
    std::function<void(int)> enqueued_callback_;

    mutable std::mutex mutex_;
    std::vector<Request> queue_;
    std::condition_variable cv_;
    bool shutting_down_{false};
    Policy policy_{Policy::Priority};
    std::chrono::steady_clock::time_point start_time_;
    uint64_t next_sequence_{0};
    std::mutex reset_mutex_;
};
