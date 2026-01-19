#pragma once

#include <QGraphicsLineItem>
#include <QPropertyAnimation>
#include <QObject>

class LinkItem : public QObject, public QGraphicsLineItem {
    Q_OBJECT
    Q_PROPERTY(double progress READ progress WRITE setProgress)

public:
    LinkItem(const QPointF &from, const QPointF &to, const QColor &color, QGraphicsItem *parent = nullptr);
    void start();
    double progress() const { return progress_; }
    void setProgress(double value);

private:
    QPointF start_;
    QPointF end_;
    double progress_{0.0};
    QPropertyAnimation *anim_;
};
