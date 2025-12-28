#include "textexplainer.h"

textExplainer::textExplainer()
{

}

QList<device> textExplainer::getDevList(QString tmpStr)
{

    QStringList tmpList;
    QList<device> devList;
    qDebug() << "getdevlist";
    tmpList = tmpStr.split("\n");

    //qDebug() << "tmplist:  " <<  tmpList << "\n";
    //qDebug() << tmpList.size() << "\n";

    for(int i = 1; i < tmpList.size() ; i++)
    {

        //qDebug() << "tmplist[" <<  i << "]\n";
        tmpList[i] = tmpList[i].simplified();

        if (tmpList[i] == "")
        {
            continue;
        }

        QStringList tmp = tmpList[i].split("device product:");
        QString tmpInfo = tmp[1];
        QStringList finalInfo = tmpInfo.split(" ");

        for (int i = 1; i <= 3; i++ )
        {
            QStringList infoSimplier = finalInfo[i].split(":");
            finalInfo[i] = infoSimplier[1];
        }
        finalInfo.prepend(tmp[0]);
        //qDebug() << "finalDevInfo NO." << i << ":" << finalInfo;
        device dev;
        //qDebug() << i;
        dev.addr = finalInfo[0].simplified();
        //qDebug() << "dev.addr:" << dev.addr;
        dev.device_product = finalInfo[1];
        //qDebug() << "device_product:" << dev.device_product;
        dev.model = finalInfo[2];
        //qDebug() << "model:" << dev.model;
        dev.device_debug = finalInfo[3];
        //qDebug() << "device_debug:" << dev.device_debug;
        dev.transport_id = finalInfo[4];
        //qDebug() << "transport_id:" << dev.transport_id;
        devList.append(dev);
        //qDebug() << dev.addr;
    }

    return devList;
}

QList<device> textExplainer::getDevList_windows(QString tmpStr)
{
    QStringList tmpList;
    QList<device> devList;

    tmpList = tmpStr.split("\n");

    qDebug() << "tmplist:  " <<  tmpList << "\n";
    qDebug() << tmpList.size() << "\n";

    for(int i = 1; i < tmpList.size() ; i++)
    {
        tmpList[i] = tmpList[i].simplified();

        //qDebug() << "tmplist[" << i << "] =" <<  tmpList[i];
        if (tmpList[i] == "" || tmpList[i] == "\r")
        {
            continue;
        }

        QStringList tmp = tmpList[i].split(" ");

        device dev;

        dev.addr = tmp[0];
        dev.state = setState(tmp[1]);
        qDebug() << "dev.state=" <<  dev.state;
        //qDebug() << "*tmplist[" << i << "] =" <<  tmpList[i];
        qDebug() << "Bug#01 is not here!3";
        if(dev.state == "[Offline]")
        {
            dev.transport_id = tmp[2];

            dev.device_product = "unknown";
            dev.model = "unknown";
            dev.device_debug = "unknown";

            devList.append(dev);
            continue;
        }
        if(dev.state == "[Unauthorized]")
        {
            dev.transport_id = tmp[2];

            dev.device_product = "unknown";
            dev.model = "unknown";
            dev.device_debug = "unknown";

            devList.append(dev);
            continue;
        }
        else
        {
            dev.device_product = tmp[2];
            dev.model = tmp[3];
            dev.device_debug = tmp[4];
            dev.transport_id = tmp[5];

            devList.append(dev);
        }
        //qDebug() << "**tmplist[" << i << "] =" <<  tmpList[i];
    }
    return devList;
    //qDebug() << "get dev list success!";
}

QString textExplainer::get_words_after(QString str , QString key)
{
    QString text = str;
    //qDebug() << "text is:" << text << "\n";
    int index = str.lastIndexOf(key);
    //qDebug() << "index =" << index << "\n";
    text = text.right(text.size()-index-key.size());
    //qDebug() << "key.size =" << key.size() << "\n";
    text = text.simplified();
    return text;
}

QString textExplainer::get_words_before(QString str , QString key)
{
    QString text = str;
    //qDebug() << "text is:" << text << "\n";
    int index = str.indexOf(key);
    //qDebug() << "index =" << index << "\n";
    text = text.left(index);
    //qDebug() << "key.size =" << key.size() << "\n";
    text = text.simplified();
    return text;
}

QString textExplainer::explain_cpu_output(QString str)
{
    QString text = str;
    QStringList tmpList = text.split("\n");
    QString tmpInfo = tmpList[tmpList.count()-2];
    //qDebug() << tmpList;
    tmpInfo = tmpInfo.simplified();
    //qDebug() << "tmpInfo =" << tmpInfo << "\n";

    return get_words_after(tmpInfo, ":");
}

bool textExplainer::explainError(QString err)
{
    qDebug() << "err = " << err;
    err = err.simplified();

    /* Normal */
    if(err.contains("No such file or directory"))
    {
        qDebug() << "into if";
        showMsgBox("Failed", " · App not installed \n · App not run after installation");
    }
    else if(err.contains("Permission denied"))
    {
        showMsgBox("Failed", " · Please run the app first");
    }
    /* Start */
    else if(err.contains("daemon not running")){}
    else if(err.contains("daemon started successfully")){}
    else if(err.contains("doesn't match this client")){}
    /* Package */
    else if(err.contains("install requires an argument"))
    {
        showMsgBox("Tip", " · Please select an installation package first");
    }
    else if(err.contains("failed to install") && err.contains("cmd: not found"))
    {
        showMsgBox("Error", " · Cannot install app in current device state");
    }
    else if(err.contains("Shell cannot change component state for") && err.contains("cmd: not found"))
    {
        showMsgBox("Error", " · Cannot execute this command");
    }
    /* User */
    else if(err.contains("couldn't remove user id 0"))
    {
        showMsgBox("Operation Failed", " · Cannot remove default user");
    }
    else if(err.contains("no user id specified"))
    {
        showMsgBox("Not Selected", " · Please select a user first");
    }
    /* Device Admin */
    else if(err.contains("Not allowed to set the device owner because there are already several users on the device"))
    {
        showMsgBox("Failed", " · Please remove all users and disable multi-user mode \n · You can view and delete users in 'Package Manager' - 'Users' \n");
    }
    else if(err.contains("Unknown admin"))
    {
        showMsgBox("Failed", " · Device administrator app not installed");
    }
    else if(err.contains("Not allowed to set the device owner because there are already some accounts on the device"))
    {
        showMsgBox("Failed", " · Please log out of all accounts \n · You can view accounts in 'Others' - 'Accounts' \n · Or view and log out in device settings \n");
    }
    else if(err.contains("Trying to set the device owner, but device owner is already set."))
    {
        showMsgBox("Failed", " · Conflicting device administrator app exists");
    }
    /* Wireless Debugging */
    //No pairing code provided
    else if(err.contains("No pairing code provided"))
    {
        showMsgBox("Failed", " · Please enter pairing code");
    }
    /*recovery*/
    else if(err.contains("cmd: not found"))
    {
        showMsgBox("Error", " · Cannot execute this command in current device state\n · Please check if current device state (Boot, REC, etc.) supports this operation");
    }
    else if(err.contains("dpm: not found"))
    {
        showMsgBox("Error", " · Cannot execute this command in current device state\n · Please check if current device state (Boot, REC, etc.) supports this operation");
    }
    else if(err.contains("am: not found"))
    {
        showMsgBox("Error", " · Cannot execute this command in current device state\n · Please check if current device state (Boot, REC, etc.) supports this operation");
    }
    else if(err.contains("input: not found"))
    {
        showMsgBox("Error", " · Cannot execute this command in current device state\n · Please check if current device state (Boot, REC, etc.) supports this operation");
    }
    /* Other cases */
    else if(err.contains("could not start server"))
    {
        //showMsgBox("Tip", " · The program exited abnormally last time, you can report this issue");
        //noticeWidget *notWgt = new noticeWidget(nullptr);
        //notWgt->popUp("The program exited abnormally last time? You can report this issue!");
    }
    else if(err.contains("Done"))
    {
        showMsgBox("Done", " · Success\n · You see this message because ADB output success message as error output\n · You can ignore this error");
    }
    else if(err.contains("Bad arguments"))
    {
        showMsgBox("Error", " · Invalid arguments");
    }
    else
    {
        showMsgBox("Error", " · Unknown error!\n" + err +"\n · If you see incomplete error or a large chunk of error containing '.android.os', 'java', etc., you can ignore it and check another error message\n");
    }

    qDebug() << "<<<<<<<<<<<<<<<<ERROR>>>>>>>>>>>>>>>>" << "\n" << err;
    return true;
}

bool textExplainer::explainOutput(QString op, bool thread)
{
    //qDebug() << "output = " << op;
    op = op.simplified();

    /* Normal */
    if(op.contains("No such file or directory") && thread == false)
    {
        showMsgBox("Failed", " · App not installed \n · App not run after installation");
    }
    //qDebug() << "+++++++++++++++++Output+++++++++++++++++" << "\n" << op;
    return true;
}

void textExplainer::showMsgBox(QString title, QString msg)
{
    if(!thread)
    {
        msgBox = new QMessageBox;
        msgBox->setWindowIcon(QIcon(":/ico/image/ico/link.svg"));
        msgBox->setStyleSheet("background-color:rgba(255,255,255,1);border:0px; border-radius:0px;");
        msgBox->setWindowTitle(title);
        msgBox->setText(msg);
        msgBox->addButton(" ✓ ", QMessageBox::AcceptRole);
        msgBox->show();
    }
}

QString textExplainer::setState(QString state)
{
    if(state == "offline")
    {
        return "[Offline]";
    }
    else if(state == "device")
    {
        return "[Device]";
    }
    else if(state == "recovery")
    {
        return "[Recovery]";
    }
    else if(state == "sideload")
    {
        return "[Sideload]";
    }
    else if(state == "unauthorized")
    {
        return "[Unauthorized]";
    }
    return "[Unknown]";
}
/*
void textExplainer::slot_get_words_after(QString s, QString k)
{
    QString str = get_words_after(s, k);
    emit textExplained(str);
}

void textExplainer::slot_explain_cpu_output(QString s)
{
    QString str = explain_cpu_output(s);
    emit textExplained(str);
}
*/

QStringList textExplainer::explainPermissionGroups(QString s)
{
    QStringList list;
    list = s.split("\n");

    return list;
}

QStringList textExplainer::explainAccounts(QString s)
{
    QStringList final;
    QStringList classific_as_users;
    classific_as_users = s.split("}:");

    for(int i = 1; i<classific_as_users.count(); i++)
    {
        qDebug() << "/+*********\n classific_as_users.count() = " << classific_as_users.count() <<"\n before index out of range: \n i = " << i << "\n list[i] = "<< classific_as_users[i] << "\n ***************+/";
        QStringList tmpList;
        tmpList = get_words_before(classific_as_users[i],"AccountId,").split("Account ");
        if(!tmpList.isEmpty())
        {
            QString num = QString::number(i-1);
            tmpList[0] = tmpList[0].replace("Accounts:", "Account count for user " + num + ": ");
        }

        qDebug() << "tmpList =" << tmpList;
        final.append(tmpList);
        //classific_as_users[i] = tmpStr;
    }
    return final;
}
