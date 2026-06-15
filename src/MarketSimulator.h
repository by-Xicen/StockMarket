/**
 * @file        MarketSimulator.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       市场模拟器，以1秒为周期驱动所有股票价格变动
 */

#ifndef MARKETSIMULATOR_H
#define MARKETSIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>

class StockData;

class MarketSimulator : public QObject
{
    Q_OBJECT

public:
    explicit MarketSimulator(QObject *parent = nullptr);
    ~MarketSimulator();

    /**
     * @brief 开始模拟 (启动定时器)
     */
    void start();

    /**
     * @brief 停止模拟
     */
    void stop();

    /**
     * @brief 是否正在运行
     */
    bool isRunning() const;

    /**
     * @brief 进入下一个交易日，以昨日收盘价为基础随机生成新开盘价
     */
    void newDay();

    const QVector<StockData *> &stocks() const;
    int currentTick() const;

signals:
    void tickUpdated();
    void dayEnded();

private slots:
    void onTimer();

private:
    void generateStocks();

    QTimer *m_timer;
    QVector<StockData *> m_stocks;
    int m_currentTick;
    bool m_isRunning;
};

#endif // MARKETSIMULATOR_H
