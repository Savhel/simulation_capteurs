#include "SensorItem.hpp"

#include <QBrush>
#include <QFont>
#include <QGraphicsDropShadowEffect>

SensorItem::SensorItem(int id, const QColor &color, const QString &label, QGraphicsItem *parent)
    : QGraphicsEllipseItem(parent), color_(color) {
    setRect(-22, -22, 44, 44);
    QPen pen(color_.darker(150), 2);
    pen.setCapStyle(Qt::RoundCap);
    setPen(pen);
    setBrush(QBrush(color_.lighter(110)));

    auto *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(12);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 2);
    setGraphicsEffect(shadow);

    label_ = new QGraphicsSimpleTextItem(label, this);
    QFont f;
    f.setBold(true);
    f.setPointSize(10);
    label_->setFont(f);
    label_->setBrush(QBrush(Qt::white));
    QRectF lr = label_->boundingRect();
    label_->setPos(-lr.width() / 2.0, -lr.height() / 2.0);
    setToolTip(QString("Capteur %1").arg(id));
}
