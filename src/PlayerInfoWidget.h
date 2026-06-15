/**
 * @file        PlayerInfoWidget.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       玩家账户信息面板：总资金/持仓市值/当日收益/总收益
 */

#ifndef PLAYERINFOWIDGET_H
#define PLAYERINFOWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>

class PlayerInfoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlayerInfoWidget(QWidget *parent = nullptr);

    void setTotalFunds(double funds);
    void setStockValue(double value);
    void setDailyProfit(double profit, double profitPercent);
    void setTotalProfit(double profit, double profitPercent);

public slots:
    void setPaused(bool paused);
    void setDayEnded(bool ended);

signals:
    void pauseToggled();

private:
    void setupUI();

    QLabel *m_totalFundsValue;
    QLabel *m_stockValueValue;
    QLabel *m_dailyProfitValue;
    QLabel *m_dailyProfitPctValue;
    QLabel *m_totalProfitValue;
    QLabel *m_totalProfitPctValue;
    QPushButton *m_pauseBtn;
};

#endif // PLAYERINFOWIDGET_H
