#include "args.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;
using namespace chrono;

SimulationConfig parseArgs(int argc, char **argv) {
    SimulationConfig config;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        auto readInt = [&](int &target) {
            if (i + 1 >= argc) {
                throw runtime_error("Argument manquant pour " + arg);
            }
            target = stoi(argv[++i]);
        };
        auto readSize = [&](size_t &target) {
            if (i + 1 >= argc) {
                throw runtime_error("Argument manquant pour " + arg);
            }
            target = static_cast<size_t>(stoll(argv[++i]));
        };

        if (arg == "--sensors") {
            readInt(config.sensor_count);
        } else if (arg == "--switch-ms") {
            int value;
            readInt(value);
            config.policy_switch_after = milliseconds(value);
        } else if (arg == "--idle-ms") {
            int value;
            readInt(value);
            config.idle_reset_after = milliseconds(value);
        } else if (arg == "--min-ms") {
            int value;
            readInt(value);
            config.min_interval = milliseconds(value);
        } else if (arg == "--max-ms") {
            int value;
            readInt(value);
            config.max_interval = milliseconds(value);
        } else if (arg == "--mode") {
            if (i + 1 >= argc) {
                throw runtime_error("Argument manquant pour --mode");
            }
            string mode = argv[++i];
            if (mode == "bounded") {
                config.queue_mode = QueueMode::Bounded;
            } else if (mode == "dynamic") {
                config.queue_mode = QueueMode::Dynamic;
            } else {
                throw runtime_error("Mode inconnu: " + mode);
            }
        } else if (arg == "--capacity") {
            readSize(config.bounded_capacity);
        } else if (arg == "--process-ms") {
            int value;
            readInt(value);
            config.process_time = milliseconds(value);
        } else if (arg == "--satisfaction-ms") {
            int value;
            readInt(value);
            config.satisfaction_threshold = milliseconds(value);
        }
    }
    if (config.min_interval > config.max_interval) {
        swap(config.min_interval, config.max_interval);
    }
    return config;
}
