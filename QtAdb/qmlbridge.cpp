#include "qmlbridge.h"

#include <QCoreApplication>

QmlBridge::QmlBridge(QObject *parent)
    : QObject(parent)
{
}

QString QmlBridge::appVersion() const
{
    return QCoreApplication::applicationVersion();
}
