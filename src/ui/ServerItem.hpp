#pragma once

#include <QGraphicsRectItem>

class ServerItem : public QGraphicsRectItem {
public:
    explicit ServerItem(QGraphicsItem *parent = nullptr);

    void setActiveColor(const QColor &color);
    void resetColor();

private:
    QColor base_color_;
};
