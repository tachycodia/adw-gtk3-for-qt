#include "../src/icons.h"
#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QDebug>
#include <QDir>
#include <QImage>
#include <QListWidget>
#include <QMenu>
#include <QTableView>
#include <QTreeView>
#include <QProgressBar>
#include <QSaveFile>
#include <QSettings>
#include <QSpinBox>
#include <QStyleFactory>
#include <QStyleOption>
#include <QTemporaryDir>
#include <QTest>
#include <QVBoxLayout>

#define VERIFY(test)                                                                                    \
    do {                                                                                                \
        if (!(test)) {                                                                                  \
            qCritical() << "failed at line" << __LINE__ << #test;                                       \
            return 1;                                                                                   \
        }                                                                                               \
    } while (false)
static QByteArray themeData(bool light)
{
    QByteArray theme = "[Colors:View]\n";
    theme += light ? "BackgroundNormal=244,238,215\nForegroundNormal=27,26,24\n"
                   : "BackgroundNormal=41,37,20\nForegroundNormal=243,243,242\n";
    theme += "[Colors:Selection]\nBackgroundNormal=228,202,103\nForegroundNormal=37,34,24\n[Colors:"
             "Tooltip]\nBackgroundNormal=55,49,27\n";
    return theme;
}
static bool update(const QString &file, bool light)
{
    QSaveFile target(file);
    if (!target.open(QIODevice::WriteOnly))
        return false;
    const auto theme = themeData(light);
    return target.write(theme) == theme.size() && target.commit();
}
static int checkIcons()
{
    QTemporaryDir root;
    VERIFY(root.isValid());
    VERIFY(QDir(root.path()).mkpath("probe/actions"));
    QFile index(root.filePath("probe/index.theme"));
    VERIFY(index.open(QIODevice::WriteOnly));
    index.write("[Icon Theme]\nName=probe\nDirectories=actions\n[actions]\nSize=16\n"
                "Type=Scalable\nMinSize=1\nMaxSize=256\n");
    index.close();
    QFile svg(root.filePath("probe/actions/vector-symbolic.svg"));
    VERIFY(svg.open(QIODevice::WriteOnly));
    svg.write("<svg xmlns='http://www.w3.org/2000/svg' width='16' height='16'>"
              "<rect width='16' height='16'/></svg>");
    svg.close();
    QPixmap fixed(16, 16);
    fixed.fill(Qt::red);
    VERIFY(fixed.save(root.filePath("probe/actions/fixed-symbolic.png")));
    const auto paths = QIcon::themeSearchPaths();
    const auto theme = QIcon::themeName();
    QIcon::setThemeSearchPaths({root.path()});
    QIcon::setThemeName("probe");
    const auto raster = QIcon::fromTheme("fixed-symbolic");
    const auto vector = QIcon::fromTheme("vector-symbolic");
    if (vector.isNull())
        qWarning() << "SVG icon engine unavailable, skipping vector check";
    QImage image(64, 64, QImage::Format_ARGB32);
    for (qreal scale : {1., 1.25, 1.5, 1.75, 2.}) {
        image.setDevicePixelRatio(scale);
        QPainter painter(&image);
        auto tint = [&](const QIcon &icon) {
            return Adw::tintedPixmap(icon, fixed.size(), Qt::green, &painter, nullptr);
        };
        const auto png = tint(raster);
        VERIFY(png.size() == fixed.size() && png.devicePixelRatio() == 1);
        VERIFY(tint(QIcon(fixed)).isNull());
        if (!vector.isNull()) {
            const auto pixmap = tint(vector);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            // With high DPI enabled Qt 5 uses the screen instead of the image's DPR.
            if (qApp->testAttribute(Qt::AA_UseHighDpiPixmaps))
                scale = qApp->devicePixelRatio();
#endif
            VERIFY(pixmap.size() == fixed.size() * scale);
            VERIFY(qFuzzyCompare(pixmap.devicePixelRatio(), scale));
            VERIFY(pixmap.toImage().pixelColor(pixmap.rect().bottomRight()) == QColor(Qt::green));
        }
        const auto icon = Adw::symbolic(raster, fixed.size(), Qt::green, &painter, nullptr);
        VERIFY(icon.pixmap(fixed.size(), QIcon::Disabled).toImage().pixelColor(8, 8) == QColor(Qt::green));
    }
    QIcon::setThemeSearchPaths(paths);
    QIcon::setThemeName(theme);
    return 0;
}
static int checkItems()
{
    QTableView table;
    QTreeView tree;
    QListView list;
    QListWidget widget;
    for (auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
        QImage reference;
        for (auto view : QList<QAbstractItemView *>{&table, &tree, &list, &widget}) {
            QImage image(160, 8 * 32, QImage::Format_ARGB32);
            image.fill(Qt::transparent);
            QPainter painter(&image);
            for (int row = 0; row < 8; ++row) {
                QStyleOptionViewItem item;
                item.rect = QRect(0, row * 32, 160, 32);
                item.direction = direction;
                item.displayAlignment = Qt::AlignLeft | Qt::AlignVCenter;
                item.text = "Example";
                item.features = QStyleOptionViewItem::HasDisplay;
                item.state = QStyle::State_Enabled | QStyle::State_Active;
                if (row % 2)
                    item.features |= QStyleOptionViewItem::Alternate;
                if (row == 1)
                    item.state |= QStyle::State_MouseOver;
                if (row == 2)
                    item.state |= QStyle::State_HasFocus;
                if (row == 3) {
                    item.palette.setColor(QPalette::Text, Qt::red);
                    item.backgroundBrush = Qt::yellow;
                }
                if (row >= 4)
                    item.state |= QStyle::State_Selected;
                if (row == 5)
                    item.state &= ~QStyle::State_Active;
                if (row >= 6)
                    item.state &= ~QStyle::State_Enabled;
                view->style()->drawControl(QStyle::CE_ItemViewItem, &item, &painter, view);
            }
            painter.end();
            if (view == &table)
                reference = image;
            VERIFY((image == reference) == (view != &widget));
            VERIFY(image.pixelColor(10, 3 * 32 + 1) == QColor(Qt::yellow));
            VERIFY((image.pixelColor(0, 4 * 32 + 16).alpha() == 0) == (view == &widget));
        }
    }
    return 0;
}
static int checkGeometry(QStyle *style)
{
    using S = QStyle;
    VERIFY(style->hitTestComplexControl(S::CC_Slider, nullptr, QPoint()) == S::SC_None);
    QStyleOptionSlider scroll;
    scroll.rect = QRect(0, 0, 160, 12);
    scroll.orientation = Qt::Horizontal;
    scroll.minimum = 0;
    scroll.maximum = 100;
    scroll.pageStep = -100;
    VERIFY(style->subControlRect(S::CC_ScrollBar, &scroll, S::SC_ScrollBarSlider) == scroll.rect);
    scroll.pageStep = 0;
    VERIFY(style->subControlRect(S::CC_ScrollBar, &scroll, S::SC_ScrollBarSlider).width() == 40);

    for (auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
        for (int width : {10, 24, 26, 40}) {
            QStyleOptionSpinBox spin;
            spin.rect = QRect(0, 0, width, 34);
            spin.direction = direction;
            spin.buttonSymbols = QAbstractSpinBox::PlusMinus;
            spin.frame = true;
            auto render = [&](QStyle::SubControls parts) {
                QImage image(spin.rect.size(), QImage::Format_ARGB32);
                image.fill(Qt::transparent);
                QPainter painter(&image);
                spin.subControls = parts;
                style->drawComplexControl(S::CC_SpinBox, &spin, &painter);
                painter.end();
                return image;
            };
            const auto frame = render(S::SC_SpinBoxFrame);
            for (auto part : {S::SC_SpinBoxUp, S::SC_SpinBoxDown}) {
                const auto painted = render(S::SC_SpinBoxFrame | part);
                const QRect button = style->subControlRect(S::CC_SpinBox, &spin, part);
                VERIFY((painted == frame) == button.isEmpty());
                for (int x = 0; x < width; ++x)
                    if (!button.contains(x, 17))
                        VERIFY(painted.pixel(x, 17) == frame.pixel(x, 17));
            }
        }
    }
    return 0;
}
class PaletteEvents : public QObject
{
  public:
    int count = 0;
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (object == qApp && event->type() == QEvent::ApplicationPaletteChange)
            ++count;
        return false;
    }
};
class CountFrames : public QProgressBar
{
  public:
    int frames = 0;
    void paintEvent(QPaintEvent *ev) override
    {
        ++frames;
        QProgressBar::paintEvent(ev);
    }
};
int main(int argc, char **argv)
{
    QTemporaryDir dir;
    VERIFY(dir.isValid());
    auto file = dir.filePath("color-schemes/noctalia.colors");
    VERIFY(QDir(dir.path()).mkpath("color-schemes"));
    qunsetenv("ADW_GTK3_QT_SCHEME");
    qputenv("XDG_DATA_HOME", dir.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", dir.path().toUtf8());
    qputenv("QT_QPA_PLATFORMTHEME", "adw-test");
    qunsetenv("QT_STYLE_OVERRIDE");
    QApplication app(argc, argv);
    VERIFY(checkIcons() == 0);
    const QString key = "adw-gtk3-for-qt";
    VERIFY(QStyleFactory::keys().contains(key));
    // Exercise the plugin with no Qtct or Noctalia installed.
    VERIFY(app.setStyle(key));
    VERIFY(checkItems() == 0);
    VERIFY(checkGeometry(app.style()) == 0);
    QPalette plain;
    const QColor windowColor("#283044");
    plain.setColor(QPalette::Window, windowColor);
    plain.setColor(QPalette::Highlight, QColor("#7c95ec"));
    app.setPalette(plain);
    VERIFY(app.palette().window().color() == windowColor);
    VERIFY(app.palette().highlight().color() == QColor("#7c95ec"));
    const auto ct = QString("qt%1ct").arg(QT_VERSION_MAJOR);
    QSettings prefs(dir.filePath(ct + "/" + ct + ".conf"), QSettings::IniFormat);
    auto select = [&](QString path, bool enabled = true) {
        prefs.setValue("Appearance/custom_palette", enabled);
        prefs.setValue("Appearance/color_scheme_path", path);
        prefs.sync();
    };
    auto waitForColor = [&](QColor expected) {
        for (int i = 0; i < 40 && app.palette().window().color() != expected; ++i)
            QTest::qWait(50);
        return app.palette().window().color() == expected;
    };
    VERIFY(update(file, false));
    select(file);
    // Another desktop should ignore even a complete set of old Qtct files.
    VERIFY(app.setStyle(key));
    app.setPalette(plain);
    VERIFY(app.palette().window().color() == windowColor);
    qputenv("QT_QPA_PLATFORMTHEME", "qt6ct");
    select({});
    VERIFY(app.setStyle(key));
    app.setPalette(plain);
    VERIFY(app.palette().window().color() == windowColor);
    select("other.conf");
    QTest::qWait(230);
    VERIFY(app.palette().window().color() == windowColor);
    select("noctalia.conf");
    VERIFY(waitForColor(QColor(41, 37, 20)));
    select(file, false);
    VERIFY(waitForColor(windowColor));
    select(file);
    VERIFY(waitForColor(QColor(41, 37, 20)));
    select("other.colors");
    VERIFY(waitForColor(windowColor));
    select(file);
    VERIFY(waitForColor(QColor(41, 37, 20)));
    const QColor dark(41, 37, 20), light(244, 238, 215);
    // Replace the entire Qtct configuration, including while opted out.
    for (bool enabled : {false, true, false, true}) {
        QSaveFile config(prefs.fileName());
        VERIFY(config.open(QIODevice::WriteOnly));
        const QByteArray data = QByteArray("[Appearance]\ncustom_palette=true\ncolor_scheme_path=") +
                                (enabled ? "noctalia.conf\n" : "other.conf\n");
        VERIFY(config.write(data) == data.size() && config.commit());
        VERIFY(waitForColor(enabled ? dark : windowColor));
    }
    auto overwrite = [&](const QByteArray &data) {
        QFile out(file);
        return out.open(QIODevice::WriteOnly) && out.write(data) == data.size();
    };
    for (bool bright : {true, false}) {
        VERIFY(overwrite(themeData(bright)));
        VERIFY(waitForColor(bright ? light : dark));
    }
    VERIFY(overwrite("[Colors:View]\nBackgroundNormal=1,2,3\n"));
    QTest::qWait(300);
    VERIFY(app.palette().window().color() == dark);
    VERIFY(overwrite(themeData(true)));
    VERIFY(waitForColor(light));
    VERIFY(QFile::remove(file));
    VERIFY(waitForColor(windowColor));
    VERIFY(update(file, false));
    VERIFY(waitForColor(dark));

    PaletteEvents events;
    app.installEventFilter(&events);
    VERIFY(update(dir.filePath("color-schemes/unrelated"), true));
    VERIFY(update(dir.filePath(ct + "/unrelated"), true));
    QTest::qWait(350);
    VERIFY(events.count == 0 && app.palette().window().color() == dark);
    app.removeEventFilter(&events);

    const auto first = dir.filePath("one.colors");
    const auto second = dir.filePath("two.colors");
    VERIFY(update(first, false));
    VERIFY(QFile::remove(file));
    VERIFY(QFile::link(first, file));
    QTest::qWait(300);
    for (bool bright : {true, false}) {
        VERIFY(update(first, bright));
        VERIFY(waitForColor(bright ? light : dark));
    }
    VERIFY(update(second, false));
    VERIFY(QFile::remove(file));
    VERIFY(QFile::link(second, file));
    QTest::qWait(300);
    VERIFY(update(second, true));
    VERIFY(waitForColor(light));
    VERIFY(update(second, false));
    VERIFY(waitForColor(dark));

    // Recreating a missing target only notifies its own directory.
    VERIFY(QFile::remove(second));
    VERIFY(waitForColor(windowColor));
    VERIFY(update(second, false));
    VERIFY(waitForColor(dark));
    QObject owner;
    auto retained = app.style();
    retained->setParent(&owner);
    app.setStyle("Fusion");
    VERIFY(update(second, true));
    QTest::qWait(300);
    app.setStyle(retained);
    VERIFY(waitForColor(light));
    VERIFY(update(second, false));
    VERIFY(waitForColor(dark));
    qputenv("ADW_GTK3_QT_SCHEME", "system");
    VERIFY(app.setStyle(key));
    app.setPalette(plain);
    VERIFY(app.palette().window().color() == windowColor);
    qputenv("ADW_GTK3_QT_SCHEME", file.toUtf8());
    auto style = QStyleFactory::create(key);
    VERIFY(style);
    app.setStyle(style);
    app.setPalette(style->standardPalette());
    VERIFY(app.styleSheet().isEmpty());
    VERIFY(app.palette().window().color() == QColor(41, 37, 20));
    VERIFY(app.palette().highlight().color() == QColor(228, 202, 103));
    QWidget window;
    QVBoxLayout layout(&window);
    QComboBox combo;
    combo.addItems({"Text below icons", "Text next to icons", "Icons", "Text"});
    combo.setCurrentIndex(1);
    combo.setMinimumWidth(170);
    QSpinBox spin;
    layout.addWidget(&combo);
    layout.addWidget(&spin);
    CountFrames progress;
    progress.setRange(0, 0);
    layout.addWidget(&progress);
    window.show();
    QTest::qWait(200);
    VERIFY(progress.frames >= 3);
    progress.setRange(0, 100);
    progress.setValue(50);
    QTest::qWait(80);
    int settled = progress.frames;
    QTest::qWait(100);
    VERIFY(progress.frames == settled);
    for (auto direction : {Qt::LeftToRight, Qt::RightToLeft}) {
        spin.setLayoutDirection(direction);
        const int y = spin.height() / 2;
        auto x = [&](int distance) {
            return direction == Qt::LeftToRight ? spin.width() - distance : distance;
        };
        QTest::mouseClick(&spin, Qt::LeftButton, {}, QPoint(x(16), y));
        VERIFY(spin.value() == 1);
        QTest::mouseClick(&spin, Qt::LeftButton, {}, QPoint(x(53), y));
        VERIFY(spin.value() == 0);
    }
    combo.showPopup();
    QTest::qWait(80);
    auto view = combo.view();
    auto popup = view->window();
    VERIFY(popup->isVisible());
    const QRect row = view->visualRect(view->currentIndex());
    VERIFY(row.height() >= 30);
    VERIFY(popup->height() >= 4 * row.height() + 12);
    const auto image = popup->grab().toImage();
    VERIFY(image.pixelColor(0, 0).alpha() < 20);
    QPoint offset = view->viewport()->mapTo(popup, QPoint(0, 0));
    QColor gutter = image.pixelColor((offset + QPoint(2, row.center().y())) * image.devicePixelRatio());
    QColor selected = image.pixelColor((offset + QPoint(row.right() - 14, row.center().y())) *
                                       image.devicePixelRatio());
    VERIFY(gutter == QColor(55, 49, 27));
    VERIFY(selected != gutter && selected != app.palette().highlight().color());
    QTest::keyClick(view, Qt::Key_Down);
    QTest::keyClick(view, Qt::Key_Return);
    QTest::qWait(100);
    VERIFY(combo.currentIndex() == 2);
    combo.showPopup();
    QTest::qWait(50);
    QTest::keyClick(view, Qt::Key_Escape);
    QTest::qWait(60);
    VERIFY(!popup->isVisible() && combo.currentIndex() == 2);
    QMenu menu;
    menu.addAction("Open");
    menu.addSeparator();
    menu.addAction("Close");
    menu.popup({40, 40});
    QTest::qWait(50);
    VERIFY(menu.grab().toImage().pixelColor(0, 0).alpha() < 20);
    menu.hide();
    for (bool light : {true, false}) {
        VERIFY(update(file, light));
        const auto expected = light ? QColor(244, 238, 215) : QColor(41, 37, 20);
        VERIFY(waitForColor(expected));
    }
    app.setStyle("Fusion");
    VERIFY(app.style()->objectName() == "fusion");
    qInfo() << "Passed with Qt" << qVersion();
}
