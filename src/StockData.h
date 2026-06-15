/**
 * @file        StockData.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       单支股票数据模型，维护价格历史与随机波动
 */

#ifndef STOCKDATA_H
#define STOCKDATA_H

#include <QObject>
#include <QVector>
#include <QString>

class StockData : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造一支股票
     * @param name 股票名称
     * @param initialPrice 初始价格
     * @param volatility 波动率 (0~1, 越大波动越剧烈)
     * @param parent 父对象
     */
    explicit StockData(const QString &name, double initialPrice, double volatility,
                       QObject *parent = nullptr);

    QString name() const;
    double currentPrice() const;
    double openPrice() const;
    double changePercent() const;
    bool isLocked() const;
    int currentTick() const;
    int totalTicks() const;
    const QVector<double> &priceHistory() const;

    /**
     * @brief 推进一个时间单位 (1游戏分钟 = 1现实秒)
     */
    void tick();

    /**
     * @brief 重置为新的一天
     * @param newOpenPrice 新开盘价
     */
    void resetDay(double newOpenPrice);

signals:
    void priceChanged();

private:
    QString m_name;
    double m_openPrice;
    double m_currentPrice;
    double m_volatility;
    QVector<double> m_priceHistory;
    int m_currentTick;
    bool m_isLocked;
};

#endif // STOCKDATA_H
