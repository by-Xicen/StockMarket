/**
 * @file        StockListWidget.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票列表控件实现
 */

#include "StockListWidget.h"
#include "StockData.h"
#include <QVBoxLayout>
#include <QHeaderView>

StockListWidget::StockListWidget(QWidget *parent)
    : QWidget(parent)
    , m_table(nullptr)
{
    setupUI();
}

void StockListWidget::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(3);
    m_table->setHorizontalHeaderLabels({"股票名称", "当前价格", "涨跌幅"});

    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setShowGrid(false);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setFocusPolicy(Qt::NoFocus);

    QHeaderView *header = m_table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Stretch);
    header->setSectionResizeMode(1, QHeaderView::Fixed);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->setColumnWidth(1, 110);
    m_table->setColumnWidth(2, 100);

    // 深色主题
    m_table->setStyleSheet(
        "QTableWidget { background-color: #16161c; color: #d0d0d8; border: none; "
        "font-size: 14px; }"
        "QTableWidget::item { padding: 8px 12px; border-bottom: 1px solid #25252e; }"
        "QTableWidget::item:selected { background-color: #2a2a3a; color: #ffffff; }"
        "QHeaderView::section { background-color: #1a1a24; color: #9090a0; "
        "border: none; border-bottom: 2px solid #333340; padding: 8px 12px; "
        "font-size: 12px; font-weight: bold; }"
        "QTableWidget { alternate-background-color: #1a1a22; }");

    layout->addWidget(m_table);

    connect(m_table, &QTableWidget::cellClicked, this, [this](int row, int) {
        if (row >= 0 && row < m_stocks.size()) {
            emit stockClicked(m_stocks[row]);
        }
    });
}

void StockListWidget::setStocks(const QVector<StockData *> &stocks)
{
    m_stocks = stocks;
    m_table->setRowCount(stocks.size());

    for (int i = 0; i < stocks.size(); i++) {
        StockData *stock = stocks[i];

        QTableWidgetItem *nameItem = new QTableWidgetItem(stock->name());
        nameItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_table->setItem(i, 0, nameItem);

        QTableWidgetItem *priceItem = new QTableWidgetItem(
            QString("¥%1").arg(stock->currentPrice(), 0, 'f', 2));
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(i, 1, priceItem);

        double pct = stock->changePercent();
        QString sign = (pct >= 0) ? "+" : "";
        QTableWidgetItem *changeItem = new QTableWidgetItem(
            QString("%1%2%").arg(sign).arg(pct, 0, 'f', 2));
        changeItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(i, 2, changeItem);
    }
}

void StockListWidget::refresh()
{
    for (int i = 0; i < m_stocks.size(); i++) {
        StockData *stock = m_stocks[i];

        QTableWidgetItem *priceItem = m_table->item(i, 1);
        if (priceItem) {
            priceItem->setText(QString("¥%1").arg(stock->currentPrice(), 0, 'f', 2));
        }

        QTableWidgetItem *changeItem = m_table->item(i, 2);
        if (changeItem) {
            double pct = stock->changePercent();
            QString sign = (pct >= 0) ? "+" : "";
            changeItem->setText(QString("%1%2%").arg(sign).arg(pct, 0, 'f', 2));

            if (pct > 0) {
                changeItem->setForeground(QColor(255, 70, 70));
            } else if (pct < 0) {
                changeItem->setForeground(QColor(70, 210, 70));
            } else {
                changeItem->setForeground(QColor(200, 200, 210));
            }
        }
    }
}
