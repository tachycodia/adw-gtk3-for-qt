#include "icons.h"
#include "paint.h"
#include "style.h"
#include <QComboBox>
#include <QLineEdit>
#include <QListWidget>
#include <QProgressBar>
#include <QTabBar>

using namespace Adw;

void AdwStyle::drawPrimitive(PrimitiveElement pe, const QStyleOption *o, QPainter *p,
                             const QWidget *w) const
{
    if (!o)
        return;
    switch (pe) {
    case PE_FrameDefaultButton:
    case PE_FrameTabBarBase:
    case PE_FrameTabWidget:
    case PE_FrameMenu:
    case PE_PanelMenuBar:
    case PE_PanelToolBar:
    case PE_PanelStatusBar:
    case PE_FrameStatusBarItem:
    case PE_PanelScrollAreaCorner:
    case PE_IndicatorToolBarHandle:
        return;
    default:
        break;
    }
    Paint a(p, o);
    const QRect r = o->rect;
    switch (pe) {
    case PE_PanelButtonBevel:
    case PE_FrameButtonBevel:
    case PE_PanelButtonCommand:
    case PE_PanelButtonTool:
    case PE_FrameButtonTool: {
        bool checked = o->state & State_On;
        bool flat = o->state & State_AutoRaise;
        if (auto b = qstyleoption_cast<const QStyleOptionButton *>(o))
            flat |= bool(b->features & QStyleOptionButton::Flat);
        if (!flat || a.hover || a.pressed || checked)
            a.box(r, 9, a.fill(checked));
        if (a.focus)
            a.ring(r);
        return;
    }
    case PE_IndicatorCheckBox:
    case PE_IndicatorItemViewItemCheck:
    case PE_IndicatorRadioButton:
        a.indicator(pe == PE_IndicatorRadioButton);
        return;
    case PE_IndicatorMenuCheckMark:
        a.check(r, a.text());
        return;
    case PE_IndicatorArrowDown:
    case PE_IndicatorArrowLeft:
    case PE_IndicatorArrowRight:
    case PE_IndicatorArrowUp:
        a.arrow(r,
                pe == PE_IndicatorArrowDown    ? Qt::DownArrow
                : pe == PE_IndicatorArrowLeft  ? Qt::LeftArrow
                : pe == PE_IndicatorArrowRight ? Qt::RightArrow
                                               : Qt::UpArrow,
                a.text());
        return;
    case PE_IndicatorBranch:
        if (o->state & State_Children)
            a.arrow(r,
                    (o->state & State_Open) ? Qt::DownArrow : (a.rtl ? Qt::LeftArrow : Qt::RightArrow),
                    a.text(), 3);
        return;
    case PE_IndicatorHeaderArrow:
        if (auto h = qstyleoption_cast<const QStyleOptionHeader *>(o))
            a.arrow(r, h->sortIndicator == QStyleOptionHeader::SortUp ? Qt::UpArrow : Qt::DownArrow,
                    a.text(), 3);
        return;
    case PE_FrameFocusRect:
        if (a.focus)
            a.ring(r, 6);
        return;
    case PE_PanelLineEdit:
    case PE_FrameLineEdit: {
        const auto *frame = qstyleoption_cast<const QStyleOptionFrame *>(o);
        if ((frame && frame->lineWidth == 0) ||
            (w && (qobject_cast<QAbstractSpinBox *>(w->parentWidget()) ||
                   qobject_cast<QComboBox *>(w->parentWidget()))))
            return;
        a.box(r, 9, a.shade(a.enabled ? 10 : 5));
        if (a.enabled && (o->state & State_HasFocus))
            a.ring(r);
        return;
    }
    case PE_PanelMenu:
        a.box(r, 9, a.popup);
        return;
    case PE_PanelTipLabel:
        a.box(r, 8, a.popup, a.shade(18));
        return;
    case PE_FrameGroupBox:
    case PE_FrameDockWidget:
    case PE_Frame:
    case PE_FrameWindow:
        if (w && w->windowType() == Qt::Popup)
            return;
        a.box(r, pe == PE_FrameWindow ? 8 : 0, Qt::transparent, a.shade(15));
        return;
    case PE_PanelItemViewItem: {
        auto item = qstyleoption_cast<const QStyleOptionViewItem *>(o);
        if (!item)
            break;
        const bool list = qobject_cast<const QListWidget *>(w);
        if (item->backgroundBrush.style() != Qt::NoBrush)
            p->fillRect(r, item->backgroundBrush);
        else if (item->features & QStyleOptionViewItem::Alternate)
            p->fillRect(r, o->palette.alternateBase());
        if (o->state & State_Selected)
            a.box(list ? r.adjusted(3, 0, -3, 0) : r, list ? 9 : 0,
                  list ? a.shade(10) : mix(a.bg, a.accent, 25));
        else if (a.hover)
            a.box(r, list ? 9 : 0, a.shade(6));
        return;
    }
    case PE_IndicatorTabClose: {
        if (a.hover)
            a.box(r, 9, a.shade(18));
        QPointF c = QRectF(r).center();
        for (int i : {-1, 1})
            a.line(c - QPointF(4, i * 4), c + QPointF(4, i * 4), a.text(), 1.8);
        return;
    }
    case PE_IndicatorToolBarSeparator:
        a.box(center(r, (o->state & State_Horizontal) ? 1 : r.width() - 8,
                     (o->state & State_Horizontal) ? r.height() - 8 : 1),
              0, a.shade(15));
        return;
    default:
        break;
    }
    QCommonStyle::drawPrimitive(pe, o, p, w);
}

void AdwStyle::drawControl(ControlElement ce, const QStyleOption *o, QPainter *p, const QWidget *w) const
{
    if (!o)
        return;
    switch (ce) {
    case CE_MenuVMargin:
    case CE_MenuHMargin:
    case CE_MenuEmptyArea:
    case CE_MenuBarEmptyArea:
    case CE_ToolBar:
    case CE_ScrollBarSubPage:
    case CE_ScrollBarAddPage:
    case CE_ScrollBarSubLine:
    case CE_ScrollBarAddLine:
        return;
    default:
        break;
    }
    Paint a(p, o);
    const QRect r = o->rect;
    switch (ce) {
    case CE_PushButton:
    case CE_PushButtonBevel:
    case CE_PushButtonLabel: {
        auto b = qstyleoption_cast<const QStyleOptionButton *>(o);
        if (!b)
            break;
        if (ce != CE_PushButtonLabel) {
            drawPrimitive(PE_PanelButtonCommand, b, p, w);
            if ((b->features & QStyleOptionButton::HasMenu) && r.width() >= 44)
                a.arrow(visualRect(o->direction, r, QRect(r.right() - 17, r.y(), 14, r.height())),
                        Qt::DownArrow, a.text(), 3);
        }
        if (ce != CE_PushButtonBevel) {
            QFont font = p->font();
            font.setBold(true);
            p->setFont(font);
            QStyleOptionButton label = *b;
            if (label.features & QStyleOptionButton::HasMenu) {
                label.features &= ~QStyleOptionButton::HasMenu;
                if (r.width() >= 44)
                    label.rect = visualRect(o->direction, r, r.adjusted(0, 0, -15, 0));
            }
            label.fontMetrics = p->fontMetrics();
            label.icon = symbolic(b->icon, b->iconSize, a.text(), p, w);
            QCommonStyle::drawControl(CE_PushButtonLabel, &label, p, w);
        }
        return;
    }
    case CE_ToolButtonLabel: {
        if (auto button = qstyleoption_cast<const QStyleOptionToolButton *>(o)) {
            QStyleOptionToolButton copy = *button;
            copy.icon = symbolic(copy.icon, copy.iconSize, a.text(), p, w);
            QCommonStyle::drawControl(ce, &copy, p, w);
            return;
        }
        break;
    }
    case CE_ComboBoxLabel: {
        if (auto combo = qstyleoption_cast<const QStyleOptionComboBox *>(o)) {
            QStyleOptionComboBox copy = *combo;
            copy.currentIcon = symbolic(copy.currentIcon, copy.iconSize, a.text(), p, w);
            QCommonStyle::drawControl(ce, &copy, p, w);
            return;
        }
        break;
    }
    case CE_MenuItem:
        if (auto m = qstyleoption_cast<const QStyleOptionMenuItem *>(o))
            a.menuItem(*m, qobject_cast<const QComboBox *>(w), w);
        return;
    case CE_MenuScroller:
        a.box(r, 0, a.popup);
        a.arrow(r, (o->state & State_DownArrow) ? Qt::DownArrow : Qt::UpArrow, a.text());
        return;
    case CE_MenuBarItem: {
        if ((o->state & State_Selected) || a.pressed)
            a.box(r, 9, a.shade(10));
        if (auto m = qstyleoption_cast<const QStyleOptionMenuItem *>(o)) {
            if (!m->icon.isNull())
                m->icon.paint(p, centered(r, 16, 16));
            else
                drawItemText(p, r, Qt::AlignCenter | Qt::TextHideMnemonic, o->palette, a.enabled,
                             m->text, QPalette::WindowText);
        }
        return;
    }
    case CE_HeaderSection:
        a.box(r, 0, a.shade(a.pressed ? 12 : a.hover ? 6 : 0));
        p->fillRect(r.right(), r.y(), 1, r.height(), a.shade(13));
        p->fillRect(r.x(), r.bottom(), r.width(), 1, a.shade(13));
        return;
    case CE_ItemViewItem: {
        if (auto v = qstyleoption_cast<const QStyleOptionViewItem *>(o)) {
            const bool list = qobject_cast<const QListWidget *>(w);
            const bool selected = v->state & State_Selected;
            if (!selected && !list) {
                QCommonStyle::drawControl(ce, v, p, w);
                return;
            }
            QStyleOptionViewItem copy = *v;
            if (selected) {
                const auto text = a.text();
                copy.palette.setColor(QPalette::HighlightedText, text);
                copy.palette.setColor(QPalette::Text, text);
            }
            if (list)
                copy.rect.adjust(5, 0, -5, 0);
            QCommonStyle::drawControl(ce, &copy, p, w);
            return;
        }
        break;
    }
    case CE_ProgressBar:
    case CE_ProgressBarGroove:
    case CE_ProgressBarContents:
    case CE_ProgressBarLabel:
        if (auto bar = qstyleoption_cast<const QStyleOptionProgressBar *>(o)) {
            a.progress(*bar, ce);
            // Request one more frame only while a visible indeterminate bar is painting.
            if (w && bar->minimum == 0 && bar->maximum == 0 && w->isVisible()) {
                auto timer = w->findChild<QTimer *>("_adwBusyFrame", Qt::FindDirectChildrenOnly);
                if (timer && !timer->isActive())
                    timer->start();
            }
        }
        return;
    case CE_TabBarTabShape:
        if (a.hover || a.pressed || (o->state & State_Selected)) {
            const auto *tabs = qobject_cast<const QTabBar *>(w);
            const bool selected = o->state & State_Selected;
            if (tabs && tabs->isMovable()) {
                a.box(r.adjusted(1, 1, -1, -1), 9, a.shade(selected ? (a.hover ? 15 : 10) : 7));
            } else if (auto tab = qstyleoption_cast<const QStyleOptionTab *>(o)) {
                // Fixed notebook tabs mark the edge adjoining the page.
                if (a.hover || a.pressed)
                    p->fillRect(r, a.shade(a.pressed ? 12 : 7));
                QRect edge = r;
                switch (tab->shape) {
                case QTabBar::RoundedSouth:
                case QTabBar::TriangularSouth:
                    edge.setHeight(4);
                    break;
                case QTabBar::RoundedWest:
                case QTabBar::TriangularWest:
                    edge.setLeft(r.right() - 3);
                    break;
                case QTabBar::RoundedEast:
                case QTabBar::TriangularEast:
                    edge.setWidth(4);
                    break;
                default:
                    edge.setTop(r.bottom() - 3);
                }
                p->fillRect(edge.intersected(r), selected && a.enabled ? a.accent : a.shade(15));
            }
            if (a.focus)
                a.ring(r.adjusted(1, 1, -1, -1));
        }
        return;
    case CE_TabBarTabLabel: {
        auto tab = qstyleoption_cast<const QStyleOptionTab *>(o);
        if (tab) {
            QStyleOptionTab copy = *tab;
            copy.state &= ~State_HasFocus;
            if ((o->state & State_Selected) && a.enabled)
                copy.palette.setColor(QPalette::WindowText, a.fg);
            QCommonStyle::drawControl(ce, &copy, p, w);
            return;
        }
        break;
    }
    case CE_ScrollBarSlider: {
        bool h = o->state & State_Horizontal;
        int thickness = a.hover || a.pressed ? 8 : 6;
        a.box(center(r, h ? r.width() : thickness, h ? thickness : r.height()), 4,
              a.shade(a.pressed ? 55
                      : a.hover ? 45
                                : 30));
        return;
    }
    default:
        break;
    }
    QCommonStyle::drawControl(ce, o, p, w);
}
