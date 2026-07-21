#ifndef QMLBRIDGE_H
#define QMLBRIDGE_H

#include <QObject>

// Exposes C++ backend state/actions to QML during the Qt Quick migration.
// Grows incrementally as pages get ported (see MIGRATION_ROADMAP.md Phase 2+).
class QmlBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString appVersion READ appVersion CONSTANT)

public:
    explicit QmlBridge(QObject *parent = nullptr);

    QString appVersion() const;

signals:
    void deviceStateChanged();
};

#endif // QMLBRIDGE_H
