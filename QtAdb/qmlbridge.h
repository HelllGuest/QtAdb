#ifndef QMLBRIDGE_H
#define QMLBRIDGE_H

#include <QObject>
#include <QStringList>
#include <QVariantList>

#include "adbprocess.h"
#include "textexplainer.h"
#include "usb_listener.h"

// Exposes C++ backend state/actions to QML during the Qt Quick migration.
// Grows incrementally as pages get ported (see MIGRATION_ROADMAP.md Phase 2+).
class QmlBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString appVersion READ appVersion CONSTANT)
    Q_PROPERTY(QStringList navItems READ navItems CONSTANT)
    Q_PROPERTY(int currentPageIndex READ currentPageIndex WRITE setCurrentPageIndex NOTIFY currentPageIndexChanged)
    Q_PROPERTY(QVariantList deviceList READ deviceList NOTIFY deviceListChanged)
    Q_PROPERTY(int currentDeviceIndex READ currentDeviceIndex WRITE setCurrentDeviceIndex NOTIFY currentDeviceIndexChanged)
    Q_PROPERTY(QString currentDeviceSummary READ currentDeviceSummary NOTIFY currentDeviceIndexChanged)
    Q_PROPERTY(bool deviceConnected READ deviceConnected NOTIFY currentDeviceIndexChanged)

public:
    explicit QmlBridge(QObject *parent = nullptr);

    QString appVersion() const;

    QStringList navItems() const;
    int currentPageIndex() const;
    void setCurrentPageIndex(int index);

    QVariantList deviceList() const;
    int currentDeviceIndex() const;
    void setCurrentDeviceIndex(int index);
    QString currentDeviceSummary() const;
    bool deviceConnected() const;

    Q_INVOKABLE void refreshDevices();

signals:
    void currentPageIndexChanged();
    void deviceListChanged();
    void currentDeviceIndexChanged();

private:
    adbProcess *process;
    textExplainer *explainer;
    usb_listener *listener;

    QList<device> devList;
    int m_currentPageIndex = 0;
    int m_currentDeviceIndex = -1;
};

#endif // QMLBRIDGE_H
