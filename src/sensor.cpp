#include "sensor.hpp"

#include <random>

using namespace std;
using namespace chrono;

Sensor::Sensor(int id, Scheduler &scheduler, Statistics &stats, const SimulationConfig &config)
    : id_(id), scheduler_(scheduler), stats_(stats), config_(config) {}

void Sensor::start() {
    running_.store(true);
    worker_ = thread(&Sensor::loop, this);
}

void Sensor::stop() { running_.store(false); }

void Sensor::join() {
    if (worker_.joinable()) {
        worker_.join();
    }
}

void Sensor::resetVirtualTime() {
    lock_guard<mutex> lock(vt_mutex_);
    virtual_time_ = 0.0;
}

void Sensor::loop() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> sleep_dist(config_.min_interval.count(), config_.max_interval.count());
    uniform_int_distribution<int> prio_dist(1, 100);

    while (running_.load()) {
        auto sleep_ms = milliseconds(sleep_dist(gen));
        this_thread::sleep_for(sleep_ms);
        if (!running_.load()) {
            break;
        }

        double vt_snapshot = 0.0;
        {
            lock_guard<mutex> lock(vt_mutex_);
            virtual_time_ += static_cast<double>(sleep_ms.count());
            vt_snapshot = virtual_time_;
        }

        Request req;
        req.sensor_id = id_;
        req.priority = prio_dist(gen);
        req.virtual_time = vt_snapshot;

        stats_.recordProduced(id_);
        if (scheduler_.enqueue(req)) {
            stats_.recordEnqueued(id_);
        } else {
            stats_.recordRejected(id_);
        }
    }
}
