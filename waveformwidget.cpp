#include "waveformwidget.h"



WaveformWidget::WaveformWidget(QWidget *parent) : QWidget(parent)
{
    m_animationData = 0;
    m_timer = new QTimer();
    connect(m_timer, &QTimer::timeout, this, &WaveformWidget::updateUI);
    m_active = false;
}

void WaveformWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QColor color(200,200,200);
    QPen pen = QPen(color, 3); // 颜色 画笔粗细
    painter.setPen(pen);
    /* 将当前控件的大小调整为父控件的尺寸 */
    this->resize(parentWidget()->width(),parentWidget()->height()); // fukongjian
    int barCount = 50; // 50 tiao xian
    int barWidth = width() / 50;
    int centerY = height() / 2;
    int barHight = 10;
    if(!m_active){ // 初始状态/停止状态
        QColor color{200,200,200};
        QPen pen = QPen(color, 3);
        painter.setPen(pen);
        for (int i = 0; i < barCount ; i ++ ) {
            int x = i * barWidth + barWidth/2;
            painter.drawLine(x, centerY - barHight/2, x , centerY + barHight/2);
        }
    }else{
        painter.setPen(QPen(QColor(255,107,107,200),2));
        for (int i = 0; i < barCount ; i ++ ) {
            int x = i * barWidth + barWidth/2;
            // sin(x+y) x是时间因子，决定波在时间上的位置   y是空间因子，决定每个点的位置
            double sinValue = qSin(m_animationData*0.1+i*0.2) * 0.5 + 0.5; // [0,1]
            int tmpBarHight = 80 * sinValue;
            painter.drawLine(x, centerY - tmpBarHight/2, x , centerY + tmpBarHight/2);
        }
    }
}

void WaveformWidget::startAnimation()
{
    m_active = true;
    m_timer->start(50);
}

void WaveformWidget::stopAnimation()
{
    m_active = false;
    m_timer->stop(); // 停止定时器
    update();
    m_animationData = 0;
}

void WaveformWidget::updateUI()
{
    m_animationData++;
    update();
}
