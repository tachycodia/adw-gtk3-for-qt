#include "paint.h"
#include "style.h"
#include <QAbstractSpinBox>
#include <QPainterPath>
#include <QSlider>

using namespace Adw;
void AdwStyle::drawComplexControl(ComplexControl cc, const QStyleOptionComplex *o, QPainter *p,
                                  const QWidget *w) const
{
    if (!o)
        return;
    Paint a(p, o);
    const QRect r = o->rect;
    auto rect = [&](SubControl sc) { return subControlRect(cc, o, sc, w); };
    auto drawn = [&](SubControl sc) { return bool(o->subControls & sc); };
    auto active = [&](SubControl sc) { return bool(o->activeSubControls & sc); };
    switch (cc) {
    case CC_ToolButton: {
        // An ellipsis is already a menu affordance. Keep split buttons intact.
        using Tool = QStyleOptionToolButton;
        auto tool = qstyleoption_cast<const Tool *>(o);
        if (tool && (tool->features & Tool::HasMenu) && !(tool->features & Tool::MenuButtonPopup) &&
            tool->icon.isNull() && (tool->text == "..." || tool->text == QStringLiteral("…"))) {
            Tool copy = *tool;
            copy.features &= ~Tool::HasMenu;
            QCommonStyle::drawComplexControl(cc, &copy, p, w);
            return;
        }
        break;
    }
    case CC_ComboBox: {
        auto combo = qstyleoption_cast<const QStyleOptionComboBox *>(o);
        if (!combo)
            break;
        if (combo->frame)
            a.box(r, 9, a.fill(o->state & State_On));
        if (a.focus || (combo->editable && (o->state & State_HasFocus)))
            a.ring(r);
        if (drawn(SC_ComboBoxArrow))
            a.arrow(rect(SC_ComboBoxArrow), Qt::DownArrow, a.text());
        return;
    }
    case CC_SpinBox: {
        auto spin = qstyleoption_cast<const QStyleOptionSpinBox *>(o);
        if (!spin)
            break;
        if (spin->frame) {
            a.box(r, 9, a.shade(a.enabled ? 10 : 5));
            if (o->state & State_HasFocus)
                a.ring(r);
        }
        if (spin->buttonSymbols == QAbstractSpinBox::NoButtons)
            return;
        QPainterPath clip;
        clip.addRoundedRect(r, 9, 9);
        p->setClipPath(clip, Qt::IntersectClip);
        for (auto sc : {SC_SpinBoxDown, SC_SpinBoxUp}) {
            if (!drawn(sc))
                continue;
            const QRect button = rect(sc);
            if (button.isEmpty())
                continue;
            const bool up = sc == SC_SpinBoxUp;
            const bool enabled =
                a.enabled && (spin->stepEnabled & (up ? QAbstractSpinBox::StepUpEnabled
                                                      : QAbstractSpinBox::StepDownEnabled));
            if (enabled && active(sc) && (a.hover || a.pressed))
                p->fillRect(button, a.shade(a.pressed ? 30 : 19));
            p->fillRect(a.rtl ? button.right() : button.left(), button.top(), 1, button.height(),
                        alpha(a.fg, 35));
            const QColor color = a.shade(enabled ? 90 : 50);
            // Leave room for the separator and the round ends of the strokes.
            const qreal arm = qMin(4., (button.width() - 4) / 2.);
            if (arm <= 0)
                continue;
            const QPointF c = QRectF(button).center();
            a.line(c - QPointF(arm, 0), c + QPointF(arm, 0), color, 2);
            if (up)
                a.line(c - QPointF(0, arm), c + QPointF(0, arm), color, 2);
        }
        return;
    }
    case CC_Slider: {
        auto s = qstyleoption_cast<const QStyleOptionSlider *>(o);
        if (!s)
            break;
        const bool h = s->orientation == Qt::Horizontal;
        const QRectF handle = rect(SC_SliderHandle);
        const QRectF groove = rect(SC_SliderGroove);
        if (drawn(SC_SliderTickmarks) && s->tickPosition != QSlider::NoTicks) {
            QStyleOptionSlider ticks = *s;
            ticks.subControls = SC_SliderTickmarks;
            QCommonStyle::drawComplexControl(cc, &ticks, p, w);
        }
        if (drawn(SC_SliderGroove)) {
            a.box(groove, 2, a.shade(a.enabled ? 15 : 8));
            QRectF progress = groove;
            if (h) {
                if (s->upsideDown)
                    progress.setLeft(handle.center().x());
                else
                    progress.setRight(handle.center().x());
            } else {
                if (s->upsideDown)
                    progress.setTop(handle.center().y());
                else
                    progress.setBottom(handle.center().y());
            }
            a.box(progress, 2, a.enabled ? a.accent : mix(a.bg, a.accent, 50));
        }
        if (drawn(SC_SliderHandle)) {
            a.box(handle.translated(0, 1).adjusted(-1, -1, 1, 1), 11, alpha(Qt::black, 40));
            QColor color =
                a.bg.lightness() > 128 || a.hover ? QColor(Qt::white) : mix(a.bg, Qt::white, 80);
            a.box(handle, 10, a.enabled ? color : a.shade(45));
            if (a.focus)
                a.ring(handle, 10);
        }
        return;
    }
    case CC_ScrollBar: {
        p->fillRect(r, a.bg);
        if (drawn(SC_ScrollBarSlider)) {
            QStyleOption slider = *o;
            slider.rect = rect(SC_ScrollBarSlider);
            drawControl(CE_ScrollBarSlider, &slider, p, w);
        }
        return;
    }
    case CC_GroupBox: {
        auto group = qstyleoption_cast<const QStyleOptionGroupBox *>(o);
        if (!group)
            break;
        QRect title = rect(SC_GroupBoxLabel), check = rect(SC_GroupBoxCheckBox);
        if (!drawn(SC_GroupBoxCheckBox) && !group->text.isEmpty()) {
            title.moveCenter(QPoint(r.center().x(), title.center().y()));
        }
        if (drawn(SC_GroupBoxFrame) && !(group->features & QStyleOptionFrame::Flat)) {
            p->save();
            QRegion region(r);
            if (!group->text.isEmpty())
                region -= title.adjusted(-6, 0, 6, 0);
            if (drawn(SC_GroupBoxCheckBox))
                region -= check.adjusted(-3, 0, 3, 0);
            p->setClipRegion(region, Qt::IntersectClip);
            a.box(rect(SC_GroupBoxFrame), 0, Qt::transparent, a.shade(15));
            p->restore();
        }
        if (drawn(SC_GroupBoxLabel)) {
            drawItemText(p, title, Qt::AlignCenter | Qt::TextHideMnemonic, group->palette, a.enabled,
                         group->text, QPalette::WindowText);
            if (a.focus)
                a.ring(title.adjusted(-3, 0, 3, 0), 5);
        }
        if (drawn(SC_GroupBoxCheckBox)) {
            QStyleOptionButton box;
            box.rect = check;
            box.palette = group->palette;
            box.state = group->state;
            drawPrimitive(PE_IndicatorCheckBox, &box, p, w);
        }
        return;
    }
    case CC_TitleBar: {
        auto bar = qstyleoption_cast<const QStyleOptionTitleBar *>(o);
        if (!bar)
            break;
        a.box(r, 0, a.popup);
        if (drawn(SC_TitleBarLabel)) {
            QRect label = rect(SC_TitleBarLabel);
            QFont font = p->font();
            font.setBold(true);
            p->setFont(font);
            p->setPen(a.text());
            p->drawText(label, Qt::AlignCenter,
                        p->fontMetrics().elidedText(bar->text, Qt::ElideRight, label.width()));
        }
        if (drawn(SC_TitleBarSysMenu))
            bar->icon.paint(p, rect(SC_TitleBarSysMenu));
        for (auto sc : {SC_TitleBarMinButton, SC_TitleBarMaxButton, SC_TitleBarNormalButton,
                        SC_TitleBarCloseButton, SC_TitleBarShadeButton, SC_TitleBarUnshadeButton,
                        SC_TitleBarContextHelpButton}) {
            if (!drawn(sc))
                continue;
            if (sc == SC_TitleBarContextHelpButton &&
                !(bar->titleBarFlags & Qt::WindowContextHelpButtonHint))
                continue;
            if ((sc == SC_TitleBarShadeButton || sc == SC_TitleBarUnshadeButton) &&
                !(bar->titleBarFlags & Qt::WindowShadeButtonHint))
                continue;
            if (sc == SC_TitleBarNormalButton &&
                !(bar->titleBarState & (Qt::WindowMaximized | Qt::WindowMinimized)))
                continue;
            if (sc == SC_TitleBarCloseButton && !(bar->titleBarFlags & Qt::WindowCloseButtonHint))
                continue;
            QRectF button = rect(sc);
            if (button.isEmpty())
                continue;
            if (active(sc))
                a.box(button, 12, a.shade(a.pressed ? 30 : 16));
            QPointF c = button.center();
            QColor color = a.text();
            if (sc == SC_TitleBarMinButton)
                a.line(c - QPointF(4, -3), c + QPointF(4, 3), color, 1.5);
            else if (sc == SC_TitleBarMaxButton || sc == SC_TitleBarNormalButton)
                a.box(center(button, 9, 9), 2, Qt::transparent, color, 1.5);
            else if (sc == SC_TitleBarCloseButton)
                for (int i : {-1, 1})
                    a.line(c - QPointF(4, 4 * i), c + QPointF(4, 4 * i), color, 1.8);
            else if (sc == SC_TitleBarContextHelpButton) {
                p->setPen(color);
                p->drawText(button, Qt::AlignCenter, "?");
            } else
                a.arrow(button, sc == SC_TitleBarShadeButton ? Qt::UpArrow : Qt::DownArrow, color);
        }
        return;
    }
    default:
        break;
    }
    QCommonStyle::drawComplexControl(cc, o, p, w);
}
