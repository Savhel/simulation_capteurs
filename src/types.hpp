#pragma once

#include <chrono>
#include <cstdint>

enum class Policy { Priority, VirtualTime };
enum class QueueMode { Bounded, Dynamic };

struct Request {
    int sensor_id{0};
    int priority{0};
    double virtual_time{0.0};
    std::chrono::steady_clock::time_point arrival{};
    uint64_t sequence{0};
};
