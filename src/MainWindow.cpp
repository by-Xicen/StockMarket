/**
 * @file        MainWindow.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       主窗口实现
 */

#include "MainWindow.h"
#include "MarketSimulator.h"
#include "PlayerPortfolio.h"
#include "StockData.h"
#include "StockListWidget.h"
#include "StockDetailWidget.h"
#include "PlayerInfoWidget.h"
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QSplitter>
#include <QFrame>
#include <QMessageBox>
#include <QKeyEvent>
#include <QShortcut>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_simulator(nullptr)
    , m_portfolio(nullptr)
    , m_currentStock(nullptr)
    , m_stackedWidget(nullptr)
    , m_stockListWidget(nullptr)
    , m_stockDetailWidget(nullptr)
    , m_playerInfoWidget(nullptr)
    , m_paused(false)
    , m_dayEnded(false)
{
    setupUI();
    setupMarket();
    setWindowTitle("股市模拟");
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 全局深色主题
    setStyleSheet(
        "QMainWindow { background-color: #16161c; }"
        "QWidget { font-family: 'Microsoft YaHei'; }");

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 左栏: QStackedWidget
    m_stackedWidget = new QStackedWidget(centralWidget);

    // 页面 0: 股票列表
    m_stockListWidget = new StockListWidget(m_stackedWidget);
    m_stackedWidget->addWidget(m_stockListWidget);

    // 页面 1: 股票详情
    m_stockDetailWidget = new StockDetailWidget(m_stackedWidget);
    m_stackedWidget->addWidget(m_stockDetailWidget);

    m_stackedWidget->setCurrentIndex(0);

    // 右栏: 玩家信息
    m_playerInfoWidget = new PlayerInfoWidget(centralWidget);

    // 分隔线
    QFrame *separator = new QFrame(centralWidget);
    separator->setFrameShape(QFrame::VLine);
    separator->setStyleSheet("color: #333340;");
    separator->setFixedWidth(2);

    mainLayout->addWidget(m_stackedWidget, 1);
    mainLayout->addWidget(separator);
    mainLayout->addWidget(m_playerInfoWidget);

    // 信号连接
    connect(m_stockListWidget, &StockListWidget::stockClicked,
            this, &MainWindow::onStockClicked);
    connect(m_stockDetailWidget, &StockDetailWidget::backRequested,
            this, &MainWindow::onBackToList);
    connect(m_stockDetailWidget, &StockDetailWidget::pauseToggled,
            this, &MainWindow::togglePause);
    connect(m_stockDetailWidget, &StockDetailWidget::buyRequested,
            this, &MainWindow::onBuyRequested);
    connect(m_stockDetailWidget, &StockDetailWidget::sellRequested,
            this, &MainWindow::onSellRequested);
    connect(m_playerInfoWidget, &PlayerInfoWidget::pauseToggled,
            this, &MainWindow::togglePause);

    // Space 快捷暂停/继续
    QShortcut *pauseShortcut = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(pauseShortcut, &QShortcut::activated, this, &MainWindow::togglePause);
}

void MainWindow::setupMarket()
{
    m_simulator = new MarketSimulator(this);
    m_portfolio = new PlayerPortfolio(100000.00, this);

    connect(m_simulator, &MarketSimulator::tickUpdated,
            this, &MainWindow::onTickUpdated);
    connect(m_simulator, &MarketSimulator::dayEnded,
            this, &MainWindow::onDayEnded);
    connect(m_portfolio, &PlayerPortfolio::portfolioChanged,
            this, &MainWindow::refreshPlayerInfo);

    m_stockListWidget->setStocks(m_simulator->stocks());
    m_simulator->start();
    refreshPlayerInfo();
}

void MainWindow::onStockClicked(StockData *stock)
{
    if (!stock) {
        return;
    }
    m_currentStock = stock;
    m_stockDetailWidget->setStock(stock);
    m_stackedWidget->setCurrentIndex(1);
    updateTradeMarkersForCurrentStock();
}

void MainWindow::onBackToList()
{
    m_stackedWidget->setCurrentIndex(0);
}

void MainWindow::onTickUpdated()
{
    m_stockListWidget->refresh();
    refreshPlayerInfo();

    if (m_stackedWidget->currentIndex() == 1) {
        m_stockDetailWidget->refresh();
    }
}

void MainWindow::onDayEnded()
{
    m_paused = true;
    m_dayEnded = true;
    m_stockDetailWidget->setDayEnded(true);
    m_playerInfoWidget->setDayEnded(true);
    QMessageBox::information(this, "收盘", "今日交易已结束 (15:00 收盘)");
}

void MainWindow::togglePause()
{
    if (!m_simulator) {
        return;
    }

    // 收盘后点击进入下一交易日
    if (m_dayEnded) {
        m_dayEnded = false;
        m_paused = false;
        m_portfolio->clearDayTrades();
        m_simulator->newDay();
        m_portfolio->snapshotDayStart();
        m_stockDetailWidget->setPaused(false);
        m_playerInfoWidget->setPaused(false);
        m_stockListWidget->setStocks(m_simulator->stocks());
        updateTradeMarkersForCurrentStock();
        refreshPlayerInfo();
        return;
    }

    m_paused = !m_paused;

    if (m_paused) {
        m_simulator->stop();
    } else {
        m_simulator->start();
    }

    m_stockDetailWidget->setPaused(m_paused);
    m_playerInfoWidget->setPaused(m_paused);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        togglePause();
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::onBuyRequested(StockData *stock)
{
    if (!m_portfolio || !stock) {
        return;
    }

    // 进入交易时自动暂停
    bool wasPaused = m_paused;
    if (!wasPaused) {
        m_simulator->stop();
        m_paused = true;
        m_stockDetailWidget->setPaused(true);
        m_playerInfoWidget->setPaused(true);
    }

    double price = stock->currentPrice();
    int maxShares = (int)(m_portfolio->cash() / price);
    if (maxShares <= 0) {
        QMessageBox::warning(this, "资金不足", "可用资金不足以买入该股票。");
        if (!wasPaused) {
            m_simulator->start();
            m_paused = false;
            m_stockDetailWidget->setPaused(false);
            m_playerInfoWidget->setPaused(false);
        }
        return;
    }

    bool ok = false;
    int shares = QInputDialog::getInt(this, "买入 " + stock->name(),
        QString("当前价格: ¥%1\n可买入最多 %2 股\n请输入买入数量:")
            .arg(price, 0, 'f', 2).arg(maxShares),
        100, 1, maxShares, 1, &ok);

    if (ok) {
        if (!m_portfolio->buy(stock, shares)) {
            QMessageBox::warning(this, "交易失败", "买入失败，请检查资金是否充足。");
        }
        updateTradeMarkersForCurrentStock();
    }

    if (!wasPaused) {
        m_simulator->start();
        m_paused = false;
        m_stockDetailWidget->setPaused(false);
        m_playerInfoWidget->setPaused(false);
    }
}

void MainWindow::onSellRequested(StockData *stock)
{
    if (!m_portfolio || !stock) {
        return;
    }

    int owned = m_portfolio->sharesOwned(stock);
    if (owned <= 0) {
        QMessageBox::warning(this, "无持仓", "您当前未持有该股票。");
        return;
    }

    // 进入交易时自动暂停
    bool wasPaused = m_paused;
    if (!wasPaused) {
        m_simulator->stop();
        m_paused = true;
        m_stockDetailWidget->setPaused(true);
        m_playerInfoWidget->setPaused(true);
    }

    bool ok = false;
    int shares = QInputDialog::getInt(this, "卖出 " + stock->name(),
        QString("当前价格: ¥%1\n持有 %2 股\n请输入卖出数量:")
            .arg(stock->currentPrice(), 0, 'f', 2).arg(owned),
        owned, 1, owned, 1, &ok);

    if (ok) {
        if (!m_portfolio->sell(stock, shares)) {
            QMessageBox::warning(this, "交易失败", "卖出失败。");
        }
        updateTradeMarkersForCurrentStock();
    }

    if (!wasPaused) {
        m_simulator->start();
        m_paused = false;
        m_stockDetailWidget->setPaused(false);
        m_playerInfoWidget->setPaused(false);
    }
}

void MainWindow::refreshPlayerInfo()
{
    if (!m_portfolio) {
        return;
    }

    m_playerInfoWidget->setTotalFunds(m_portfolio->cash());
    m_playerInfoWidget->setStockValue(m_portfolio->holdingsValue());
    m_playerInfoWidget->setDailyProfit(m_portfolio->dailyProfit(),
                                       m_portfolio->dailyProfitPercent());
    m_playerInfoWidget->setTotalProfit(m_portfolio->totalProfit(),
                                       m_portfolio->totalProfitPercent());
}

void MainWindow::updateTradeMarkersForCurrentStock()
{
    if (!m_currentStock || !m_portfolio) {
        return;
    }

    QVector<PlayerPortfolio::TradeRecord> records = m_portfolio->tradeRecords(m_currentStock);
    QVector<StockChartWidget::TradeMarker> markers;
    for (const auto &rec : records) {
        StockChartWidget::TradeMarker m;
        m.tick = rec.tick;
        m.price = rec.price;
        m.isBuy = rec.isBuy;
        markers.append(m);
    }
    m_stockDetailWidget->setTradeMarkers(markers);
}
