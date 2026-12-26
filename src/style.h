#pragma once
#include <QCommonStyle>
#include <QFileSystemWatcher>
#include <QPalette>
#include <QTimer>

class AdwStyle final : public QCommonStyle
{
    Q_OBJECT
  public:
    AdwStyle();
    QPalette standardPalette() const override;
    void polish(QApplication *) override;
    void unpolish(QApplication *) override;
    void polish(QWidget *) override;
    void unpolish(QWidget *) override;
    void polish(QPalette &) override;
    int pixelMetric(PixelMetric, const QStyleOption *, const QWidget *) const override;
    int styleHint(StyleHint, const QStyleOption *, const QWidget *, QStyleHintReturn *) const override;
    QSize sizeFromContents(ContentsType, const QStyleOption *, const QSize &,
                           const QWidget *) const override;
    QRect subControlRect(ComplexControl, const QStyleOptionComplex *, SubControl,
                         const QWidget *) const override;
    SubControl hitTestComplexControl(ComplexControl, const QStyleOptionComplex *, const QPoint &,
                                     const QWidget *) const override;
    QRect subElementRect(SubElement, const QStyleOption *, const QWidget *) const override;
    void drawPrimitive(PrimitiveElement, const QStyleOption *, QPainter *,
                       const QWidget *) const override;
    void drawControl(ControlElement, const QStyleOption *, QPainter *, const QWidget *) const override;
    void drawComplexControl(ComplexControl, const QStyleOptionComplex *, QPainter *,
                            const QWidget *) const override;

  private:
    bool reload();
    void refresh(QApplication *);
    void watch();
    void apply(QPalette &) const;
    QString scheme, settings, canonicalScheme, canonicalSettings;
    QColor surface, ink, accent, onAccent, popover;
    QPalette platformPalette, lastApplied;
    QFileSystemWatcher files;
    QTimer debounce;
    bool active = false;
};
