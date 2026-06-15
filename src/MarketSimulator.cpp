/**
 * @file        MarketSimulator.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       市场模拟器实现
 */

#include "MarketSimulator.h"
#include "StockData.h"
#include <QRandomGenerator>

MarketSimulator::MarketSimulator(QObject *parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
    , m_currentTick(0)
    , m_isRunning(false)
{
    m_timer->setInterval(1000); // 每秒触发一次
    connect(m_timer, &QTimer::timeout, this, &MarketSimulator::onTimer);

    generateStocks();
}

MarketSimulator::~MarketSimulator()
{
    stop();
    qDeleteAll(m_stocks);
    m_stocks.clear();
}

void MarketSimulator::start()
{
    if (m_isRunning) {
        return;
    }
    m_isRunning = true;
    m_timer->start();
}

void MarketSimulator::stop()
{
    if (!m_isRunning) {
        return;
    }
    m_isRunning = false;
    m_timer->stop();
}

bool MarketSimulator::isRunning() const
{
    return m_isRunning;
}

const QVector<StockData *> &MarketSimulator::stocks() const
{
    return m_stocks;
}

int MarketSimulator::currentTick() const
{
    return m_currentTick;
}

void MarketSimulator::onTimer()
{
    if (m_currentTick >= 240) {
        stop();
        emit dayEnded();
        return;
    }

    for (auto *stock : m_stocks) {
        stock->tick();
    }
    m_currentTick++;

    emit tickUpdated();
}

void MarketSimulator::newDay()
{
    stop();
    m_currentTick = 0;

    for (auto *stock : m_stocks) {
        // 隔夜波动 ±3%
        double overnight = 1.0 + (QRandomGenerator::global()->generateDouble() * 0.06 - 0.03);
        double newOpen = stock->currentPrice() * overnight;
        stock->resetDay(newOpen);
    }

    start();
}

void MarketSimulator::generateStocks()
{
    m_stocks.append(new StockData("平安银行", 12.50, 0.6, this));
    m_stocks.append(new StockData("贵州茅台", 1680.00, 0.3, this));
    m_stocks.append(new StockData("宁德时代", 210.00, 0.8, this));
    m_stocks.append(new StockData("万科A", 15.80, 0.5, this));
    m_stocks.append(new StockData("中信证券", 22.30, 0.4, this));
    m_stocks.append(new StockData("五粮液", 152.00, 0.45, this));
    m_stocks.append(new StockData("招商银行", 35.60, 0.35, this));
    m_stocks.append(new StockData("恒瑞医药", 48.20, 0.5, this));
    m_stocks.append(new StockData("隆基绿能", 28.90, 0.7, this));
    m_stocks.append(new StockData("中芯国际", 52.00, 0.65, this));
}
