#include "MainWindow.hpp"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), runner_(new SimulationRunner(this)) {
    setupUi();

    connect(start_btn_, &QPushButton::clicked, this, &MainWindow::handleStart);
    connect(stop_btn_, &QPushButton::clicked, this, &MainWindow::handleStop);
    connect(runner_, &SimulationRunner::logMessage, this, &MainWindow::appendLog);
    connect(runner_, &SimulationRunner::simulationStarted, this, &MainWindow::onSimulationStarted);
    connect(runner_, &SimulationRunner::simulationStopped, this, &MainWindow::onSimulationStopped);
}

void MainWindow::setupUi() {
    auto *central = new QWidget(this);
    auto *main_layout = new QVBoxLayout(central);

    auto *form = new QFormLayout();

    sensors_spin_ = new QSpinBox(this);
    sensors_spin_->setRange(1, 64);
    sensors_spin_->setValue(3);
    form->addRow(tr("Capteurs"), sensors_spin_);

    min_ms_spin_ = new QSpinBox(this);
    min_ms_spin_->setRange(1, 10000);
    min_ms_spin_->setValue(400);
    form->addRow(tr("Min (ms)"), min_ms_spin_);

    max_ms_spin_ = new QSpinBox(this);
    max_ms_spin_->setRange(1, 10000);
    max_ms_spin_->setValue(1200);
    form->addRow(tr("Max (ms)"), max_ms_spin_);

    switch_ms_spin_ = new QSpinBox(this);
    switch_ms_spin_->setRange(100, 60000);
    switch_ms_spin_->setValue(10000);
    form->addRow(tr("Switch politique (ms)"), switch_ms_spin_);

    idle_ms_spin_ = new QSpinBox(this);
    idle_ms_spin_->setRange(100, 60000);
    idle_ms_spin_->setValue(5000);
    form->addRow(tr("Reset inactivite (ms)"), idle_ms_spin_);

    mode_combo_ = new QComboBox(this);
    mode_combo_->addItem(tr("Bornee"), QVariant::fromValue(static_cast<int>(QueueMode::Bounded)));
    mode_combo_->addItem(tr("Dynamique"), QVariant::fromValue(static_cast<int>(QueueMode::Dynamic)));
    form->addRow(tr("Mode de file"), mode_combo_);

    capacity_spin_ = new QSpinBox(this);
    capacity_spin_->setRange(1, 1000);
    capacity_spin_->setValue(3);
    form->addRow(tr("Capacite (mode borne)"), capacity_spin_);

    process_ms_spin_ = new QSpinBox(this);
    process_ms_spin_->setRange(1, 5000);
    process_ms_spin_->setValue(200);
    form->addRow(tr("Temps traitement (ms)"), process_ms_spin_);

    satisfaction_ms_spin_ = new QSpinBox(this);
    satisfaction_ms_spin_->setRange(1, 10000);
    satisfaction_ms_spin_->setValue(200);
    form->addRow(tr("Seuil satisfaction (ms)"), satisfaction_ms_spin_);

    auto *controls_box = new QGroupBox(tr("Parametres"), this);
    controls_box->setLayout(form);
    main_layout->addWidget(controls_box);

    auto *buttons_layout = new QHBoxLayout();
    start_btn_ = new QPushButton(tr("Demarrer"), this);
    stop_btn_ = new QPushButton(tr("Arreter"), this);
    stop_btn_->setEnabled(false);
    buttons_layout->addWidget(start_btn_);
    buttons_layout->addWidget(stop_btn_);
    main_layout->addLayout(buttons_layout);

    log_view_ = new QPlainTextEdit(this);
    log_view_->setReadOnly(true);
    log_view_->setPlaceholderText(tr("Logs de simulation..."));
    main_layout->addWidget(log_view_, 1);

    setCentralWidget(central);
    setWindowTitle(tr("Simulation de capteurs - UI"));
    resize(700, 500);
}

SimulationConfig MainWindow::currentConfig() const {
    SimulationConfig cfg;
    cfg.sensor_count = sensors_spin_->value();
    cfg.min_interval = std::chrono::milliseconds(min_ms_spin_->value());
    cfg.max_interval = std::chrono::milliseconds(max_ms_spin_->value());
    cfg.policy_switch_after = std::chrono::milliseconds(switch_ms_spin_->value());
    cfg.idle_reset_after = std::chrono::milliseconds(idle_ms_spin_->value());
    cfg.queue_mode = static_cast<QueueMode>(mode_combo_->currentData().toInt());
    cfg.bounded_capacity = static_cast<std::size_t>(capacity_spin_->value());
    cfg.process_time = std::chrono::milliseconds(process_ms_spin_->value());
    cfg.satisfaction_threshold = std::chrono::milliseconds(satisfaction_ms_spin_->value());
    if (cfg.min_interval > cfg.max_interval) {
        std::swap(cfg.min_interval, cfg.max_interval);
    }
    return cfg;
}

void MainWindow::handleStart() {
    runner_->startSimulation(currentConfig());
}

void MainWindow::handleStop() {
    runner_->stopSimulation();
}

void MainWindow::appendLog(const QString &line) {
    log_view_->appendPlainText(line);
}

void MainWindow::onSimulationStarted() {
    start_btn_->setEnabled(false);
    stop_btn_->setEnabled(true);
}

void MainWindow::onSimulationStopped() {
    start_btn_->setEnabled(true);
    stop_btn_->setEnabled(false);
}
