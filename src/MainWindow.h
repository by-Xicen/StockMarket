/**
 * @file        MainWindow.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       主窗口：左栏(股票列表/详情) + 右栏(玩家信息)
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class MarketSimulator;
class StockListWidget;
class StockDetailWidget;
class PlayerInfoWidget;
class PlayerPortfolio;
class StockData;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStockClicked(StockData *stock);
    void onBackToList();
    void onTickUpdated();
    void onDayEnded();
    void togglePause();
    void onBuyRequested(StockData *stock);
    void onSellRequested(StockData *stock);

private:
    void setupUI();
    void setupMarket();
    void refreshPlayerInfo();
    void updateTradeMarkersForCurrentStock();
    void keyPressEvent(QKeyEvent *event) override;

    MarketSimulator *m_simulator;
    PlayerPortfolio *m_portfolio;
    StockData *m_currentStock;
    QStackedWidget *m_stackedWidget;
    StockListWidget *m_stockListWidget;
    StockDetailWidget *m_stockDetailWidget;
    PlayerInfoWidget *m_playerInfoWidget;
    bool m_paused;
    bool m_dayEnded;
};

#endif // MAINWINDOW_H
