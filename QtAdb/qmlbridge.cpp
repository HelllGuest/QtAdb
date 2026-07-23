#include "qmlbridge.h"

#include <QCoreApplication>
#include <QVariantMap>
#include <QUrl>

QmlBridge::QmlBridge(QObject *parent)
    : QObject(parent)
{
    process = new adbProcess();
    explainer = new textExplainer();
    listener = new usb_listener();

    connect(listener, &usb_listener::DeviceChanged, this, &QmlBridge::refreshDevices);
    qApp->installNativeEventFilter(listener);
    connect(this, &QmlBridge::currentDeviceIndexChanged, this, &QmlBridge::restartMonitor);

    process->run("adb server");
    refreshDevices();
}

QString QmlBridge::appVersion() const
{
    return QCoreApplication::applicationVersion();
}

QStringList QmlBridge::navItems() const
{
    // Order matches MainWindow::addIndexItems() (Phase 3 will port each page).
    return {
        "Device Info",
        "Activation",
        "Package Manager",
        "Device Control",
        "Recovery",
        "Others",
        "About",
    };
}

int QmlBridge::currentPageIndex() const
{
    return m_currentPageIndex;
}

void QmlBridge::setCurrentPageIndex(int index)
{
    if (index < 0 || index >= navItems().size() || index == m_currentPageIndex)
        return;

    m_currentPageIndex = index;
    emit currentPageIndexChanged();
}

QVariantList QmlBridge::deviceList() const
{
    QVariantList list;
    for (const device &dev : devList) {
        QVariantMap entry;
        entry["model"] = dev.model;
        entry["addr"] = dev.addr;
        entry["state"] = dev.state;
        list.append(entry);
    }
    return list;
}

int QmlBridge::currentDeviceIndex() const
{
    return m_currentDeviceIndex;
}

void QmlBridge::setCurrentDeviceIndex(int index)
{
    if (index < 0 || index >= devList.size() || index == m_currentDeviceIndex)
        return;

    m_currentDeviceIndex = index;
    emit currentDeviceIndexChanged();
}

QString QmlBridge::currentDeviceSummary() const
{
    if (!deviceConnected())
        return "Please select a device";

    return explainer->get_words_after(devList[m_currentDeviceIndex].model, ":");
}

bool QmlBridge::deviceConnected() const
{
    return m_currentDeviceIndex >= 0 && m_currentDeviceIndex < devList.size();
}

void QmlBridge::refreshDevices()
{
    devList = explainer->getDevList_windows(process->run("adb devices -l"));

    if (devList.isEmpty())
        m_currentDeviceIndex = -1;
    else if (m_currentDeviceIndex < 0 || m_currentDeviceIndex >= devList.size())
        m_currentDeviceIndex = 0;

    emit deviceListChanged();
    emit currentDeviceIndexChanged();
}

QString QmlBridge::infoModel() const { return m_infoModel; }
QString QmlBridge::infoResolution() const { return m_infoResolution; }
QString QmlBridge::infoDensity() const { return m_infoDensity; }
QString QmlBridge::infoAndroidId() const { return m_infoAndroidId; }
QString QmlBridge::infoAndroidVersion() const { return m_infoAndroidVersion; }
QString QmlBridge::infoCpu() const { return m_infoCpu; }

void QmlBridge::loadDeviceInfo()
{
    if (!deviceConnected())
        return;

    device dev = devList[m_currentDeviceIndex];

    m_infoModel = "Loading...";
    m_infoResolution = "Loading...";
    m_infoDensity = "Loading...";
    m_infoAndroidId = "Loading...";
    m_infoAndroidVersion = "Loading...";
    m_infoCpu = "Loading...";
    emit deviceInfoChanged();

    refreshDpiManageInfo();
    refreshResolutionManageInfo();

    // Same commands/threading pattern as pageMaker::createPage_devInfo(); each
    // adbThread runs one blocking `adb shell` call off the UI thread and
    // reports back via signal_output.
    auto *modelThread = new adbThread(this);
    modelThread->initThread("adb shell getprop ro.product.model", dev);
    connect(modelThread, &adbThread::signal_output, this, [this](QString v) { m_infoModel = v; emit deviceInfoChanged(); });
    connect(modelThread, &QThread::finished, modelThread, &QObject::deleteLater);
    modelThread->start();

    auto *resolutionThread = new adbThread(this);
    resolutionThread->initThread("adb shell wm size", dev, ": ");
    connect(resolutionThread, &adbThread::signal_output, this, [this](QString v) { m_infoResolution = v; emit deviceInfoChanged(); });
    connect(resolutionThread, &QThread::finished, resolutionThread, &QObject::deleteLater);
    resolutionThread->start();

    auto *densityThread = new adbThread(this);
    densityThread->initThread("adb shell wm density", dev);
    connect(densityThread, &adbThread::signal_output, this, [this](QString v) { m_infoDensity = v; emit deviceInfoChanged(); });
    connect(densityThread, &QThread::finished, densityThread, &QObject::deleteLater);
    densityThread->start();

    auto *androidIdThread = new adbThread(this);
    androidIdThread->initThread("adb shell settings get secure android_id", dev);
    connect(androidIdThread, &adbThread::signal_output, this, [this](QString v) { m_infoAndroidId = v; emit deviceInfoChanged(); });
    connect(androidIdThread, &QThread::finished, androidIdThread, &QObject::deleteLater);
    androidIdThread->start();

    auto *versionThread = new adbThread(this);
    versionThread->initThread("adb shell getprop ro.build.version.release", dev);
    connect(versionThread, &adbThread::signal_output, this, [this](QString v) { m_infoAndroidVersion = v; emit deviceInfoChanged(); });
    connect(versionThread, &QThread::finished, versionThread, &QObject::deleteLater);
    versionThread->start();

    auto *cpuThread = new adbThread(this);
    cpuThread->initThread("adb shell cat /proc/cpuinfo", dev, "#CPU#");
    connect(cpuThread, &adbThread::signal_output, this, [this](QString v) { m_infoCpu = v; emit deviceInfoChanged(); });
    connect(cpuThread, &QThread::finished, cpuThread, &QObject::deleteLater);
    cpuThread->start();
}

void QmlBridge::powerOff()
{
    if (!deviceConnected())
        return;
    process->run("adb shell reboot -p", devList[m_currentDeviceIndex]);
}

void QmlBridge::rebootSystem()
{
    if (!deviceConnected())
        return;
    process->run("adb reboot", devList[m_currentDeviceIndex]);
}

void QmlBridge::rebootRecovery()
{
    if (!deviceConnected())
        return;
    process->run("adb reboot recovery", devList[m_currentDeviceIndex]);
}

void QmlBridge::rebootBootloader()
{
    if (!deviceConnected())
        return;
    process->run("adb reboot bootloader", devList[m_currentDeviceIndex]);
}

void QmlBridge::sendKeyEvent(int keyCode)
{
    if (!deviceConnected())
        return;
    process->run(QString("adb shell input keyevent %1").arg(keyCode), devList[m_currentDeviceIndex]);
}

QString QmlBridge::dpiManageInfo() const { return m_dpiManageInfo; }
QString QmlBridge::resolutionManageInfo() const { return m_resolutionManageInfo; }

void QmlBridge::refreshDpiManageInfo()
{
    if (!deviceConnected())
        return;
    m_dpiManageInfo = process->run("adb shell wm density", devList[m_currentDeviceIndex])
                          .replace("Physical density", "Physical")
                          .replace("Override density", "Current")
                          .simplified();
    emit dpiManageInfoChanged();
}

void QmlBridge::refreshResolutionManageInfo()
{
    if (!deviceConnected())
        return;
    m_resolutionManageInfo = process->run("adb shell wm size", devList[m_currentDeviceIndex])
                                 .replace("Physical size", "Physical")
                                 .replace("Override size", "Current")
                                 .simplified();
    emit resolutionManageInfoChanged();
}

void QmlBridge::setDensity(QString value)
{
    if (!deviceConnected() || !value.toInt())
        return;
    process->run("adb shell wm density " + value.simplified(), devList[m_currentDeviceIndex]);
    refreshDpiManageInfo();
}

void QmlBridge::setResolution(QString width, QString height)
{
    if (!deviceConnected() || !width.toInt() || !height.toInt())
        return;
    process->run("adb shell wm size " + width.simplified() + "x" + height.simplified(), devList[m_currentDeviceIndex]);
    refreshResolutionManageInfo();
}

double QmlBridge::cpuUsage() const { return m_cpuUsage; }
double QmlBridge::memUsage() const { return m_memUsage; }

void QmlBridge::restartMonitor()
{
    if (monitorTimer) {
        monitorTimer->stop();
        monitorTimer->deleteLater();
        monitorTimer = nullptr;
    }
    if (monitorThread) {
        monitorThread->disconnect();
        monitorThread->quit();
        monitorThread->deleteLater();
        monitorThread = nullptr;
    }

    m_cpuUsage = 0;
    m_memUsage = 0;
    emit monitorUpdated();

    if (!deviceConnected())
        return;

    // Same polling pattern as MainWindow::setCurrentDevice: a background
    // thread_monitor sampled every 2s via a QTimer on the UI thread.
    monitorThread = new thread_monitor(devList[m_currentDeviceIndex]);
    monitorTimer = new QTimer(this);
    connect(monitorTimer, &QTimer::timeout, monitorThread, &thread_monitor::getInfo);
    connect(monitorThread, &thread_monitor::signal_monitor, this, &QmlBridge::onMonitorUpdate);
    monitorThread->start();
    monitorTimer->start(2000);
}

void QmlBridge::onMonitorUpdate(float cpu, float mem)
{
    m_cpuUsage = cpu * 100.0;
    m_memUsage = mem * 100.0;
    emit monitorUpdated();
}

QVariantList QmlBridge::packageList() const { return m_packageList; }
bool QmlBridge::packageListLoading() const { return m_packageListLoading; }

void QmlBridge::refreshPackages(bool enabledOnly, bool disabledOnly, bool systemOnly, bool thirdPartyOnly)
{
    if (!deviceConnected())
        return;

    QString cmd = "adb shell pm list packages";
    if (enabledOnly) cmd += " -e";
    if (disabledOnly) cmd += " -d";
    if (systemOnly) cmd += " -s";
    if (thirdPartyOnly) cmd += " -3";

    m_packageListLoading = true;
    emit packageListLoadingChanged();

    // Same command/parsing as sp_packages: one line per package, "package:<name>".
    auto *packageThread = new adbThread(this);
    packageThread->initThread(cmd, devList[m_currentDeviceIndex], "#PERMISSIONGROUPS#");
    connect(packageThread, &adbThread::signal_output, this, [this](QString output) {
        QStringList names;
        for (const QString &line : explainer->explainPermissionGroups(output)) {
            QStringList parts = line.simplified().split(":");
            if (parts.count() >= 2)
                names.append(parts[1]);
        }
        names.sort(Qt::CaseInsensitive);

        m_packageList.clear();
        for (const QString &name : names)
            m_packageList.append(name);

        m_packageListLoading = false;
        emit packageListChanged();
        emit packageListLoadingChanged();
    });
    connect(packageThread, &QThread::finished, packageThread, &QObject::deleteLater);
    packageThread->start();
}

bool QmlBridge::installInProgress() const { return m_installInProgress; }
QString QmlBridge::installStatus() const { return m_installStatus; }

void QmlBridge::installApk(QString filePath)
{
    if (!deviceConnected())
        return;

    QString localPath = QUrl(filePath).isLocalFile() ? QUrl(filePath).toLocalFile() : filePath;

    m_installInProgress = true;
    m_installStatus = "Installing...";
    emit installStatusChanged();

    // Same command/threading as sp_installer.
    auto *installThread = new adbThread(this);
    installThread->initThread("adb install ~ " + localPath + " ~", devList[m_currentDeviceIndex], "#INSTALL#");
    connect(installThread, &adbThread::signal_output, this, [this](QString output) {
        m_installInProgress = false;
        m_installStatus = output.contains("Success") ? "Installation Successful" : "Error";
        emit installStatusChanged();
    });
    connect(installThread, &QThread::finished, installThread, &QObject::deleteLater);
    installThread->start();
}

QString QmlBridge::selectedPackageName() const { return m_selectedPackageName; }
QString QmlBridge::selectedPackagePath() const { return m_selectedPackagePath; }
QString QmlBridge::selectedPackageInstaller() const { return m_selectedPackageInstaller; }

void QmlBridge::selectPackage(QString packageName)
{
    if (!deviceConnected())
        return;

    m_selectedPackageName = packageName;
    m_selectedPackagePath = "Loading...";
    m_selectedPackageInstaller = "Loading...";
    emit selectedPackageChanged();

    device dev = devList[m_currentDeviceIndex];

    // Same commands as tp_packageProfile::setDevice().
    auto *fileThread = new adbThread(this);
    fileThread->initThread("adb shell pm list packages -f " + packageName, dev);
    connect(fileThread, &adbThread::signal_output, this, [this](QString output) {
        m_selectedPackagePath = explainer->get_words_after(output, "package:");
        emit selectedPackageChanged();
    });
    connect(fileThread, &QThread::finished, fileThread, &QObject::deleteLater);
    fileThread->start();

    auto *installerThread = new adbThread(this);
    installerThread->initThread("adb shell pm list packages -i " + packageName, dev);
    connect(installerThread, &adbThread::signal_output, this, [this](QString output) {
        m_selectedPackageInstaller = explainer->get_words_after(output, "installer=");
        emit selectedPackageChanged();
    });
    connect(installerThread, &QThread::finished, installerThread, &QObject::deleteLater);
    installerThread->start();
}

void QmlBridge::uninstallSelectedPackage()
{
    if (!deviceConnected() || m_selectedPackageName.isEmpty())
        return;
    process->run("adb shell pm uninstall " + m_selectedPackageName, devList[m_currentDeviceIndex]);
    m_selectedPackageName = "";
    emit selectedPackageChanged();
    refreshPackages(false, false, false, false);
}

void QmlBridge::clearSelectedPackageData()
{
    if (!deviceConnected() || m_selectedPackageName.isEmpty())
        return;
    process->run("adb shell pm clear " + m_selectedPackageName, devList[m_currentDeviceIndex]);
}

void QmlBridge::enableSelectedPackage()
{
    if (!deviceConnected() || m_selectedPackageName.isEmpty())
        return;
    process->run("adb shell pm enable " + m_selectedPackageName, devList[m_currentDeviceIndex]);
    refreshPackages(false, false, false, false);
}

void QmlBridge::disableSelectedPackage()
{
    if (!deviceConnected() || m_selectedPackageName.isEmpty())
        return;
    process->run("adb shell pm disable-user " + m_selectedPackageName, devList[m_currentDeviceIndex]);
    refreshPackages(false, false, false, false);
}
