#include "MainWindow2.hpp"

#include <QBrush>
#include <QHBoxLayout>
#include <QPen>
#include <QTimer>
#include <cmath>
#include <QLinearGradient>
#include <QPainter>

namespace {
std::vector<QColor> defaultColors() {
    return {QColor("#FF6B6B"), QColor("#4ECDC4"), QColor("#FFD93D"), QColor("#5D54A4"),
            QColor("#8AC926"), QColor("#1982C4"), QColor("#FF9F1C"), QColor("#C77DFF")};
}
} // namespace

MainWindow2::MainWindow2(QWidget *parent)
    : QMainWindow(parent),
      runner_(new SimulationRunner(this)),
      scene_(new QGraphicsScene(this)),
      view_(new QGraphicsView(scene_, this)),
      log_view_(new QPlainTextEdit(this)),
      start_btn_(new QPushButton(tr("Demarrer"), this)),
      stop_btn_(new QPushButton(tr("Arreter"), this)),
      server_item_(nullptr),
      colors_(defaultColors()) {
    setupScene();

    view_->setRenderHint(QPainter::Antialiasing, true);
    view_->setFrameStyle(QFrame::NoFrame);
    QLinearGradient bg(0, -250, 0, 250);
    bg.setColorAt(0.0, QColor("#0f1624"));
    bg.setColorAt(1.0, QColor("#1e2a3a"));
    view_->setBackgroundBrush(bg);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->addWidget(view_, 3);
    log_view_->setReadOnly(true);
    log_view_->setPlaceholderText(tr("Logs..."));
    log_view_->setStyleSheet("background:#0c111b; color:#d7e1f5; font-family: 'Fira Code', monospace; border:1px solid #1f2937; border-radius:6px;");
    layout->addWidget(log_view_, 1);

    auto *buttons = new QHBoxLayout();
    buttons->addStretch();
    start_btn_->setStyleSheet("QPushButton {background:#22c55e; color:#0b131f; font-weight:bold; padding:8px 14px; border-radius:6px;} QPushButton:disabled {background:#2e7d32; color:#6b7280;}");
    stop_btn_->setStyleSheet("QPushButton {background:#ef4444; color:#0b131f; font-weight:bold; padding:8px 14px; border-radius:6px;} QPushButton:disabled {background:#7f1d1d; color:#6b7280;}");
    buttons->addWidget(start_btn_);
    buttons->addWidget(stop_btn_);
    buttons->addStretch();
    stop_btn_->setEnabled(false);
    layout->addLayout(buttons);

    setCentralWidget(central);
    setWindowTitle(tr("Simulation capteurs - Vue animee"));
    resize(900, 700);

    connect(start_btn_, &QPushButton::clicked, this, &MainWindow2::handleStart);
    connect(stop_btn_, &QPushButton::clicked, this, &MainWindow2::handleStop);
    connect(runner_, &SimulationRunner::logMessage, this, &MainWindow2::appendLog);
    connect(runner_, &SimulationRunner::requestEnqueued, this, &MainWindow2::onRequestEnqueued);
    connect(runner_, &SimulationRunner::requestDequeued, this, &MainWindow2::onRequestDequeued);
    connect(runner_, &SimulationRunner::requestProcessed, this, &MainWindow2::onRequestProcessed);
    connect(runner_, &SimulationRunner::simulationStarted, this, &MainWindow2::onSimulationStarted);
    connect(runner_, &SimulationRunner::simulationStopped, this, &MainWindow2::onSimulationStopped);
}

void MainWindow2::setupScene() {
    scene_->setSceneRect(-350, -250, 700, 500);
    server_item_ = new ServerItem();
    server_item_->setPos(0, 80);
    scene_->addItem(server_item_);

    int sensor_count = config_.sensor_count;
    double radius = 220.0;
    sensors_.clear();
    for (int i = 0; i < sensor_count; ++i) {
        double angle = (2 * M_PI * i) / sensor_count;
        QPointF pos(radius * std::cos(angle), radius * std::sin(angle));
        QColor color = colorForSensor(i);
        QString label = labelForSensor(i);
        auto *s = new SensorItem(i + 1, color, label);
        s->setPos(pos);
        scene_->addItem(s);
        sensors_.push_back(s);
    }

    // rail de file d'attente
    double rail_len = 240.0;
    auto *rail = scene_->addLine(QLineF(queue_anchor_, queue_anchor_ + QPointF(rail_len, 0)));
    QPen rail_pen(QColor("#6b7280"), 2, Qt::DashLine);
    rail_pen.setCapStyle(Qt::RoundCap);
    rail->setPen(rail_pen);
}

void MainWindow2::handleStart() {
    // reset scene elements
    for (auto *s : sensors_) {
        if (s) {
            s->update();
        }
    }
    for (auto &q : queue_items_) {
        scene_->removeItem(q.item);
        delete q.item;
    }
    queue_items_.clear();
    server_item_->resetColor();
    runner_->startSimulation(config_);
}

void MainWindow2::handleStop() { runner_->stopSimulation(); }

void MainWindow2::appendLog(const QString &line) { log_view_->appendPlainText(line); }

void MainWindow2::onRequestEnqueued(int sensorId) {
    int idx = sensorId - 1;
    if (idx < 0 || idx >= static_cast<int>(sensors_.size())) {
        return;
    }
    auto *sensor = sensors_[idx];
    addQueueItem(sensorId);
    auto *link = new LinkItem(sensor->scenePos(), queue_anchor_, sensor->color());
    scene_->addItem(link);
    link->start();
}

void MainWindow2::onRequestDequeued(int sensorId) {
    int idx = sensorId - 1;
    if (idx < 0 || idx >= static_cast<int>(sensors_.size())) {
        return;
    }
    QColor c = sensors_[idx]->color();
    removeQueueItem(sensorId);
    auto *link = new LinkItem(queue_anchor_, server_item_->scenePos(), c);
    scene_->addItem(link);
    link->start();
}

void MainWindow2::onRequestProcessed(int sensorId) {
    int idx = sensorId - 1;
    if (idx < 0 || idx >= static_cast<int>(sensors_.size())) {
        return;
    }
    QColor c = sensors_[idx]->color();
    server_item_->setActiveColor(c);
    auto *resp = new LinkItem(server_item_->scenePos(), sensors_[idx]->scenePos(), c);
    scene_->addItem(resp);
    resp->start();
    QTimer::singleShot(static_cast<int>(config_.process_time.count()), this, [this]() { server_item_->resetColor(); });
}

void MainWindow2::onSimulationStarted() {
    start_btn_->setEnabled(false);
    stop_btn_->setEnabled(true);
}

void MainWindow2::onSimulationStopped() {
    start_btn_->setEnabled(true);
    stop_btn_->setEnabled(false);
}

QColor MainWindow2::colorForSensor(int idx) const { return colors_[idx % colors_.size()]; }

QString MainWindow2::labelForSensor(int idx) const { return QString("S%1").arg(idx + 1); }

void MainWindow2::addQueueItem(int sensorId) {
    QColor c = colorForSensor(sensorId - 1);
    QLinearGradient grad(-18, -12, 18, 12);
    grad.setColorAt(0.0, c.lighter(140));
    grad.setColorAt(1.0, c.darker(110));
    auto *item = new QGraphicsRectItem(-18, -12, 36, 24);
    item->setBrush(QBrush(grad));
    QPen pen(QColor("#111827"), 1);
    pen.setCosmetic(true);
    item->setPen(pen);
    scene_->addItem(item);
    queue_items_.push_back({sensorId, item});
    layoutQueue();
}

void MainWindow2::removeQueueItem(int sensorId) {
    // remove first matching id, fallback to first if none matches
    int idx_match = -1;
    for (size_t i = 0; i < queue_items_.size(); ++i) {
        if (queue_items_[i].sensor_id == sensorId) {
            idx_match = static_cast<int>(i);
            break;
        }
    }
    if (idx_match == -1 && !queue_items_.empty()) {
        idx_match = 0;
    }
    if (idx_match >= 0) {
        auto qi = queue_items_[static_cast<size_t>(idx_match)];
        scene_->removeItem(qi.item);
        delete qi.item;
        queue_items_.erase(queue_items_.begin() + idx_match);
        layoutQueue();
    }
}

void MainWindow2::layoutQueue() {
    double spacing = 35.0;
    QPointF base = queue_anchor_;
    for (size_t i = 0; i < queue_items_.size(); ++i) {
        auto *item = queue_items_[i].item;
        item->setPos(base + QPointF(spacing * static_cast<double>(i), 0));
    }
}
