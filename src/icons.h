#pragma once
#include <QApplication>
#include <QIcon>
#include <QPainter>
#include <QWidget>

namespace Adw
{
inline bool isSymbolic(const QIcon &icon)
{
    return !icon.isNull() && icon.name().contains(QLatin1String("-symbolic"));
}

inline QPixmap tintedPixmap(const QIcon &icon, QSize size, QColor color, QPainter *p, const QWidget *w)
{
    if (size.isEmpty() || !isSymbolic(icon))
        return {};
    const qreal dpr = p->device() ? p->device()->devicePixelRatioF() : 1.0;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    Q_UNUSED(w)
    QPixmap pixmap = icon.pixmap(size, dpr);
#else
    QPixmap pixmap;
    if (qApp && qApp->testAttribute(Qt::AA_UseHighDpiPixmaps)) {
        auto window = w ? w->window()->windowHandle() : nullptr;
        pixmap = window ? icon.pixmap(window, size) : icon.pixmap(size);
    } else {
        pixmap = icon.pixmap(size * dpr);
        // A fixed-size icon may supply fewer pixels than requested.
        if (!pixmap.isNull())
            pixmap.setDevicePixelRatio(qBound(
                qreal(1),
                qMax(qreal(pixmap.width()) / size.width(), qreal(pixmap.height()) / size.height()),
                dpr));
    }
#endif
    if (pixmap.isNull())
        return {};
    QPainter tint(&pixmap);
    tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
    tint.fillRect(pixmap.rect(), color);
    tint.end();
    return pixmap;
}

inline QIcon symbolic(const QIcon &icon, QSize size, QColor color, QPainter *p, const QWidget *w)
{
    const auto pixmap = tintedPixmap(icon, size, color, p, w);
    if (pixmap.isNull())
        return icon;
    QIcon result(pixmap);
    // The palette has already dimmed disabled icons.
    result.addPixmap(pixmap, QIcon::Disabled);
    return result;
}
} // namespace Adw
