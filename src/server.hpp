#pragma once

#include <atomic>
#include <chrono>
#include <functional>
#include <thread>

#include "config.hpp"
#include "scheduler.hpp"
#include "statistics.hpp"
#include "types.hpp"

class Server {
public:
    Server(Scheduler &scheduler, Statistics &stats, const SimulationConfig &config,
           std::chrono::steady_clock::time_point start_time);
    Server(Scheduler &scheduler, Statistics &stats, const SimulationConfig &config,
           std::chrono::steady_clock::time_point start_time, std::function<void(const std::string &)> log_callback,
           std::function<void(int)> processed_callback = {}, std::function<void(int)> processing_callback = {});

    void start();
    void stop();

private:
    void run();
    void log(const std::string &line);

    Scheduler &scheduler_;
    Statistics &stats_;
    const SimulationConfig &config_;
    std::chrono::steady_clock::time_point simulation_start_;
    std::atomic<bool> running_{false};
    std::thread worker_;
    std::function<void(const std::string &)> log_callback_;
    std::function<void(int)> processed_callback_;
    std::function<void(int)> processing_callback_;
};
