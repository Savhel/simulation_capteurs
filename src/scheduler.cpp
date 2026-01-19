#include "scheduler.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

using namespace std;
using namespace chrono;

Scheduler::Scheduler(const SimulationConfig &config, function<void()> reset_virtual_times_cb)
    : Scheduler(config, move(reset_virtual_times_cb), nullptr) {}

Scheduler::Scheduler(const SimulationConfig &config, function<void()> reset_virtual_times_cb,
                     function<void(const string &)> log_callback, function<void(int)> enqueued_callback)
    : config_(config),
      reset_virtual_times_cb_(move(reset_virtual_times_cb)),
      log_callback_(move(log_callback)),
      enqueued_callback_(move(enqueued_callback)),
      start_time_(steady_clock::now()) {}

bool Scheduler::enqueue(Request req) {
    unique_lock<mutex> lock(mutex_);

    if (shutting_down_) {
        return false;
    }

    if (config_.queue_mode == QueueMode::Bounded && queue_.size() >= config_.bounded_capacity) {
        return false;
    }

    req.sequence = next_sequence_++;
    req.arrival = steady_clock::now();
    maybeSwitchPolicyLocked();
    queue_.push_back(move(req));
    sortQueueLocked();
    if (enqueued_callback_) {
        enqueued_callback_(req.sensor_id);
    }
    lock.unlock();
    cv_.notify_one();
    return true;
}

optional<Request> Scheduler::take(bool running) {
    unique_lock<mutex> lock(mutex_);
    while (queue_.empty()) {
        if (!running || shutting_down_) {
            return nullopt;
        }

        bool ready = cv_.wait_for(lock, config_.idle_reset_after, [this]() { return !queue_.empty() || shutting_down_; });

        if (!ready) {
            if (policy_ == Policy::VirtualTime) {
                resetToPriorityLocked("inactivite");
            }
            continue;
        }
        if (shutting_down_ && queue_.empty()) {
            return nullopt;
        }
    }

    Request req = queue_.front();
    queue_.erase(queue_.begin());
    return req;
}

void Scheduler::stop() {
    lock_guard<mutex> lock(mutex_);
    shutting_down_ = true;
    cv_.notify_all();
}

void Scheduler::sortQueueLocked() {
    Policy current = policy_;
    stable_sort(queue_.begin(), queue_.end(), [current](const Request &lhs, const Request &rhs) {
        if (current == Policy::Priority) {
            if (lhs.arrival == rhs.arrival) {
                if (lhs.priority == rhs.priority) {
                    return lhs.sequence < rhs.sequence;
                }
                return lhs.priority > rhs.priority;
            }
            return lhs.arrival < rhs.arrival;
        }

        if (lhs.virtual_time == rhs.virtual_time) {
            if (lhs.arrival == rhs.arrival) {
                return lhs.sequence < rhs.sequence;
            }
            return lhs.arrival < rhs.arrival;
        }
        return lhs.virtual_time < rhs.virtual_time;
    });
}

void Scheduler::maybeSwitchPolicyLocked() {
    if (policy_ == Policy::VirtualTime) {
        return;
    }
    if (steady_clock::now() - start_time_ >= config_.policy_switch_after) {
        policy_ = Policy::VirtualTime;
        sortQueueLocked();
        log("[SCHEDULER] Passage a la priorite par temps virtuel.");
    }
}

void Scheduler::resetToPriorityLocked(const string &raison) {
    if (policy_ == Policy::Priority) {
        return;
    }
    log("[SCHEDULER] Retour a la priorite classique (" + raison + ").");
    policy_ = Policy::Priority;
    start_time_ = steady_clock::now();
    if (reset_virtual_times_cb_) {
        lock_guard<mutex> unlock_guard(reset_mutex_);
        reset_virtual_times_cb_();
    }
    for (auto &req : queue_) {
        req.virtual_time = 0.0;
    }
    sortQueueLocked();
}

void Scheduler::log(const string &msg) const {
    if (log_callback_) {
        log_callback_(msg);
    } else {
        cout << msg << '\n';
    }
}
