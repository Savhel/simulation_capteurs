#include "SimulationRunner.hpp"

#include <QString>
#include <utility>

using namespace std;

SimulationRunner::SimulationRunner(QObject *parent) : QObject(parent) {}

void SimulationRunner::startSimulation(const SimulationConfig &config) {
    if (running_) {
        emitLog("Simulation deja en cours.");
        return;
    }
    simulation_ = make_unique<Simulation>(config);
    simulation_->setLogCallback([this](const std::string &line) { emitLog(line); });
    simulation_->setStatsCallback([this](const std::vector<SensorStats> &stats) {
        std::string line = "STATUT: ";
        for (size_t i = 0; i < stats.size(); ++i) {
            const auto &s = stats[i];
            line += "C" + std::to_string(i + 1) + " prod=" + std::to_string(s.produced) + " file=" +
                    std::to_string(s.enqueued) + " rejet=" + std::to_string(s.rejected) + " traite=" +
                    std::to_string(s.processed) + " satisf=" + std::to_string(s.satisfied);
            if (i + 1 < stats.size()) {
                line += " | ";
            }
        }
        emitLog(line);
    });
    simulation_->setEnqueuedCallback([this](int id) { emit requestEnqueued(id); });
    simulation_->setProcessingCallback([this](int id) { emit requestDequeued(id); });
    simulation_->setProcessedCallback([this](int id) { emit requestProcessed(id); });
    simulation_->start();
    running_ = true;
    emit simulationStarted();
    emitLog("Simulation demarree.");
}

void SimulationRunner::stopSimulation() {
    if (!running_) {
        emitLog("Simulation non demarree.");
        return;
    }
    simulation_->stop();
    simulation_.reset();
    running_ = false;
    emit simulationStopped();
    emitLog("Simulation arretee.");
}

void SimulationRunner::emitLog(const std::string &line) {
    emit logMessage(QString::fromStdString(line));
}
