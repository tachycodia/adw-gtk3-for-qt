#pragma once
#include <QPainter>
#include <QStyleOption>

namespace Adw
{
using S = QStyle;
inline QColor mix(QColor a, QColor b, int amount)
{
    auto blend = [amount](int x, int y) { return (x * (100 - amount) + y * amount + 50) / 100; };
    return QColor(blend(a.red(), b.red()), blend(a.green(), b.green()), blend(a.blue(), b.blue()),
                  blend(a.alpha(), b.alpha()));
}
inline QColor alpha(QColor c, int a)
{
    c.setAlpha(a);
    return c;
}
inline QRectF center(QRectF r, qreal w, qreal h)
{
    return {r.center().x() - w / 2, r.center().y() - h / 2, w, h};
}
inline QRect centered(QRect r, int w, int h)
{
    return {r.x() + (r.width() - w) / 2, r.y() + (r.height() - h) / 2, w, h};
}
QIcon symbolic(const QIcon &source, QSize size, QColor color, qreal dpr);
struct Paint {
    QPainter *p;
    const QStyleOption *opt;
    QRect r;
    QColor bg, fg, accent, mark, popup;
    bool enabled, hover, pressed, focus, rtl;
    Paint(QPainter *, const QStyleOption *);
    ~Paint() { p->restore(); }
    Paint(const Paint &) = delete;
    Paint &operator=(const Paint &) = delete;
    QColor shade(int n) const { return mix(bg, fg, n); }
    QColor text() const { return enabled ? fg : shade(50); }
    QColor fill(bool checked = false) const
    {
        return shade(!enabled ? 5 : pressed ? 30 : checked ? 20 : hover ? 15 : 10);
    }
    void box(QRectF rect, qreal radius, QColor color, QColor edge = Qt::transparent,
             qreal width = 1) const;
    void ring(QRectF rect, qreal radius = 9) const;
    void arrow(QRectF rect, Qt::ArrowType dir, QColor color, qreal size = 4) const;
    void line(QPointF a, QPointF b, QColor c, qreal width = 1) const;
    void check(QRectF rect, QColor c, bool dash = false) const;
    void indicator(bool radio) const;
    void menuItem(const QStyleOptionMenuItem &, bool combo) const;
    void progress(const QStyleOptionProgressBar &, QStyle::ControlElement) const;
};
} // namespace Adw
