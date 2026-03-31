#include "recordthread.h"

QMutex *RecordThread::s_recordMutex = nullptr;  // shengming

RecordThread::RecordThread(QObject *parent) : QThread(parent)
{
    m_stopRecordMark = false;
}

RecordThread::RecordThread()
{

}

void RecordThread::run()
{
    if(s_recordMutex){
        if(s_recordMutex->tryLock()){
            qDebug() << "获取到锁，正常进入录制流程";
            m_recordTime = new QElapsedTimer();
            emit recordStarted(this);
        }else{
            qDebug() << "无法获取到锁，退出线程";
            return;
        }
    }
    snd_pcm_t *pcm_handler;         // PCM设备句柄
    snd_pcm_hw_params_t *hw_params; // 硬件参数结构体
    int rc;                         // 返回值
    FILE *output;                   // 输出文件指针
    int16_t *buffer;                // 音频缓冲区

    // 1. 打开目标音频文件
    output = fopen("record.pcm", "wb");
    if (output == NULL) {
        fprintf(stderr, "无法打开输出文件\n");
    }

    // 2. 打开PCM设备（录音模式）
    rc = snd_pcm_open(&pcm_handler, PCM_DEVICE, SND_PCM_STREAM_CAPTURE, 0);
    if (rc < 0) {
        fprintf(stderr, "无法打开PCM设备: %s\n", snd_strerror(rc));
        fclose(output);
    }

    // 3. 申请配置结构体
    snd_pcm_hw_params_malloc(&hw_params);

    // 4. 设置配置结构体
    snd_pcm_hw_params_any(pcm_handler, hw_params);

    // 5. 设置访问模式（左右声道交替存储）
    rc = snd_pcm_hw_params_set_access(pcm_handler, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED);
    if (rc < 0) {
        fprintf(stderr, "设置访问模式失败: %s\n", snd_strerror(rc));
    }

    // 6. 设置采样格式（16位有符号整数）
    rc = snd_pcm_hw_params_set_format(pcm_handler, hw_params, SAMPLE_FORMAT);
    if (rc < 0) {
        fprintf(stderr, "设置采样格式失败: %s\n", snd_strerror(rc));
    }

    // 7. 设置采样率
    rc = snd_pcm_hw_params_set_rate(pcm_handler, hw_params, SAMPLE_RATE, 0);
    if (rc < 0) {
        fprintf(stderr, "设置采样率失败: %s\n", snd_strerror(rc));
    }

    // 8. 设置通道数（单声道）
    rc = snd_pcm_hw_params_set_channels(pcm_handler, hw_params, CHANNELS);
    if (rc < 0) {
        fprintf(stderr, "设置声道数失败: %s\n", snd_strerror(rc));
    }

    // 9. 应用硬件参数
    rc = snd_pcm_hw_params(pcm_handler, hw_params);
    if (rc < 0) {
        fprintf(stderr, "应用硬件参数失败: %s\n", snd_strerror(rc));
    }
    // 10. 读取音频数据并写入文件
    // 10.1 定义一个缓冲区（采样数 * 通道 * 位深度） -- 相当于水桶
    buffer = (int16_t *)malloc(BUFFER_SIZE * CHANNELS * sizeof(uint16_t));
    if (!buffer) {
        fprintf(stderr, "内存分配失败\n");
    }

    // 10.2 把声卡数据的数据读取到内存缓冲区
    /* 次数 = 数据大小 / 帧大小 =  采样率 × 位深度/8 × 声道数 × 时长(秒) / 采样数 × 位深度/8 × 声道数
           = （采样率 * 时长(秒)） /  采样数       */
    qDebug() << "开始录音!";
    m_recordTime->start();
    int currentTime = 0;
    int lastTime = 0;
    while(!m_stopRecordMark){
        rc = snd_pcm_readi(pcm_handler, (void *)buffer, BUFFER_SIZE);
        if (rc == -EPIPE) {
            // 缓冲区溢出，重新准备设备
            fprintf(stderr, "缓冲区溢出，重新准备设备...\n");
            snd_pcm_prepare(pcm_handler);
            continue;
        } else if (rc < 0){
            fprintf(stderr, "读取数据失败: %s\n", snd_strerror(rc));
            break;
        } else if (rc != BUFFER_SIZE){
            fprintf(stderr, "短读：预期%d帧，实际读取%d帧\n", BUFFER_SIZE, rc);
        }
        // 10.3 把缓冲区的数据写入文件
        fwrite(buffer, sizeof(uint16_t) * CHANNELS, rc, output);

        // gaozhi ui xiancheng shijian, tong guo xinhao yu cao
        currentTime = m_recordTime->elapsed() / 1000;
        if(currentTime != lastTime){
            emit updateTime(currentTime);
            lastTime = currentTime;
        }
    }
    qDebug() << "录音完成!";
    // 释放资源
    free(buffer);
    fclose(output);
    snd_pcm_drop(pcm_handler);
    snd_pcm_close(pcm_handler);

    // shifang suo
    if(s_recordMutex){
        s_recordMutex->unlock();
        qDebug() << "线程结束，释放了锁";
    }
}

void RecordThread::startRecording()
{
    m_stopRecordMark = false;
}

void RecordThread::stopRecording()
{
    m_stopRecordMark = true;
}

void RecordThread::setRecordMutex(QMutex *mutex)
{
    s_recordMutex = mutex;
}
