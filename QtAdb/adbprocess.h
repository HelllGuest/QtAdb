#ifndef ADBPROCESS_H
#define ADBPROCESS_H
#include <QString>
#include <QStringList>
#include <QDebug>
#include <QProcess>
#include "textexplainer.h"
#include <QHBoxLayout>
#include <QMessageBox>
#include <QThread>
#include <QRegularExpression>

#include <QTextEdit>

//#include <windows.h>

class adbProcess : public QProcess
{
    Q_OBJECT
public:
    adbProcess();
    ~adbProcess();

    QString run(QString command);
    QString run(QString command, device dev);
    QString run(QString command, device dev, QString write_command);
    QString run(QString command, QString write_command);
    QString run_contains_empty(QString command, device dev);

    QString standardOutput;
    bool thread = false;

    textExplainer *explainer;
    /*test*/
    QWidget *test;

private slots:
    void on_readerror();
    void on_finished(int exitCode, QProcess::ExitStatus exitStatus);

signals:
    void outputGet(QString);

private:
    // adb sometimes flushes one logical error across multiple stderr
    // chunks; buffer them and classify only once the process finishes
    // instead of per-chunk, or the classifier only ever sees fragments.
    QString pendingErrorBuffer;
};

#endif // ADBPROCESS_H
