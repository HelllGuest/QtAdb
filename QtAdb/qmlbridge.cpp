#include "qmlbridge.h"

#include <QCoreApplication>
#include <QVariantMap>

QmlBridge::QmlBridge(QObject *parent)
    : QObject(parent)
{
    process = new adbProcess();
    explainer = new textExplainer();
    listener = new usb_listener();

    connect(listener, &usb_listener::DeviceChanged, this, &QmlBridge::refreshDevices);
    qApp->installNativeEventFilter(listener);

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
