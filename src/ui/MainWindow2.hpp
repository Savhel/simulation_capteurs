#pragma once

#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <array>
#include <random>

#include "../config.hpp"
#include "LinkItem.hpp"
#include "SensorItem.hpp"
#include "ServerItem.hpp"
#include "SimulationRunner.hpp"

class MainWindow2 : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow2(QWidget *parent = nullptr);

private slots:
    void handleStart();
    void handleStop();
    void appendLog(const QString &line);
    void onRequestEnqueued(int sensorId);
    void onRequestDequeued(int sensorId);
    void onRequestProcessed(int sensorId);
    void onSimulationStarted();
    void onSimulationStopped();

private:
    void setupScene();
    QColor colorForSensor(int idx) const;
    QString labelForSensor(int idx) const;

    SimulationRunner *runner_;
    QGraphicsScene *scene_;
    QGraphicsView *view_;
    QPlainTextEdit *log_view_;
    QPushButton *start_btn_;
    QPushButton *stop_btn_;
    ServerItem *server_item_;
    std::vector<SensorItem *> sensors_;
    std::vector<QColor> colors_;
    SimulationConfig config_;
    struct QueueVisual {
        int sensor_id;
        QGraphicsRectItem *item;
    };
    std::vector<QueueVisual> queue_items_;
    QPointF queue_anchor_{-140, 80};

    void addQueueItem(int sensorId);
    void removeQueueItem(int sensorId);
    void layoutQueue();
};
