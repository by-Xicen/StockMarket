/**
 * @file        StockListWidget.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票列表控件，显示所有股票的名称/价格/涨跌幅
 */

#ifndef STOCKLISTWIDGET_H
#define STOCKLISTWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QVector>

class StockData;

class StockListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StockListWidget(QWidget *parent = nullptr);

    /**
     * @brief 设置股票数据源
     */
    void setStocks(const QVector<StockData *> &stocks);

    /**
     * @brief 刷新所有行的价格与涨跌幅
     */
    void refresh();

signals:
    void stockClicked(StockData *stock);

private:
    void setupUI();

    QTableWidget *m_table;
    QVector<StockData *> m_stocks;
};

#endif // STOCKLISTWIDGET_H
