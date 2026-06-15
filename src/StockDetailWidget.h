/**
 * @file        StockDetailWidget.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       单支股票详情面板：顶栏(名称/价格/涨跌幅) + 走势图 + 底栏(操作按钮)
 */

#ifndef STOCKDETAILWIDGET_H
#define STOCKDETAILWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include "StockChartWidget.h"

class StockData;

class StockDetailWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StockDetailWidget(QWidget *parent = nullptr);

    void setStock(StockData *stock);
    void refresh();

    /**
     * @brief 设置交易标记点 (B/S)
     */
    void setTradeMarkers(const QVector<StockChartWidget::TradeMarker> &markers);

signals:
    void backRequested();
    void pauseToggled();
    void buyRequested(StockData *stock);
    void sellRequested(StockData *stock);

public slots:
    /**
     * @brief 更新暂停按钮状态
     */
    void setPaused(bool paused);

    /**
     * @brief 收盘后切换为 "下一交易日" 按钮
     */
    void setDayEnded(bool ended);

private:
    void setupUI();
    void updateTopBar();

    StockData *m_stock;
    StockChartWidget *m_chart;

    QLabel *m_nameLabel;
    QLabel *m_priceLabel;
    QLabel *m_changeLabel;
    QPushButton *m_backBtn;
    QPushButton *m_buyBtn;
    QPushButton *m_sellBtn;
    QPushButton *m_cancelBtn;
    QPushButton *m_pauseBtn;
};

#endif // STOCKDETAILWIDGET_H
