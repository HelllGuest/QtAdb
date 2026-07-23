#ifndef QMLBRIDGE_H
#define QMLBRIDGE_H

#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QTimer>

#include "adbprocess.h"
#include "textexplainer.h"
#include "usb_listener.h"
#include "threads/adbthread.h"
#include "threads/thread_monitor.h"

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

    // DPI/resolution change forms (Phase 3a) - same commands as sp_dpiChanger / sp_wmsize.
    Q_PROPERTY(QString dpiManageInfo READ dpiManageInfo NOTIFY dpiManageInfoChanged)
    Q_PROPERTY(QString resolutionManageInfo READ resolutionManageInfo NOTIFY resolutionManageInfoChanged)

    // CPU/mem live monitor (Phase 3a) - same polling pattern as MainWindow::setCurrentDevice's thread_monitor.
    Q_PROPERTY(double cpuUsage READ cpuUsage NOTIFY monitorUpdated)
    Q_PROPERTY(double memUsage READ memUsage NOTIFY monitorUpdated)

    // Package Manager (Phase 3c) - list/filter same as sp_packages, "pm list packages".
    Q_PROPERTY(QVariantList packageList READ packageList NOTIFY packageListChanged)
    Q_PROPERTY(bool packageListLoading READ packageListLoading NOTIFY packageListLoadingChanged)

    // APK install flow (Phase 3c) - same as sp_installer.
    Q_PROPERTY(bool installInProgress READ installInProgress NOTIFY installStatusChanged)
    Q_PROPERTY(QString installStatus READ installStatus NOTIFY installStatusChanged)

    // Package detail/profile (Phase 3c) - same as tp_packageProfile.
    Q_PROPERTY(QString selectedPackageName READ selectedPackageName NOTIFY selectedPackageChanged)
    Q_PROPERTY(QString selectedPackagePath READ selectedPackagePath NOTIFY selectedPackageChanged)
    Q_PROPERTY(QString selectedPackageInstaller READ selectedPackageInstaller NOTIFY selectedPackageChanged)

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

    // DPI/resolution change forms (Phase 3a).
    QString dpiManageInfo() const;
    QString resolutionManageInfo() const;
    Q_INVOKABLE void refreshDpiManageInfo();
    Q_INVOKABLE void refreshResolutionManageInfo();
    Q_INVOKABLE void setDensity(QString value);
    Q_INVOKABLE void setResolution(QString width, QString height);

    // CPU/mem live monitor.
    double cpuUsage() const;
    double memUsage() const;

    // Package Manager (Phase 3c).
    QVariantList packageList() const;
    bool packageListLoading() const;
    Q_INVOKABLE void refreshPackages(bool enabledOnly, bool disabledOnly, bool systemOnly, bool thirdPartyOnly);

    bool installInProgress() const;
    QString installStatus() const;
    Q_INVOKABLE void installApk(QString filePath);

    QString selectedPackageName() const;
    QString selectedPackagePath() const;
    QString selectedPackageInstaller() const;
    Q_INVOKABLE void selectPackage(QString packageName);
    Q_INVOKABLE void uninstallSelectedPackage();
    Q_INVOKABLE void clearSelectedPackageData();
    Q_INVOKABLE void enableSelectedPackage();
    Q_INVOKABLE void disableSelectedPackage();

signals:
    void currentPageIndexChanged();
    void deviceListChanged();
    void currentDeviceIndexChanged();
    void deviceInfoChanged();
    void dpiManageInfoChanged();
    void resolutionManageInfoChanged();
    void monitorUpdated();
    void packageListChanged();
    void packageListLoadingChanged();
    void installStatusChanged();
    void selectedPackageChanged();

private slots:
    void onMonitorUpdate(float cpu, float mem);

private:
    void restartMonitor();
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

    QString m_dpiManageInfo = "";
    QString m_resolutionManageInfo = "";

    thread_monitor *monitorThread = nullptr;
    QTimer *monitorTimer = nullptr;
    double m_cpuUsage = 0;
    double m_memUsage = 0;

    QVariantList m_packageList;
    bool m_packageListLoading = false;

    bool m_installInProgress = false;
    QString m_installStatus = "";

    QString m_selectedPackageName = "";
    QString m_selectedPackagePath = "";
    QString m_selectedPackageInstaller = "";
};

#endif // QMLBRIDGE_H
