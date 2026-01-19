#pragma once

#include <QComboBox>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <algorithm>
#include <chrono>

#include "../config.hpp"
#include "SimulationRunner.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void handleStart();
    void handleStop();
    void appendLog(const QString &line);
    void onSimulationStarted();
    void onSimulationStopped();

private:
    SimulationConfig currentConfig() const;
    void setupUi();

    SimulationRunner *runner_;
    QSpinBox *sensors_spin_{nullptr};
    QSpinBox *min_ms_spin_{nullptr};
    QSpinBox *max_ms_spin_{nullptr};
    QSpinBox *switch_ms_spin_{nullptr};
    QSpinBox *idle_ms_spin_{nullptr};
    QComboBox *mode_combo_{nullptr};
    QSpinBox *capacity_spin_{nullptr};
    QSpinBox *process_ms_spin_{nullptr};
    QSpinBox *satisfaction_ms_spin_{nullptr};
    QPushButton *start_btn_{nullptr};
    QPushButton *stop_btn_{nullptr};
    QPlainTextEdit *log_view_{nullptr};
};
