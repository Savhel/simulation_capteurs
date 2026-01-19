#pragma once

#include <QObject>
#include <QString>

#include "../simulation.hpp"

class SimulationRunner : public QObject {
    Q_OBJECT

public:
    explicit SimulationRunner(QObject *parent = nullptr);

public slots:
    void startSimulation(const SimulationConfig &config);
    void stopSimulation();

signals:
    void logMessage(const QString &message);
    void simulationStarted();
    void simulationStopped();
    void requestEnqueued(int sensorId);
    void requestDequeued(int sensorId);
    void requestProcessed(int sensorId);

private:
    void emitLog(const std::string &line);

    std::unique_ptr<Simulation> simulation_;
    bool running_{false};
};
