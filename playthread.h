#ifndef PLAYTHREAD_H
#define PLAYTHREAD_H

#include <QThread>
#include <alsa/asoundlib.h>
#include <QDebug>

#define PCM_DEVICE "hw:0,0"                     // PCM设备名称
#define SAMPLE_RATE 16000                       // 采样率
#define CHANNELS 1                              // 通道数（单声道）
#define SAMPLE_FORMAT SND_PCM_FORMAT_S16_LE     // 采样格式（16位小端有符号整数）
#define BUFFER_SIZE 1024                        // 缓冲区大小（每次读取的帧数）

class PlayThread : public QThread
{
    Q_OBJECT

public:
    explicit PlayThread(QObject *parent = nullptr);
    PlayThread();
    void run() override;
    void stopPlaying();
    void startPlaying();

private:
    bool stopPlayMark;
};

#endif // PLAYTHREAD_H
