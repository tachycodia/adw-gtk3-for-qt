#include "paint.h"
#include <QDateTime>
#include <QPainterPath>

namespace Adw
{
// Recolour monochrome actions at paint time. Multicolour application icons pass through.
QIcon symbolic(const QIcon &source, QSize size, QColor color, qreal dpr)
{
    if (source.isNull() || !source.name().contains("-symbolic") || size.isEmpty())
        return source;
    QPixmap pixmap = source.pixmap(size * dpr);
    if (pixmap.isNull())
        return source;
    pixmap.setDevicePixelRatio(dpr);
    QPainter tint(&pixmap);
    tint.setCompositionMode(QPainter::CompositionMode_SourceIn);
    tint.fillRect(pixmap.rect(), color);
    tint.end();
    return QIcon(pixmap);
}
Paint::Paint(QPainter *painter, const QStyleOption *option) : p(painter), opt(option), r(opt->rect)
{
    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    const auto &pal = opt->palette;
    bg = pal.color(QPalette::Active, QPalette::Window);
    fg = pal.color(QPalette::Active, QPalette::WindowText);
    accent = pal.color(QPalette::Active, QPalette::Highlight);
    mark = pal.color(QPalette::Active, QPalette::HighlightedText);
    popup = pal.color(QPalette::Active, QPalette::ToolTipBase);
    if ((popup.lightness() < 128) != (bg.lightness() < 128))
        popup = shade(8);
    enabled = opt->state & S::State_Enabled;
    hover = enabled && (opt->state & S::State_MouseOver);
    pressed = enabled && (opt->state & S::State_Sunken);
    focus = enabled && (opt->state & S::State_HasFocus) && (opt->state & S::State_KeyboardFocusChange);
    rtl = opt->direction == Qt::RightToLeft;
}
void Paint::box(QRectF rect, qreal radius, QColor color, QColor edge, qreal width) const
{
    if (rect.isEmpty())
        return;
    p->setBrush(color);
    if (edge.alpha() && width > 0) {
        p->setPen(QPen(edge, width));
        const qreal inset = width / 2;
        rect.adjust(inset, inset, -inset, -inset);
        radius = qMax(0., radius - inset);
    } else
        p->setPen(Qt::NoPen);
    radius = qMin(radius, qMin(rect.width(), rect.height()) / 2);
    if (!rect.isEmpty())
        p->drawRoundedRect(rect, radius, radius);
}
void Paint::ring(QRectF rect, qreal radius) const
{
    box(rect, radius, Qt::transparent, alpha(accent, 150), 2);
}
void Paint::line(QPointF a, QPointF b, QColor c, qreal width) const
{
    p->setPen(QPen(c, width, Qt::SolidLine, Qt::RoundCap));
    p->drawLine(a, b);
}
void Paint::arrow(QRectF rect, Qt::ArrowType dir, QColor color, qreal size) const
{
    p->save();
    p->translate(rect.center());
    if (dir == Qt::LeftArrow)
        p->rotate(90);
    if (dir == Qt::RightArrow)
        p->rotate(-90);
    if (dir == Qt::UpArrow)
        p->rotate(180);
    p->setPen(QPen(color, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    const QPointF v[] = {{-size, -size / 2}, {0, size / 2}, {size, -size / 2}};
    p->drawPolyline(v, 3);
    p->restore();
}
void Paint::check(QRectF rect, QColor c, bool dash) const
{
    const QPointF middle = rect.center();
    if (dash) {
        line(middle - QPointF(4, 0), middle + QPointF(4, 0), c, 2);
        return;
    }
    const qreal scale = qMin(1.0, rect.width() / 16.0);
    p->setPen(QPen(c, 2 * scale, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    const QPointF v[] = {middle + QPointF(-5, 0) * scale, middle + QPointF(-1.5, 3.5) * scale,
                         middle + QPointF(5.5, -4) * scale};
    p->drawPolyline(v, 3);
}
void Paint::indicator(bool radio) const
{
    qreal d = qMin(20, qMin(r.width(), r.height()));
    const QRectF area = center(r, d, d);
    const bool partial = opt->state & S::State_NoChange;
    const bool on = partial || (opt->state & S::State_On);
    const qreal radius = radio ? d / 2 : 6;
    if (on) {
        box(area, radius, enabled ? accent : mix(bg, accent, 50));
        if (radio && !partial)
            box(center(area, 8, 8), 4, mark);
        else
            check(area, mark, partial);
    } else
        box(area, radius, Qt::transparent, shade(enabled ? (hover ? 20 : 15) : 8), 2);
    if (focus)
        ring(area, radius);
}
void Paint::menuItem(const QStyleOptionMenuItem &m, bool combo) const
{
    // Qt's combo delegate fills the row with Window before calling CE_MenuItem.
    // Repaint it with the popover surface, leaving the gutter outside the highlight.
    if (combo)
        p->fillRect(r, popup);
    const QRect row = combo ? r.adjusted(6, 0, -6, 0) : r;
    if (m.menuItemType == QStyleOptionMenuItem::Separator && m.text.isEmpty()) {
        line({qreal(row.left()), row.center().y() + 0.5}, {qreal(row.right()), row.center().y() + 0.5},
             mix(popup, fg, 15));
        return;
    }
    const bool selected = m.state & S::State_Selected;
    if (enabled && selected)
        box(row, 9, mix(popup, fg, 10));
    const QColor color = enabled ? fg : mix(popup, fg, 50);
    auto visual = [&](QRect rect) { return S::visualRect(m.direction, row, rect); };
    QRect label = row.adjusted(8, 0, -8, 0);
    const bool checkable =
        combo ? bool(m.state & (S::State_On | S::State_Off)) : m.menuHasCheckableItems;
    if (checkable) {
        if (m.checked) {
            QRect slot = visual(QRect(label.x(), row.y(), 16, row.height()));
            if (m.checkType == QStyleOptionMenuItem::Exclusive)
                box(center(slot, 8, 8), 4, color);
            else
                check(slot, color);
        }
        label.adjust(22, 0, 0, 0);
    }
    if (!m.icon.isNull() || (!combo && m.maxIconWidth > 0)) {
        int extent = combo ? 16 : qMax(16, m.maxIconWidth);
        if (!m.icon.isNull())
            symbolic(m.icon, QSize(extent, extent), color, p->device()->devicePixelRatioF())
                .paint(p,
                       visual(centered(QRect(label.x(), row.y(), extent, row.height()), extent, extent)),
                       Qt::AlignCenter, enabled ? QIcon::Normal : QIcon::Disabled);
        label.adjust(extent + 6, 0, 0, 0);
    }
    if (m.menuItemType == QStyleOptionMenuItem::SubMenu) {
        arrow(visual(QRect(label.right() - 13, row.y(), 14, row.height())),
              rtl ? Qt::LeftArrow : Qt::RightArrow, color);
        label.adjust(0, 0, -20, 0);
    }
    QFont font = m.font;
    if (m.menuItemType == QStyleOptionMenuItem::DefaultItem)
        font.setBold(true);
    p->setFont(font);
    const QString shortcut = m.text.section('\t', 1);
    if (!shortcut.isEmpty()) {
        p->setPen(mix(popup, color, 55));
        p->drawText(visual(label), Qt::AlignVCenter | (rtl ? Qt::AlignLeft : Qt::AlignRight), shortcut);
        label.adjust(0, 0, -p->fontMetrics().horizontalAdvance(shortcut) - 14, 0);
    }
    p->setPen(color);
    const auto caption = m.text.section('\t', 0, 0);
    p->drawText(
        visual(label),
        Qt::AlignVCenter | (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::TextHideMnemonic |
            Qt::TextSingleLine,
        p->fontMetrics().elidedText(caption, Qt::ElideRight, label.width(), Qt::TextShowMnemonic));
}
void Paint::progress(const QStyleOptionProgressBar &bar, S::ControlElement part) const
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    bool h = bar.orientation == Qt::Horizontal;
#else
    bool h = bar.state & S::State_Horizontal;
#endif
    const bool label = h && bar.textVisible && r.height() >= 19;
    const bool whole = part == S::CE_ProgressBar;
    QRectF track = h ? center(r, r.width(), 8) : center(r, 8, r.height());
    if (label)
        track.moveBottom(r.bottom() + 1);
    if (whole || part == S::CE_ProgressBarGroove)
        box(track, 4, shade(7));
    if (whole || part == S::CE_ProgressBarContents) {
        bool busy = bar.minimum == 0 && bar.maximum == 0;
        double frac = busy ? .30
                           : qBound(0.,
                                    (double(bar.progress) - bar.minimum) /
                                        qMax(1., double(bar.maximum) - bar.minimum),
                                    1.);
        double start = busy ? .7 * qAbs((QDateTime::currentMSecsSinceEpoch() % 1600) / 800. - 1.) : 0;
        if ((h ? rtl : true) != bar.invertedAppearance)
            start = 1. - start - frac;
        QRectF fill = track;
        if (h) {
            fill.setWidth(frac * track.width());
            fill.translate(start * track.width(), 0);
        } else {
            fill.setHeight(frac * track.height());
            fill.translate(0, start * track.height());
        }
        box(fill, 4, enabled ? accent : mix(bg, accent, 50));
    }
    if ((whole || part == S::CE_ProgressBarLabel) && label) {
        QFont f = p->font();
        if (f.pointSizeF() > 0)
            f.setPointSizeF(f.pointSizeF() * .86);
        p->setFont(f);
        p->setPen(shade(45));
        p->drawText(r.adjusted(0, 0, 0, -8), Qt::AlignCenter, bar.text);
    }
}
} // namespace Adw
