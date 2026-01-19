#include "LinkItem.hpp"

#include <QPen>

LinkItem::LinkItem(const QPointF &from, const QPointF &to, const QColor &color, QGraphicsItem *parent)
    : QGraphicsLineItem(parent), start_(from), end_(to) {
    QPen pen(color, 3.0);
    pen.setStyle(Qt::DashLine);
    pen.setCapStyle(Qt::RoundCap);
    setPen(pen);
    setLine(QLineF(start_, start_));
    anim_ = new QPropertyAnimation(this, "progress");
    anim_->setDuration(1400);
    anim_->setStartValue(0.0);
    anim_->setEndValue(1.0);
    anim_->setEasingCurve(QEasingCurve::InOutQuad);
    QObject::connect(anim_, &QPropertyAnimation::finished, [this]() { delete this; });
}

void LinkItem::start() { anim_->start(QAbstractAnimation::DeleteWhenStopped); }

void LinkItem::setProgress(double value) {
    progress_ = value;
    QPointF p = start_ + (end_ - start_) * progress_;
    setLine(QLineF(start_, p));
}
