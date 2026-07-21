#include "usb_listener.h"
#include <QApplication>
#include <QDebug>

#ifndef Q_OS_WIN
#include <QProcess>
#include <QTimer>
#endif

usb_listener::usb_listener()
{
#ifndef Q_OS_WIN
    // No native USB hotplug hook outside Windows yet - poll `adb devices`
    // and diff against the previous snapshot instead. See
    // MIGRATION_ROADMAP.md Phase 1 for a native udev/IOKit follow-up.
    pollTimer = new QTimer(this);
    connect(pollTimer, &QTimer::timeout, this, &usb_listener::pollDevices);
    pollTimer->start(2000);
#endif
}

bool usb_listener::nativeEventFilter(const QByteArray &eventType, void *message, long long *result)
{
#ifdef Q_OS_WIN
    MSG* msg = reinterpret_cast<MSG*>(message);
    unsigned int msgType = msg->message;
    if(msgType == WM_DEVICECHANGE) {
        emit DeviceChangeCbk();
        emit DeviceChanged();
        if(msg->wParam == DBT_DEVICEARRIVAL)
        {
            qDebug("usb in");
            emit DevicePlugIn();
        }
        if(msg->wParam == DBT_DEVICEREMOVECOMPLETE)
        {
            qDebug("usb out");
            emit DevicePlugOut();
        }
    }
#else
    Q_UNUSED(eventType);
    Q_UNUSED(message);
#endif

    return QWidget::nativeEvent(eventType, message, result);
}

void usb_listener::EmitMySignal()
{
    emit DevicePlugIn();
}

#ifndef Q_OS_WIN
void usb_listener::pollDevices()
{
    QProcess proc;
    proc.start("adb", {"devices"});
    proc.waitForFinished(1000);
    QString output = QString::fromUtf8(proc.readAllStandardOutput());

    // Skip the very first poll: there's no prior snapshot to diff against,
    // and the initial device list is already loaded by refreshDevList() at startup.
    bool firstRun = lastDevicesOutput.isNull();
    if(output != lastDevicesOutput) {
        lastDevicesOutput = output;
        if(!firstRun) {
            emit DeviceChanged();
        }
    }
}
#endif
