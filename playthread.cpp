#include "playthread.h"

PlayThread::PlayThread(QObject *parent) : QThread(parent)
{
    stopPlayMark = false;
}

PlayThread::PlayThread()
{

}

void PlayThread::run()
{
    snd_pcm_t *pcm_handler;         // PCM设备句柄
    snd_pcm_hw_params_t *hw_params; // 硬件参数结构体
    int rc;                         // 返回值
    FILE *input;                    // 音频原文件指针
    int16_t *buffer;                // 音频缓冲区


    // 1. 打开音频文件
    input = fopen("record.pcm", "rb");
    if (input == NULL) {
        fprintf(stderr, "无法打开输出文件\n");
        return;
    }

    // 2. 打开PCM设备（播放模式）
    rc = snd_pcm_open(&pcm_handler, PCM_DEVICE, SND_PCM_STREAM_PLAYBACK, 0);
    if (rc < 0) {
        fprintf(stderr, "无法打开PCM设备: %s\n", snd_strerror(rc));
        fclose(input);
    }

    // 3. 申请配置结构体
    snd_pcm_hw_params_malloc(&hw_params);

    // 4. 设置配置结构体
    snd_pcm_hw_params_any(pcm_handler, hw_params);

    // 5. 设置访问模式（左右声道交替存储）
    rc = snd_pcm_hw_params_set_access(pcm_handler, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED);
    if (rc < 0) {
        fprintf(stderr, "设置访问模式失败: %s\n", snd_strerror(rc));
        return;
    }

    // 6. 设置采样格式（16位有符号整数）
    rc = snd_pcm_hw_params_set_format(pcm_handler, hw_params, SAMPLE_FORMAT);
    if (rc < 0) {
        fprintf(stderr, "设置采样格式失败: %s\n", snd_strerror(rc));
        return;
    }

    // 7. 设置采样率
    rc = snd_pcm_hw_params_set_rate(pcm_handler, hw_params, SAMPLE_RATE, 0);
    if (rc < 0) {
        fprintf(stderr, "设置采样率失败: %s\n", snd_strerror(rc));
        return;
    }

    // 8. 设置通道数（单声道）
    rc = snd_pcm_hw_params_set_channels(pcm_handler, hw_params, CHANNELS);
    if (rc < 0) {
        fprintf(stderr, "设置声道数失败: %s\n", snd_strerror(rc));
        return;
    }

    // 9. 应用硬件参数
    rc = snd_pcm_hw_params(pcm_handler, hw_params);
    if (rc < 0) {
        fprintf(stderr, "应用硬件参数失败: %s\n", snd_strerror(rc));
        return;
    }

    // 10. 读取文件并播放音频数据

    // 10.1 定义一个缓冲区（采样数 * 通道 * 位深度） -- 相当于水桶
    buffer = (int16_t *)malloc(BUFFER_SIZE * CHANNELS * sizeof(uint16_t));
    if (!buffer) {
        fprintf(stderr, "内存分配失败\n");
        return;
    }
    // 10.2 循环读取音频文件中的音频数据
    int n_read = 0;
    while(!stopPlayMark){
        // (1) 把音频文件中的数据读出来到缓冲区
        n_read = fread(buffer, sizeof(uint16_t) * CHANNELS, BUFFER_SIZE, input);
        if(n_read > 0 ){
            // (2) 把读到的数据buffer写入声卡，完成播放
            rc = snd_pcm_writei(pcm_handler, buffer, n_read);
            if (rc == -EPIPE) {
                // 缓冲区溢出，重新准备设备
                fprintf(stderr, "缓冲区溢出，重新准备设备...\n");
                snd_pcm_prepare(pcm_handler); // 准备设备以继续录音
                continue;
            } else if (rc < 0) {
                fprintf(stderr, "写入数据失败: %s\n", snd_strerror(rc));
                break;
            } else if (rc != BUFFER_SIZE) {
                fprintf(stderr, "短写：预期%d帧，实际写入%d帧\n", BUFFER_SIZE, n_read);
            }
        } else {
            break;
        }
    }

    if(stopPlayMark){
        qDebug() << "播放被你终止了";
        snd_pcm_drop(pcm_handler);
    }else{
        qDebug() << "播放中...";
        snd_pcm_drain(pcm_handler);
    }
    qDebug() << "播放完毕！";
    // 释放资源
    free(buffer);
    fclose(input);
    snd_pcm_close(pcm_handler);
}

void PlayThread::stopPlaying()
{
    stopPlayMark = true;
}

void PlayThread::startPlaying()
{
    stopPlayMark = false;
}
