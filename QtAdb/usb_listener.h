#ifndef USB_LISTENER_H
#define USB_LISTENER_H

#include <QWidget>
#include <QAbstractNativeEventFilter>

#ifdef Q_OS_WIN
#include <dbt.h>
#else
#include <QString>

class QTimer;
#endif

class usb_listener:public QWidget, public QAbstractNativeEventFilter
{
    Q_OBJECT
public:
    usb_listener();

    void EmitMySignal();

protected:
    bool nativeEventFilter(const QByteArray &eventType, void *message, long long *result) override;

signals:
    void DeviceChangeCbk();
    void DeviceChanged();
    void DevicePlugIn();
    void DevicePlugOut();

#ifndef Q_OS_WIN
private slots:
    void pollDevices();

private:
    QTimer *pollTimer;
    QString lastDevicesOutput;
#endif
};

#endif // USB_LISTENER_H
