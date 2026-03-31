#ifndef RECORDTHREAD_H
#define RECORDTHREAD_H

#include <QThread>
#include <alsa/asoundlib.h>
#include <QDebug>
#include <QMutex>
#include <QElapsedTimer>

#define PCM_DEVICE "hw:0,0"                     // PCM设备名称
#define SAMPLE_RATE 16000                       // 采样率
#define CHANNELS 1                              // 通道数（单声道）
#define SAMPLE_FORMAT SND_PCM_FORMAT_S16_LE     // 采样格式（16位小端有符号整数）
#define BUFFER_SIZE 1024                        // 缓冲区大小（每次读取的帧数）
#define RECORD_SECONDS 5                        // 录音时长（秒）

class RecordThread : public QThread
{
    Q_OBJECT

public:
    explicit RecordThread(QObject *parent = nullptr);
    RecordThread();
    void run() override;
    void startRecording();
    void stopRecording();

    static void setRecordMutex(QMutex *mutex);

signals:
    void recordStarted(RecordThread *thread);
    void updateTime(int time);

private:
    bool m_stopRecordMark;
    static QMutex *s_recordMutex;
    QElapsedTimer *m_recordTime;
};

#endif // RECORDTHREAD_H
