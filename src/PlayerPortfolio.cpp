/**
 * @file        PlayerPortfolio.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       玩家投资组合实现
 */

#include "PlayerPortfolio.h"
#include "StockData.h"
#include <QtMath>

PlayerPortfolio::PlayerPortfolio(double initialFunds, QObject *parent)
    : QObject(parent)
    , m_cash(initialFunds)
    , m_initialFunds(initialFunds)
    , m_dayStartValue(initialFunds)
{
}

double PlayerPortfolio::cash() const
{
    return m_cash;
}

double PlayerPortfolio::initialFunds() const
{
    return m_initialFunds;
}

double PlayerPortfolio::holdingsValue() const
{
    double value = 0;
    for (const auto &h : m_holdings) {
        value += h.shares * h.stock->currentPrice();
    }
    return value;
}

double PlayerPortfolio::totalValue() const
{
    return m_cash + holdingsValue();
}

double PlayerPortfolio::dailyProfit() const
{
    return totalValue() - m_dayStartValue;
}

double PlayerPortfolio::dailyProfitPercent() const
{
    if (qFuzzyIsNull(m_dayStartValue)) {
        return 0;
    }
    return (totalValue() - m_dayStartValue) / m_dayStartValue * 100.0;
}

double PlayerPortfolio::totalProfit() const
{
    return totalValue() - m_initialFunds;
}

double PlayerPortfolio::totalProfitPercent() const
{
    if (qFuzzyIsNull(m_initialFunds)) {
        return 0;
    }
    return (totalValue() - m_initialFunds) / m_initialFunds * 100.0;
}

bool PlayerPortfolio::buy(StockData *stock, int shares)
{
    if (!stock || shares <= 0) {
        return false;
    }

    double cost = stock->currentPrice() * shares;
    if (cost > m_cash) {
        return false;
    }

    m_cash -= cost;

    int idx = findHoldingIndex(stock);
    if (idx >= 0) {
        Holding &h = m_holdings[idx];
        h.totalCost += cost;
        h.shares += shares;
    } else {
        Holding h;
        h.stock = stock;
        h.shares = shares;
        h.totalCost = cost;
        m_holdings.append(h);
    }

    // 记录交易
    TradeRecord rec;
    rec.stock = stock;
    rec.tick = stock->currentTick();
    rec.price = stock->currentPrice();
    rec.shares = shares;
    rec.isBuy = true;
    m_tradeHistory.append(rec);

    emit portfolioChanged();
    return true;
}

bool PlayerPortfolio::sell(StockData *stock, int shares)
{
    if (!stock || shares <= 0) {
        return false;
    }

    int idx = findHoldingIndex(stock);
    if (idx < 0) {
        return false;
    }

    Holding &h = m_holdings[idx];
    if (shares > h.shares) {
        shares = h.shares;
    }

    double revenue = stock->currentPrice() * shares;
    double avgCostPerShare = h.totalCost / h.shares;
    h.totalCost -= avgCostPerShare * shares;
    h.shares -= shares;
    m_cash += revenue;

    if (h.shares == 0) {
        m_holdings.removeAt(idx);
    }

    // 记录交易
    TradeRecord rec;
    rec.stock = stock;
    rec.tick = stock->currentTick();
    rec.price = stock->currentPrice();
    rec.shares = shares;
    rec.isBuy = false;
    m_tradeHistory.append(rec);

    emit portfolioChanged();
    return true;
}

int PlayerPortfolio::sharesOwned(StockData *stock) const
{
    int idx = findHoldingIndex(stock);
    if (idx < 0) {
        return 0;
    }
    return m_holdings[idx].shares;
}

const QVector<PlayerPortfolio::Holding> &PlayerPortfolio::holdings() const
{
    return m_holdings;
}

void PlayerPortfolio::snapshotDayStart()
{
    m_dayStartValue = totalValue();
}

QVector<PlayerPortfolio::TradeRecord> PlayerPortfolio::tradeRecords(StockData *stock) const
{
    QVector<TradeRecord> result;
    for (const auto &rec : m_tradeHistory) {
        if (rec.stock == stock) {
            result.append(rec);
        }
    }
    return result;
}

void PlayerPortfolio::clearDayTrades()
{
    m_tradeHistory.clear();
}

int PlayerPortfolio::findHoldingIndex(StockData *stock) const
{
    for (int i = 0; i < m_holdings.size(); i++) {
        if (m_holdings[i].stock == stock) {
            return i;
        }
    }
    return -1;
}
