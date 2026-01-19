#pragma once

#include <QGraphicsEllipseItem>
#include <QGraphicsSimpleTextItem>
#include <QPen>

class SensorItem : public QGraphicsEllipseItem {
public:
    SensorItem(int id, const QColor &color, const QString &label, QGraphicsItem *parent = nullptr);

    QColor color() const { return color_; }
    QPointF center() const { return rect().center(); }

private:
    QColor color_;
    QGraphicsSimpleTextItem *label_;
};
