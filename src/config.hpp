#pragma once

#include <chrono>
#include <cstddef>

#include "types.hpp"

struct SimulationConfig {
    int sensor_count{3};
    std::chrono::milliseconds min_interval{std::chrono::milliseconds(400)};
    std::chrono::milliseconds max_interval{std::chrono::milliseconds(1200)};
    std::chrono::milliseconds policy_switch_after{std::chrono::seconds(10)};
    std::chrono::milliseconds idle_reset_after{std::chrono::seconds(5)};
    std::chrono::milliseconds process_time{std::chrono::milliseconds(200)};
    QueueMode queue_mode{QueueMode::Bounded};
    std::size_t bounded_capacity{3};
    std::chrono::milliseconds satisfaction_threshold{std::chrono::milliseconds(200)};
};
