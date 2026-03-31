#include "widget.h"
#include "ui_widget.h"


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    m_recordMutex = new QMutex();
    RecordThread::setRecordMutex(m_recordMutex);
    m_waveformWidget = new WaveformWidget(ui->waveformWidget);
}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_btnRecord_clicked()
{
    RecordThread *tmpRecordThread = new RecordThread(this);
    m_waveformWidget->startAnimation();
    connect(tmpRecordThread, &RecordThread::recordStarted, this, [this](RecordThread *thread){
        m_recordThread = thread;
        ui->progressBar->setMaximum(0); // qidong jindu tiao
        ui->labelTime->setText("00:00");
        ui->labelStatus->setText("正在录制...");
        connect(m_recordThread, &RecordThread::updateTime, this, [this](int time){
            int min = time / 60;
            int sec = time % 60;
            sprintf(updateTime,"%02d:%02d",min,sec);
            ui->labelTime->setText(QString(updateTime));
        });
    });
    tmpRecordThread->start();
}

void Widget::on_btnPlay_clicked()
{
    m_playThread = new PlayThread(this);
    m_playThread->startPlaying();
    m_playThread->start();
}

void Widget::on_btnStopRecord_clicked()
{
    qDebug() << "停止录制按键被按下";
    m_recordThread->stopRecording();
    ui->progressBar->setMinimum(100);
    ui->labelStatus->setText("停止录制");

    disconnect(m_recordThread, &RecordThread::updateTime, this, nullptr);
    ui->labelTime->setText("00:00");
    m_waveformWidget->stopAnimation();
}

void Widget::on_btnStopPlay_clicked()
{
    qDebug() << "停止播放按键被按下";
    m_playThread->stopPlaying();
}
