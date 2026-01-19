#pragma once

#include <chrono>
#include <mutex>
#include <vector>

struct SensorStats {
    int produced{0};
    int enqueued{0};
    int rejected{0};
    int processed{0};
    double total_wait_ms{0.0};
    int satisfied{0};
};

class Statistics {
public:
    explicit Statistics(int count);

    void recordProduced(int id);
    void recordEnqueued(int id);
    void recordRejected(int id);
    void recordProcessed(int id, double wait_ms, std::chrono::milliseconds satisfaction_threshold);

    std::vector<SensorStats> snapshot() const;

private:
    static std::size_t index(int id);

    mutable std::mutex mutex_;
    std::vector<SensorStats> per_sensor_;
};
