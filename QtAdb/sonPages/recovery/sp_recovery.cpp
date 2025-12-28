#include "sp_recovery.h"
#include "ui_sp_recovery.h"

sp_recovery::sp_recovery(QWidget *parent) :
    animationWidget(parent),
    ui(new Ui::sp_recovery)
{
    ui->setupUi(this);

    process = new adbProcess();
    thread = new adbThread();
    connect(this->ui->back_to_basePage,SIGNAL(clicked()),parent,SLOT(slot_destroySonPage()));

    shadowEffect_runBtn = new QGraphicsDropShadowEffect(this);
    shadowEffect_showOutputBtn = new QGraphicsDropShadowEffect(this);
    shadowEffect_back_to_basePage = new QGraphicsDropShadowEffect(this);
    //shadowEffect_refreshBtn = new QGraphicsDropShadowEffect(this);
    shadowEffect_selectBtn = new QGraphicsDropShadowEffect(this);
    shadowEffect_output = new QGraphicsDropShadowEffect(this);
    shadowEffect_tips = new QGraphicsDropShadowEffect(this);

    shadowEffect_runBtn->setOffset(0,0);
    shadowEffect_runBtn->setColor(Qt::gray);
    shadowEffect_runBtn->setBlurRadius(5);

    shadowEffect_showOutputBtn->setOffset(0,0);
    shadowEffect_showOutputBtn->setColor(Qt::gray);
    shadowEffect_showOutputBtn->setBlurRadius(5);

    shadowEffect_back_to_basePage->setOffset(0,0);
    shadowEffect_back_to_basePage->setColor(Qt::gray);
    shadowEffect_back_to_basePage->setBlurRadius(5);

    /*
    shadowEffect_refreshBtn->setOffset(0,0);
    shadowEffect_refreshBtn->setColor(Qt::gray);
    shadowEffect_refreshBtn->setBlurRadius(5);*/

    shadowEffect_selectBtn->setOffset(0,0);
    shadowEffect_selectBtn->setColor(Qt::gray);
    shadowEffect_selectBtn->setBlurRadius(5);

    shadowEffect_output->setOffset(0,0);
    shadowEffect_output->setColor(Qt::gray);
    shadowEffect_output->setBlurRadius(5);

    shadowEffect_tips->setOffset(0,0);
    shadowEffect_tips->setColor(Qt::red);
    shadowEffect_tips->setBlurRadius(5);

    ui->back_to_basePage->setGraphicsEffect(shadowEffect_back_to_basePage);
    ui->runBtn->setGraphicsEffect(shadowEffect_runBtn);
    ui->showOutputBtn->setGraphicsEffect(shadowEffect_showOutputBtn);
    //ui->refreshBtn->setGraphicsEffect(shadowEffect_refreshBtn);
    ui->selectBtn->setGraphicsEffect(shadowEffect_selectBtn);
    ui->output->setGraphicsEffect(shadowEffect_output);
    ui->tips->setGraphicsEffect(shadowEffect_tips);

    ui->progressBar->setVisible(false);
    ui->output->setText("Currently only supports .zip format\nProgress will be shown on the device");
}

sp_recovery::~sp_recovery()
{
    if(page != NULL)
    {
        delete page;
    }

    delete ui;
}

void sp_recovery::setDev(device device)
{
    dev = device;

    if(dev.state != "[Sideload]")
    {
        ui->runBtn->setDisabled(true);
        shadowEffect_tips->setColor(Qt::green);
        ui->tips->setText("Please enable 'Sideload' mode on device first");
    }
    else
    {
        ui->tips->setText("'Sideload' is an experimental feature, please use with caution");
    }
}

void sp_recovery::on_runBtn_clicked()
{
    //qDebug() << "enter runBtn slot";
    ui->progressBar->setVisible(true);
    ui->output->setText("Flashing, please check progress on device, DO NOT unplug device");

    QString command;

    if(zipPath != "")
    {
        command = "adb sideload ~ " + zipPath + " ~";
    }
    else
    {
        command = "adb sideload";
    }

    thread->initThread(command, dev, "#SIDELOAD#");
    qDebug() << "command =" << command;
    connect(thread,SIGNAL(signal_output(QString)),this,SLOT(updateProgress(QString)));
    thread->start();

    this->setDisabled(true);

    zipPath.clear();
    labelDisplay.clear();

}

void sp_recovery::on_selectBtn_clicked()
{
    //qDebug() << "enter pushbutton slot";
    zipPath.clear();
    zipPath = QFileDialog::getOpenFileName(this, QStringLiteral("Select Zip File"), "F:",QStringLiteral("Zip File(*.zip)"));

    ui->filePaths->setText(zipPath);

    //qDebug() << "zipPathis:" << zipPath;
}

void sp_recovery::on_showOutputBtn_clicked(bool checked)
{
    qDebug() << "2";
    if(checked)
    {
        page = new standardOutputPage(NULL,process);
        page->setWindowTitle("Command Line Output");
        qDebug() << "1";
        connect(process,SIGNAL(outputGet(QString)),page,SLOT(update(QString)));
        /*
        parents->mapToGlobal(parents->pos());
        page->move(parents->pos().x() + parents->width() + this->width()/2 + 22,0);*/
        //page->setWindowFlags(Qt::FramelessWindowHint);parents->pos().x() + parents->width() +this->width() + 22
        page->show();
    }
    else
    {
        qDebug() << "1?";
        page->~standardOutputPage();
    }
}

void sp_recovery::updateProgress(QString s)
{
    ui->progressBar->hide();
    ui->filePaths->clear();

    qDebug() << "Sideload finished, please check result on device" << s;
    ui->output->setText("Sideload finished, please check result on device");
    ui->tips->setText("Device will exit sideload mode, please refresh device list to return");
    ui->back_to_basePage->hide();
    this->setEnabled(true);
}
