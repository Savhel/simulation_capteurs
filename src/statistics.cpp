#include "statistics.hpp"

#include <stdexcept>

Statistics::Statistics(int count) : per_sensor_(count) {}

void Statistics::recordProduced(int id) {
    std::lock_guard<std::mutex> lock(mutex_);
    per_sensor_.at(index(id)).produced++;
}

void Statistics::recordEnqueued(int id) {
    std::lock_guard<std::mutex> lock(mutex_);
    per_sensor_.at(index(id)).enqueued++;
}

void Statistics::recordRejected(int id) {
    std::lock_guard<std::mutex> lock(mutex_);
    per_sensor_.at(index(id)).rejected++;
}

void Statistics::recordProcessed(int id, double wait_ms, std::chrono::milliseconds satisfaction_threshold) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto &stats = per_sensor_.at(index(id));
    stats.processed++;
    stats.total_wait_ms += wait_ms;
    if (wait_ms <= static_cast<double>(satisfaction_threshold.count())) {
        stats.satisfied++;
    }
}

std::vector<SensorStats> Statistics::snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return per_sensor_;
}

std::size_t Statistics::index(int id) {
    return static_cast<std::size_t>(id - 1);
}
