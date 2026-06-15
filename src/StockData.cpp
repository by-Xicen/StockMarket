/**
 * @file        StockData.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票数据模型实现
 */

#include "StockData.h"
#include <QRandomGenerator>
#include <QtMath>

StockData::StockData(const QString &name, double initialPrice, double volatility,
                     QObject *parent)
    : QObject(parent)
    , m_name(name)
    , m_openPrice(initialPrice)
    , m_currentPrice(initialPrice)
    , m_volatility(volatility)
    , m_currentTick(0)
    , m_isLocked(false)
{
    m_priceHistory.append(m_currentPrice);
}

QString StockData::name() const
{
    return m_name;
}

double StockData::currentPrice() const
{
    return m_currentPrice;
}

double StockData::openPrice() const
{
    return m_openPrice;
}

double StockData::changePercent() const
{
    if (qFuzzyIsNull(m_openPrice)) {
        return 0.0;
    }
    return (m_currentPrice - m_openPrice) / m_openPrice * 100.0;
}

bool StockData::isLocked() const
{
    return m_isLocked;
}

int StockData::currentTick() const
{
    return m_currentTick;
}

int StockData::totalTicks() const
{
    // 上午 9:30-11:30 (120分钟) + 下午 13:00-15:00 (120分钟) = 240 游戏分钟
    return 240;
}

const QVector<double> &StockData::priceHistory() const
{
    return m_priceHistory;
}

void StockData::tick()
{
    if (m_currentTick >= totalTicks()) {
        return;
    }

    // 已封板 (涨停或跌停)，价格不动，但仍追加价格历史以保持图表连续性
    if (m_isLocked) {
        m_priceHistory.append(m_currentPrice);
        m_currentTick++;
        return;
    }

    // 随机游走，带轻微均值回归
    double randomChange = QRandomGenerator::global()->generateDouble() * 2.0 - 1.0;
    double change = randomChange * m_volatility * m_currentPrice * 0.015;
    double meanReversion = (m_openPrice - m_currentPrice) * 0.0005;
    m_currentPrice += change + meanReversion;

    // 涨跌停板 ±10%
    double lowerBound = m_openPrice * 0.9;
    double upperBound = m_openPrice * 1.1;
    if (m_currentPrice <= lowerBound) {
        m_currentPrice = lowerBound;
        m_isLocked = true;
    }
    if (m_currentPrice >= upperBound) {
        m_currentPrice = upperBound;
        m_isLocked = true;
    }

    m_priceHistory.append(m_currentPrice);
    m_currentTick++;

    emit priceChanged();
}

void StockData::resetDay(double newOpenPrice)
{
    m_openPrice = newOpenPrice;
    m_currentPrice = newOpenPrice;
    m_currentTick = 0;
    m_isLocked = false;
    m_priceHistory.clear();
    m_priceHistory.append(m_currentPrice);
}
