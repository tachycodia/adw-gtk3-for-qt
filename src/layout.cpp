#include "style.h"
#include <QComboBox>
#include <QDateTimeEdit>
#include <QFontMetrics>
#include <QFrame>
#include <QListWidget>
#include <QPushButton>
#include <QStyleOption>

int AdwStyle::pixelMetric(PixelMetric m, const QStyleOption *o, const QWidget *w) const
{
    switch (m) {
    case PM_IndicatorWidth:
    case PM_IndicatorHeight:
    case PM_ExclusiveIndicatorHeight:
    case PM_ExclusiveIndicatorWidth:
        return qobject_cast<const QAbstractItemView *>(w) ? 16 : 20;
    case PM_CheckBoxLabelSpacing:
    case PM_RadioButtonLabelSpacing:
        return 5;
    case PM_MenuHMargin:
    case PM_MenuVMargin:
    case PM_LayoutHorizontalSpacing:
    case PM_LayoutVerticalSpacing:
        return 6;
    case PM_MenuBarPanelWidth:
    case PM_MenuPanelWidth:
    case PM_ButtonDefaultIndicator:
    case PM_TabBarTabOverlap:
    case PM_TabBarBaseOverlap:
    case PM_TabBarBaseHeight:
    case PM_ButtonShiftHorizontal:
    case PM_ButtonShiftVertical:
    case PM_TabBarTabShiftVertical:
    case PM_TabBarTabShiftHorizontal:
    case PM_ToolBarFrameWidth:
        return 0;
    case PM_SpinBoxFrameWidth:
    case PM_DefaultFrameWidth:
    case PM_ComboBoxFrameWidth:
        return 1;
    case PM_TabBarTabHSpace:
        return 18;
    case PM_TabBarTabVSpace:
        return 12;
    case PM_HeaderMargin:
        return 5;
    case PM_MenuButtonIndicator:
        return 16;
    case PM_ScrollBarExtent:
        return 12;
    case PM_ScrollBarSliderMin:
        return 40;
    case PM_SliderLength:
    case PM_SliderControlThickness:
        return 20;
    case PM_SliderThickness:
        return 24;
    case PM_ToolBarItemSpacing:
        return 4;
    case PM_ButtonMargin:
        return 10;
    default:
        return QCommonStyle::pixelMetric(m, o, w);
    }
}
int AdwStyle::styleHint(StyleHint h, const QStyleOption *o, const QWidget *w,
                        QStyleHintReturn *out) const
{
    switch (h) {
    case SH_ComboBox_Popup:
    case SH_ComboBox_ListMouseTracking:
    case SH_Menu_MouseTracking:
    case SH_MenuBar_MouseTracking:
    case SH_Menu_Scrollable:
    case SH_Menu_SelectionWrap:
    case SH_Menu_KeyboardSearch:
    case SH_ItemView_ShowDecorationSelected:
        return 1;
    case SH_ComboBox_PopupFrameStyle:
        return QFrame::NoFrame;
    case SH_ComboBox_UseNativePopup:
    case SH_DialogButtonBox_ButtonsHaveIcons:
    case SH_EtchDisabledText:
        return 0;
    case SH_Menu_SubMenuPopupDelay:
        return 225;
    case SH_TabBar_Alignment:
        return Qt::AlignLeft;
    default:
        return QCommonStyle::styleHint(h, o, w, out);
    }
}

QSize AdwStyle::sizeFromContents(ContentsType t, const QStyleOption *o, const QSize &s,
                                 const QWidget *w) const
{
    QSize base = QCommonStyle::sizeFromContents(t, o, s, w);
    const int fm = o ? o->fontMetrics.height() : 16;
    switch (t) {
    case CT_PushButton: {
        auto b = qstyleoption_cast<const QStyleOptionButton *>(o);
        int width = s.width();
        if (b && !b->text.isEmpty() && w) {
            QFont bold = w->font();
            bold.setBold(true);
            width += QFontMetrics(bold).horizontalAdvance(b->text) -
                     o->fontMetrics.horizontalAdvance(b->text);
        }
        return {qMax(34, width + ((b && b->text.isEmpty()) ? 10 : 22)), qMax(34, s.height() + 10)};
    }
    case CT_ToolButton:
        return base.expandedTo(QSize(qMax(32, s.width() + 10), qMax(32, s.height() + 8)));
    case CT_ComboBox:
        return {qMax(58, s.width() + 43), qMax(34, s.height() + 10)};
    case CT_SpinBox: {
        auto spin = qstyleoption_cast<const QStyleOptionSpinBox *>(o);
        if (!spin)
            return base;
        int space = spin->buttonSymbols == QAbstractSpinBox::NoButtons ? 0 : 74;
        if (auto date = qobject_cast<const QDateTimeEdit *>(w); date && date->calendarPopup())
            space = 32;
        return {qMax(28, s.width()) + space + 14, qMax(36, fm + 12)};
    }
    case CT_LineEdit: {
        const auto f = qstyleoption_cast<const QStyleOptionFrame *>(o);
        if (f && f->lineWidth == 0)
            return s;
        return {s.width() + 14, qMax(36, s.height() + 8)};
    }
    case CT_CheckBox:
    case CT_RadioButton:
        return base.expandedTo(QSize(20, 24));
    case CT_TabBarTab:
        return base.expandedTo(QSize(36, 32));
    case CT_MenuBarItem:
        return s + QSize(16, 8);
    case CT_MenuItem: {
        const auto *m = qstyleoption_cast<const QStyleOptionMenuItem *>(o);
        if (!m)
            return base;
        if (m->menuItemType == QStyleOptionMenuItem::Separator && m->text.isEmpty())
            return {10, 13};
        const bool combo = qobject_cast<const QComboBox *>(w);
        int width = m->fontMetrics.horizontalAdvance(m->text.section('\t', 0, 0)) + (combo ? 28 : 22);
        if (!m->icon.isNull() || (!combo && m->maxIconWidth > 0))
            width += qMax(20, m->maxIconWidth + 4);
        if (!combo && m->menuHasCheckableItems)
            width += 22;
        if (m->menuItemType == QStyleOptionMenuItem::SubMenu)
            width += 24;
        if (m->text.contains('\t'))
            width += 20;
        return {qMax(width, combo ? 40 : s.width() + 20),
                qMax(30, qMax(fm + 8, combo ? 0 : s.height() + 6))};
    }
    case CT_ItemViewItem:
        if (qobject_cast<const QListWidget *>(w))
            return {s.width() + 16, qMax(s.height() + 4, 22)};
        return base;
    case CT_ProgressBar: {
        auto bar = qstyleoption_cast<const QStyleOptionProgressBar *>(o);
        if (bar && (bar->state & State_Horizontal))
            return {s.width(), bar->textVisible ? fm + 10 : 8};
        return base;
    }
    default:
        return base;
    }
}

QRect AdwStyle::subElementRect(SubElement e, const QStyleOption *o, const QWidget *w) const
{
    if (o) {
        if (e == SE_LineEditContents) {
            auto f = qstyleoption_cast<const QStyleOptionFrame *>(o);
            return (!f || f->lineWidth > 0) ? o->rect.adjusted(6, 1, -6, -1) : o->rect;
        }
        if (e == SE_ItemViewItemText && qobject_cast<const QListWidget *>(w)) {
            auto box = QCommonStyle::subElementRect(e, o, w);
            auto item = qstyleoption_cast<const QStyleOptionViewItem *>(o);
            if (item && !(item->features & (QStyleOptionViewItem::HasCheckIndicator |
                                            QStyleOptionViewItem::HasDecoration)))
                box.adjust(7, 0, -7, 0);
            return box;
        }
        if (e == SE_PushButtonContents)
            return o->rect.adjusted(3, 1, -3, -1);
    }
    return QCommonStyle::subElementRect(e, o, w);
}

QRect AdwStyle::subControlRect(ComplexControl cc, const QStyleOptionComplex *o, SubControl sc,
                               const QWidget *w) const
{
    if (!o)
        return {};
    QRect r = o->rect;
    auto visual = [&](QRect v) { return visualRect(o->direction, r, v); };
    if (cc == CC_ComboBox) {
        if (sc == SC_ComboBoxFrame || sc == SC_ComboBoxListBoxPopup)
            return r;
        if (sc == SC_ComboBoxArrow)
            return visual(QRect(r.right() - 33, r.y(), 34, r.height()));
        if (sc == SC_ComboBoxEditField)
            return visual(r.adjusted(10, 1, -30, -1));
    }
    if (cc == CC_SpinBox) {
        const auto *spin = qstyleoption_cast<const QStyleOptionSpinBox *>(o);
        const bool buttons = spin && spin->buttonSymbols != QAbstractSpinBox::NoButtons;
        int width = buttons ? qMin(37, qMax(0, (r.width() - 25) / 2)) : 0;
        if (sc == SC_SpinBoxFrame)
            return r;
        if (sc == SC_SpinBoxEditField)
            return visual(r.adjusted(6, 1, -6 - 2 * width, -1));
        if (sc == SC_SpinBoxUp || sc == SC_SpinBoxDown)
            return visual(
                QRect(r.right() + 1 - (sc == SC_SpinBoxUp ? 1 : 2) * width, r.y(), width, r.height()));
    }
    if (cc == CC_ScrollBar || cc == CC_Slider) {
        auto *s = qstyleoption_cast<const QStyleOptionSlider *>(o);
        if (!s)
            return {};
        const bool h = s->orientation == Qt::Horizontal;
        const int length = h ? r.width() : r.height();
        const int cross = h ? r.height() : r.width();
        auto rect = [&](int pos, int thick, int len) {
            return h ? QRect(r.x() + pos, r.y() + (cross - thick) / 2, len, thick)
                     : QRect(r.x() + (cross - thick) / 2, r.y() + pos, thick, len);
        };
        if (cc == CC_ScrollBar) {
            const qint64 range = qint64(s->maximum) - s->minimum;
            // Hand-built style options can supply a negative page step.
            const qint64 total = range + s->pageStep;
            const int minimum = pixelMetric(PM_ScrollBarSliderMin, s, w);
            const int thumb = range <= 0 || s->pageStep < 0
                                  ? length
                                  : qMin(length, qMax(minimum, int(qint64(s->pageStep) * length / total)));
            const int pos = sliderPositionFromValue(s->minimum, s->maximum, s->sliderPosition,
                                                    length - thumb, s->upsideDown);
            if (sc == SC_ScrollBarGroove)
                return r;
            if (sc == SC_ScrollBarSlider)
                return rect(pos, cross, thumb);
            if (sc == SC_ScrollBarSubPage)
                return rect(0, cross, pos);
            if (sc == SC_ScrollBarAddPage)
                return rect(pos + thumb, cross, length - pos - thumb);
            return {};
        }
        const int diameter = qMin(20, qMin(cross, length));
        const int pos = sliderPositionFromValue(s->minimum, s->maximum, s->sliderPosition,
                                                length - diameter, s->upsideDown);
        if (sc == SC_SliderHandle)
            return rect(pos, diameter, diameter);
        if (sc == SC_SliderGroove)
            return rect(0, 4, length);
    }
    return QCommonStyle::subControlRect(cc, o, sc, w);
}
QStyle::SubControl AdwStyle::hitTestComplexControl(ComplexControl cc, const QStyleOptionComplex *o,
                                                   const QPoint &pt, const QWidget *w) const
{
    if (!o)
        return SC_None;
    if (cc == CC_SpinBox)
        for (auto sc : {SC_SpinBoxUp, SC_SpinBoxDown, SC_SpinBoxEditField})
            if (subControlRect(cc, o, sc, w).contains(pt))
                return sc;
    if (cc == CC_ScrollBar)
        for (auto sc : {SC_ScrollBarSlider, SC_ScrollBarSubPage, SC_ScrollBarAddPage})
            if (subControlRect(cc, o, sc, w).contains(pt))
                return sc;
    if (cc == CC_Slider && o->rect.contains(pt))
        return subControlRect(cc, o, SC_SliderHandle, w).contains(pt) ? SC_SliderHandle
                                                                      : SC_SliderGroove;
    return QCommonStyle::hitTestComplexControl(cc, o, pt, w);
}
