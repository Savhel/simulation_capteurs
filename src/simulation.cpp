#include "simulation.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;
using namespace chrono;

Simulation::Simulation(SimulationConfig config)
    : config_(config),
      stats_(config.sensor_count),
      scheduler_(config_, [this]() { resetVirtualTimes(); },
                 [this](const std::string &line) { log(line); },
                 [this](int id) {
                     if (enqueued_callback_) {
                         enqueued_callback_(id);
                     }
                 }),
      simulation_start_(steady_clock::now()),
      server_(scheduler_, stats_, config_, simulation_start_,
              [this](const std::string &line) { log(line); },
              [this](int id) {
                  if (processed_callback_) {
                      processed_callback_(id);
                  }
              },
              [this](int id) {
                  if (processing_callback_) {
                      processing_callback_(id);
                  }
              }) {
    for (int i = 1; i <= config_.sensor_count; ++i) {
        sensors_.emplace_back(make_unique<Sensor>(i, scheduler_, stats_, config_));
    }
}

void Simulation::start() {
    server_.start();
    for (auto &sensor : sensors_) {
        sensor->start();
    }
    stats_thread_ = thread(&Simulation::statsLoop, this);
}

void Simulation::stop() {
    for (auto &sensor : sensors_) {
        sensor->stop();
    }
    for (auto &sensor : sensors_) {
        sensor->join();
    }
    server_.stop();
    running_stats_.store(false);
    if (stats_thread_.joinable()) {
        stats_thread_.join();
    }

    auto snapshot = stats_.snapshot();
    log("===== BILAN FINAL =====");
    int total_prod = 0, total_enqueued = 0, total_rejected = 0, total_processed = 0, total_satisfied = 0;
    double total_wait = 0.0;
    for (size_t i = 0; i < snapshot.size(); ++i) {
        const auto &s = snapshot[i];
        double moyenne_attente = s.processed > 0 ? (s.total_wait_ms / s.processed) : 0.0;
        double satisfaction = s.processed > 0 ? (static_cast<double>(s.satisfied) * 100.0 / s.processed) : 0.0;
        std::ostringstream oss;
        oss << "Capteur " << (i + 1) << " | prod=" << s.produced << " | file=" << s.enqueued << " | rejet="
            << s.rejected << " | traite=" << s.processed << " | attente_moy=" << fixed << setprecision(1)
            << moyenne_attente << " ms | satisfaction=" << fixed << setprecision(1) << satisfaction << "%";
        log(oss.str());
        total_prod += s.produced;
        total_enqueued += s.enqueued;
        total_rejected += s.rejected;
        total_processed += s.processed;
        total_satisfied += s.satisfied;
        total_wait += s.total_wait_ms;
    }
    double attente_globale = total_processed > 0 ? (total_wait / total_processed) : 0.0;
    double satisfaction_globale =
        total_processed > 0 ? (static_cast<double>(total_satisfied) * 100.0 / total_processed) : 0.0;
    std::ostringstream global;
    global << "------- Global -------\n";
    global << "Prod total=" << total_prod << " | enfile=" << total_enqueued << " | rejet=" << total_rejected
           << " | traite=" << total_processed << " | attente_moy_globale=" << fixed << setprecision(1)
           << attente_globale << " ms | satisfaction_globale=" << fixed << setprecision(1) << satisfaction_globale
           << "%\n";
    global << "======================";
    log(global.str());
}

void Simulation::setStatsCallback(std::function<void(const std::vector<SensorStats> &)> cb) {
    stats_callback_ = std::move(cb);
}

void Simulation::setLogCallback(std::function<void(const std::string &)> cb) { log_callback_ = std::move(cb); }

void Simulation::setEnqueuedCallback(std::function<void(int)> cb) { enqueued_callback_ = std::move(cb); }

void Simulation::setProcessedCallback(std::function<void(int)> cb) { processed_callback_ = std::move(cb); }

void Simulation::setProcessingCallback(std::function<void(int)> cb) { processing_callback_ = std::move(cb); }

void Simulation::resetVirtualTimes() {
    for (auto &sensor : sensors_) {
        sensor->resetVirtualTime();
    }
}

void Simulation::statsLoop() {
    running_stats_.store(true);
    while (running_stats_.load()) {
        this_thread::sleep_for(seconds(4));
        auto snapshot = stats_.snapshot();
        log("===== STATISTIQUES =====");
        for (size_t i = 0; i < snapshot.size(); ++i) {
            const auto &s = snapshot[i];
            double moyenne_attente = s.processed > 0 ? (s.total_wait_ms / s.processed) : 0.0;
            double satisfaction =
                s.processed > 0 ? (static_cast<double>(s.satisfied) * 100.0 / s.processed) : 0.0;
            std::ostringstream oss;
            oss << "Capteur " << (i + 1) << " | prod=" << s.produced << " | file=" << s.enqueued
                << " | rejet=" << s.rejected << " | traite=" << s.processed << " | attente_moy=" << fixed
                << setprecision(1) << moyenne_attente << " ms | satisfaction=" << fixed << setprecision(1)
                << satisfaction << "%";
            log(oss.str());
        }
        if (stats_callback_) {
            stats_callback_(snapshot);
        }
        log("========================");
    }
}

void Simulation::log(const std::string &line) {
    if (log_callback_) {
        log_callback_(line);
    } else {
        std::cout << line << '\n';
    }
}
