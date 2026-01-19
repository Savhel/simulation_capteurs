#pragma once

#include <atomic>
#include <mutex>
#include <thread>

#include "config.hpp"
#include "scheduler.hpp"
#include "statistics.hpp"

class Sensor {
public:
    Sensor(int id, Scheduler &scheduler, Statistics &stats, const SimulationConfig &config);

    void start();
    void stop();
    void join();
    void resetVirtualTime();

private:
    void loop();

    int id_;
    Scheduler &scheduler_;
    Statistics &stats_;
    const SimulationConfig &config_;
    std::atomic<bool> running_{false};
    std::thread worker_;
    double virtual_time_{0.0};
    std::mutex vt_mutex_;
};
