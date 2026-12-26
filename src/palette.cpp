#include "paint.h"
#include "style.h"
#include <QAbstractButton>
#include <QAbstractSlider>
#include <QAbstractSpinBox>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QMenu>
#include <QProgressBar>
#include <QSettings>
#include <QStandardPaths>
#include <QTabBar>

namespace
{
QString settingsPath()
{
    // A desktop using another platform theme may still have old Qtct settings on disk.
    const auto platform = qEnvironmentVariable("QT_QPA_PLATFORMTHEME").section(':', 0, 0);
    if (!qEnvironmentVariableIsEmpty("ADW_GTK3_QT_SCHEME") ||
        (platform != "qt5ct" && platform != "qt6ct"))
        return {};
    const QString name = "qt" + QString::number(QT_VERSION_MAJOR) + "ct";
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/" + name + "/" +
           name + ".conf";
}
QString schemePath()
{
    const QString forced = qEnvironmentVariable("ADW_GTK3_QT_SCHEME");
    if (!forced.isEmpty())
        return forced == "system" ? QString() : forced;
    const QString path = settingsPath();
    if (path.isEmpty())
        return {};
    QSettings settings(path, QSettings::IniFormat);
    if (!settings.value("Appearance/custom_palette", false).toBool())
        return {};
    const auto selected = settings.value("Appearance/color_scheme_path").toString();
    const auto name = QFileInfo(selected).fileName().toLower();
    // Honour the native palette for every other selection, including an empty one.
    if (name == "noctalia.colors")
        return selected;
    if (name != "noctalia.conf")
        return {};
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) +
           "/color-schemes/noctalia.colors";
}
QColor rgb(QSettings &file, const QString &key)
{
    const auto values = file.value(key).toStringList();
    if (values.size() == 1)
        return QColor(values.first());
    if (values.size() < 3)
        return {};
    int rgb[3];
    for (int i = 0; i < 3; i++) {
        bool ok = false;
        rgb[i] = values[i].toInt(&ok);
        if (!ok || rgb[i] < 0 || rgb[i] > 255)
            return {};
    }
    return QColor(rgb[0], rgb[1], rgb[2]);
}
bool isMenu(const QWidget *w)
{
    return qobject_cast<const QMenu *>(w) ||
           (w->windowType() == Qt::Popup && qobject_cast<const QComboBox *>(w->parentWidget()));
}
} // namespace

AdwStyle::AdwStyle()
{
    reload();
    debounce.setSingleShot(true);
    debounce.setInterval(140);
    auto reschedule = [this]() { debounce.start(); };
    connect(&files, &QFileSystemWatcher::directoryChanged, this, reschedule);
    connect(&files, &QFileSystemWatcher::fileChanged, this, reschedule);
    connect(&debounce, &QTimer::timeout, this, [this]() {
        if (!active || !qApp || QApplication::closingDown())
            return;
        const bool wasActive = surface.isValid();
        reload();
        watch();
        if (!surface.isValid() && !wasActive)
            return;
        QPalette next = qApp->palette();
        if (!wasActive)
            platformPalette = next;
        if (surface.isValid())
            apply(next);
        else if (next == lastApplied)
            next = platformPalette;
        if (next != qApp->palette()) {
            qApp->setPalette(next);
            lastApplied = qApp->palette();
        }
    });
}

void AdwStyle::reload()
{
    const QString previous = scheme;
    scheme = schemePath();
    if (scheme.isEmpty() || !QFileInfo::exists(scheme)) {
        surface = QColor();
        return;
    }
    if (scheme != previous)
        surface = QColor();
    QSettings colors(scheme, QSettings::IniFormat);
    QColor bg = rgb(colors, "Colors:View/BackgroundNormal");
    QColor fg = rgb(colors, "Colors:View/ForegroundNormal");
    QColor hi = rgb(colors, "Colors:Selection/BackgroundNormal");
    QColor text = rgb(colors, "Colors:Selection/ForegroundNormal");
    QColor menu = rgb(colors, "Colors:Tooltip/BackgroundNormal");
    // Ignore partial files during a palette rewrite. Keep the last complete palette.
    if (bg.isValid() && fg.isValid() && hi.isValid() && text.isValid()) {
        surface = bg;
        ink = fg;
        accent = hi;
        onAccent = text;
        popover = menu.isValid() ? menu : Adw::mix(bg, fg, 8);
    }
}
void AdwStyle::watch()
{
    // Both Qt settings and scheme files may be replaced by an atomic rename.
    QStringList wanted;
    for (const QString &path : {scheme, settingsPath()}) {
        if (path.isEmpty())
            continue;
        QFileInfo f(path);
        if (f.isFile())
            wanted << path;
        if (f.dir().exists())
            wanted << f.absolutePath();
    }
    auto current = files.files() + files.directories();
    for (const QString &path : current)
        if (!wanted.contains(path))
            files.removePath(path);
    for (const QString &path : wanted)
        if (!current.contains(path))
            files.addPath(path);
}
void AdwStyle::apply(QPalette &pal) const
{
    if (!surface.isValid())
        return;
    using P = QPalette;
    using Adw::mix;
    for (auto group : {P::Active, P::Inactive, P::Disabled}) {
        const bool dim = group == P::Disabled;
        const QColor text = dim ? mix(surface, ink, 50) : ink;
        const QColor hi = dim ? mix(surface, accent, 50) : accent;
        for (auto role : {P::WindowText, P::Text, P::ButtonText, P::ToolTipText, P::BrightText})
            pal.setColor(group, role, text);
        pal.setColor(group, P::Base, surface);
        pal.setColor(group, P::Window, surface);
        pal.setColor(group, P::AlternateBase, mix(surface, ink, 5));
        pal.setColor(group, P::Button, mix(surface, ink, dim ? 5 : 10));
        pal.setColor(group, P::Highlight, hi);
        pal.setColor(group, P::HighlightedText, onAccent);
        pal.setColor(group, P::Link, hi);
        pal.setColor(group, P::LinkVisited, hi);
        pal.setColor(group, P::ToolTipBase, popover);
        pal.setColor(group, P::PlaceholderText, mix(surface, ink, 55));
        pal.setColor(group, P::Light, mix(surface, ink, 20));
        pal.setColor(group, P::Midlight, mix(surface, ink, 10));
        pal.setColor(group, P::Mid, mix(surface, ink, 15));
        pal.setColor(group, P::Dark, mix(surface, ink, 3));
        pal.setColor(group, P::Shadow, Adw::alpha(Qt::black, 64));
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        pal.setColor(group, P::Accent, hi);
#endif
    }
}
QPalette AdwStyle::standardPalette() const
{
    QPalette p = QCommonStyle::standardPalette();
    apply(p);
    return p;
}
void AdwStyle::polish(QPalette &p)
{
    QCommonStyle::polish(p);
    // Qt can polish its own default palette again during setPalette().
    // Keep the application's original colours until the opt-in ends.
    if (!active && p != standardPalette())
        platformPalette = p;
    apply(p);
    lastApplied = p;
}
void AdwStyle::polish(QApplication *app)
{
    QCommonStyle::polish(app);
    active = true;
    watch();
}
void AdwStyle::unpolish(QApplication *app)
{
    active = false;
    debounce.stop();
    QCommonStyle::unpolish(app);
}
void AdwStyle::polish(QWidget *w)
{
    QCommonStyle::polish(w);
    if (auto bar = qobject_cast<QProgressBar *>(w)) {
        if (!bar->findChild<QTimer *>("_adwBusyFrame", Qt::FindDirectChildrenOnly)) {
            auto *frame = new QTimer(bar);
            frame->setObjectName("_adwBusyFrame");
            frame->setSingleShot(true);
            frame->setInterval(33);
            connect(frame, &QTimer::timeout, bar, [bar] {
                if (bar->isVisible() && bar->minimum() == 0 && bar->maximum() == 0)
                    bar->update();
            });
        }
    }
    if (!w->testAttribute(Qt::WA_Hover) &&
        (qobject_cast<QAbstractButton *>(w) || qobject_cast<QTabBar *>(w) ||
         qobject_cast<QComboBox *>(w) || qobject_cast<QAbstractSlider *>(w) ||
         qobject_cast<QAbstractSpinBox *>(w))) {
        w->setAttribute(Qt::WA_Hover);
        w->setProperty("_adwQtHover", true);
    }
    if (isMenu(w) && !w->testAttribute(Qt::WA_TranslucentBackground)) {
        w->setProperty("_adwQtNoBackground", w->testAttribute(Qt::WA_NoSystemBackground));
        w->setAttribute(Qt::WA_TranslucentBackground);
        w->setProperty("_adwQtTranslucent", true);
    }
}
void AdwStyle::unpolish(QWidget *w)
{
    if (w->property("_adwQtHover").toBool()) {
        w->setAttribute(Qt::WA_Hover, false);
        w->setProperty("_adwQtHover", {});
    }
    if (w->property("_adwQtTranslucent").toBool()) {
        w->setAttribute(Qt::WA_TranslucentBackground, false);
        w->setAttribute(Qt::WA_NoSystemBackground, w->property("_adwQtNoBackground").toBool());
        w->setProperty("_adwQtTranslucent", {});
        w->setProperty("_adwQtNoBackground", {});
    }
    if (qobject_cast<QProgressBar *>(w))
        delete w->findChild<QTimer *>("_adwBusyFrame", Qt::FindDirectChildrenOnly);
    QCommonStyle::unpolish(w);
}
