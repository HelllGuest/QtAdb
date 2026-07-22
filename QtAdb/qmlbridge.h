#ifndef QMLBRIDGE_H
#define QMLBRIDGE_H

#include <QObject>
#include <QStringList>
#include <QVariantList>

#include "adbprocess.h"
#include "textexplainer.h"
#include "usb_listener.h"
#include "threads/adbthread.h"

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

    // Device Info page (Phase 3a) - populated asynchronously via adbThread, see loadDeviceInfo().
    Q_PROPERTY(QString infoModel READ infoModel NOTIFY deviceInfoChanged)
    Q_PROPERTY(QString infoResolution READ infoResolution NOTIFY deviceInfoChanged)
    Q_PROPERTY(QString infoDensity READ infoDensity NOTIFY deviceInfoChanged)
    Q_PROPERTY(QString infoAndroidId READ infoAndroidId NOTIFY deviceInfoChanged)
    Q_PROPERTY(QString infoAndroidVersion READ infoAndroidVersion NOTIFY deviceInfoChanged)
    Q_PROPERTY(QString infoCpu READ infoCpu NOTIFY deviceInfoChanged)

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

    QString infoModel() const;
    QString infoResolution() const;
    QString infoDensity() const;
    QString infoAndroidId() const;
    QString infoAndroidVersion() const;
    QString infoCpu() const;

    Q_INVOKABLE void loadDeviceInfo();

    // Device Control page (Phase 3b) - power actions and key-event emulation,
    // same adb commands as sp_devControl_power / btnEmulator.
    Q_INVOKABLE void powerOff();
    Q_INVOKABLE void rebootSystem();
    Q_INVOKABLE void rebootRecovery();
    Q_INVOKABLE void rebootBootloader();
    Q_INVOKABLE void sendKeyEvent(int keyCode);

signals:
    void currentPageIndexChanged();
    void deviceListChanged();
    void currentDeviceIndexChanged();
    void deviceInfoChanged();

private:
    adbProcess *process;
    textExplainer *explainer;
    usb_listener *listener;

    QList<device> devList;
    int m_currentPageIndex = 0;
    int m_currentDeviceIndex = -1;

    QString m_infoModel = "Loading...";
    QString m_infoResolution = "Loading...";
    QString m_infoDensity = "Loading...";
    QString m_infoAndroidId = "Loading...";
    QString m_infoAndroidVersion = "Loading...";
    QString m_infoCpu = "Loading...";
};

#endif // QMLBRIDGE_H
