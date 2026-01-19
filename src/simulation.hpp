#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <thread>
#include <vector>

#include "config.hpp"
#include "scheduler.hpp"
#include "sensor.hpp"
#include "server.hpp"
#include "statistics.hpp"

class Simulation {
public:
    explicit Simulation(SimulationConfig config);

    void start();
    void stop();
    void setStatsCallback(std::function<void(const std::vector<SensorStats> &)> cb);
    void setLogCallback(std::function<void(const std::string &)> cb);
    void setEnqueuedCallback(std::function<void(int)> cb);
    void setProcessedCallback(std::function<void(int)> cb);
    void setProcessingCallback(std::function<void(int)> cb);

private:
    void resetVirtualTimes();
    void statsLoop();
    void log(const std::string &line);

    SimulationConfig config_;
    Statistics stats_;
    Scheduler scheduler_;
    std::chrono::steady_clock::time_point simulation_start_;
    Server server_;
    std::vector<std::unique_ptr<Sensor>> sensors_;
    std::atomic<bool> running_stats_{false};
    std::thread stats_thread_;
    std::function<void(const std::vector<SensorStats> &)> stats_callback_;
    std::function<void(const std::string &)> log_callback_;
    std::function<void(int)> enqueued_callback_;
    std::function<void(int)> processed_callback_;
    std::function<void(int)> processing_callback_;
};
