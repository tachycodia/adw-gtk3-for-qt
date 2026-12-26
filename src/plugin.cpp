#include "style.h"
#include <QStylePlugin>
class AdwPlugin final : public QStylePlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QStyleFactoryInterface_iid FILE "style.json")
  public:
    QStyle *create(const QString &key) override
    {
        if (key.compare(QLatin1String("adw-gtk3-for-qt"), Qt::CaseInsensitive) == 0)
            return new AdwStyle;
        return nullptr;
    }
};
#include "plugin.moc"
