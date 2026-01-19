#include "ServerItem.hpp"

#include <QBrush>
#include <QGraphicsDropShadowEffect>
#include <QLinearGradient>
#include <QPen>

ServerItem::ServerItem(QGraphicsItem *parent) : QGraphicsRectItem(parent), base_color_(QColor("#d9e2ec")) {
    setRect(-55, -32, 110, 64);
    QLinearGradient grad(0, -32, 0, 32);
    grad.setColorAt(0.0, QColor("#e2e8f0"));
    grad.setColorAt(1.0, QColor("#cbd5e1"));
    setBrush(QBrush(grad));
    QPen pen(QColor("#1f2937"), 2);
    setPen(pen);

    auto *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(18);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 4);
    setGraphicsEffect(shadow);

    setToolTip("Serveur");
}

void ServerItem::setActiveColor(const QColor &color) {
    QLinearGradient grad(0, -32, 0, 32);
    grad.setColorAt(0.0, color.lighter(140));
    grad.setColorAt(1.0, color.darker(110));
    setBrush(QBrush(grad));
}

void ServerItem::resetColor() {
    QLinearGradient grad(0, -32, 0, 32);
    grad.setColorAt(0.0, QColor("#e2e8f0"));
    grad.setColorAt(1.0, QColor("#cbd5e1"));
    setBrush(QBrush(grad));
}
