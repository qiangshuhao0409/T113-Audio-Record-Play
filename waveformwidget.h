#ifndef WAVEFORMWIDGET_H
#define WAVEFORMWIDGET_H

#include <QPaintEvent>
#include <QPainter>
#include <QWidget>
#include <QtMath>
#include <QTimer>

class WaveformWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WaveformWidget(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    void startAnimation();
    void stopAnimation();

private slots:
    void updateUI();

private:
    int m_animationData;
    QTimer *m_timer;
    bool m_active;

};

#endif // WAVEFORMWIDGET_H
