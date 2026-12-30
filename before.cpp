#include "before.h"
#include "widget.h"
#include <QPainter>
#include <Qobject>
Before::Before() {
}

void Before::draw(QPainter &painter)
{
    painter.setPen(QColor("#e8e8e8"));
    painter.setFont(QFont("Microsoft YaHei", 40, QFont::Bold));
    const int w = painter.window().width();
    painter.drawText(QRect(0, 70, w, 80), Qt::AlignCenter, QStringLiteral("飞机大战"));
}
