#include "server.hpp"

#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>

using namespace std;
using namespace chrono;

Server::Server(Scheduler &scheduler, Statistics &stats, const SimulationConfig &config,
               steady_clock::time_point start_time)
    : Server(scheduler, stats, config, start_time, nullptr) {}

Server::Server(Scheduler &scheduler, Statistics &stats, const SimulationConfig &config,
               steady_clock::time_point start_time, function<void(const string &)> log_callback,
               function<void(int)> processed_callback, function<void(int)> processing_callback)
    : scheduler_(scheduler), stats_(stats), config_(config), simulation_start_(start_time),
      log_callback_(move(log_callback)), processed_callback_(move(processed_callback)),
      processing_callback_(move(processing_callback)) {}

void Server::start() {
    running_.store(true);
    worker_ = thread(&Server::run, this);
}

void Server::stop() {
    running_.store(false);
    scheduler_.stop();
    if (worker_.joinable()) {
        worker_.join();
    }
}

void Server::run() {
    while (running_.load()) {
        optional<Request> maybe = scheduler_.take(running_.load());
        if (!maybe.has_value()) {
            continue;
        }
        const Request &req = *maybe;
        auto arrive_ms = duration_cast<milliseconds>(req.arrival - simulation_start_).count();
        auto wait_ms = duration_cast<milliseconds>(steady_clock::now() - req.arrival).count();
        std::ostringstream oss;
        oss << "[SERVEUR] Capteur " << req.sensor_id << " traite (priorite=" << req.priority << ", TV=" << fixed
            << setprecision(1) << req.virtual_time << ", t_arr=" << arrive_ms << " ms, attente=" << wait_ms << " ms)";
        log(oss.str());
        if (processing_callback_) {
            processing_callback_(req.sensor_id);
        }
        this_thread::sleep_for(config_.process_time);
        stats_.recordProcessed(req.sensor_id, static_cast<double>(wait_ms), config_.satisfaction_threshold);
        if (processed_callback_) {
            processed_callback_(req.sensor_id);
        }
    }
}

void Server::log(const string &line) {
    if (log_callback_) {
        log_callback_(line);
    } else {
        cout << line << '\n';
    }
}
