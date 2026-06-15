/**
 * @file        PlayerPortfolio.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       玩家投资组合：资金管理、持仓、买入卖出、收益计算
 */

#ifndef PLAYERPORTFOLIO_H
#define PLAYERPORTFOLIO_H

#include <QObject>
#include <QVector>

class StockData;

class PlayerPortfolio : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 单支持仓记录
     */
    struct Holding {
        StockData *stock;
        int shares;
        double totalCost; // 买入总成本
    };

    /**
     * @brief 单笔交易记录
     */
    struct TradeRecord {
        StockData *stock;
        int tick;
        double price;
        int shares;
        bool isBuy; // true=买入, false=卖出
    };

    explicit PlayerPortfolio(double initialFunds, QObject *parent = nullptr);

    double cash() const;
    double initialFunds() const;
    double holdingsValue() const;
    double totalValue() const;           // 现金 + 持仓市值
    double dailyProfit() const;          // 当日收益
    double dailyProfitPercent() const;   // 当日收益率
    double totalProfit() const;          // 总收益
    double totalProfitPercent() const;   // 总收益率

    /**
     * @brief 买入 (市价)
     * @return 是否成功
     */
    bool buy(StockData *stock, int shares);

    /**
     * @brief 卖出
     * @return 是否成功
     */
    bool sell(StockData *stock, int shares);

    /**
     * @brief 查询某股票持有数量
     */
    int sharesOwned(StockData *stock) const;

    const QVector<Holding> &holdings() const;

    /**
     * @brief 查询某股票当日的交易记录
     */
    QVector<TradeRecord> tradeRecords(StockData *stock) const;

    /**
     * @brief 清除当日交易记录 (新交易日调用)
     */
    void clearDayTrades();

    /**
     * @brief 记录当日开盘时的总资产 (用于计算当日收益)
     */
    void snapshotDayStart();

signals:
    void portfolioChanged();

private:
    int findHoldingIndex(StockData *stock) const;

    double m_cash;
    double m_initialFunds;
    double m_dayStartValue;
    QVector<Holding> m_holdings;
    QVector<TradeRecord> m_tradeHistory;
};

#endif // PLAYERPORTFOLIO_H
