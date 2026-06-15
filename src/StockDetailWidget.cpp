/**
 * @file        StockDetailWidget.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票详情面板实现
 */

#include "StockDetailWidget.h"
#include "StockData.h"
#include "StockChartWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

StockDetailWidget::StockDetailWidget(QWidget *parent)
    : QWidget(parent)
    , m_stock(nullptr)
    , m_chart(nullptr)
    , m_nameLabel(nullptr)
    , m_priceLabel(nullptr)
    , m_changeLabel(nullptr)
    , m_backBtn(nullptr)
    , m_buyBtn(nullptr)
    , m_sellBtn(nullptr)
    , m_cancelBtn(nullptr)
    , m_pauseBtn(nullptr)
{
    setupUI();
}

void StockDetailWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ---- 顶栏 ----
    QFrame *topBar = new QFrame(this);
    topBar->setFixedHeight(44);
    topBar->setStyleSheet(
        "QFrame { background-color: #1e1e26; border-bottom: 1px solid #333340; }");
    QHBoxLayout *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(8, 4, 12, 4);

    m_backBtn = new QPushButton("← 返回", topBar);
    m_backBtn->setFixedWidth(70);
    m_backBtn->setStyleSheet(
        "QPushButton { background: #2a2a36; color: #b0b0c0; border: 1px solid #3a3a48; "
        "border-radius: 4px; padding: 4px 8px; font-size: 12px; }"
        "QPushButton:hover { background: #3a3a48; color: #e0e0e0; }");
    connect(m_backBtn, &QPushButton::clicked, this, &StockDetailWidget::backRequested);

    m_nameLabel = new QLabel("--", topBar);
    m_nameLabel->setStyleSheet("color: #e0e0e0; font-size: 15px; font-weight: bold;");

    m_priceLabel = new QLabel("¥--", topBar);
    m_priceLabel->setStyleSheet("color: #e0e0e0; font-size: 15px; font-weight: bold;");

    m_changeLabel = new QLabel("--", topBar);
    m_changeLabel->setStyleSheet("font-size: 14px; font-weight: bold;");

    topLayout->addWidget(m_backBtn);
    topLayout->addSpacing(20);
    topLayout->addWidget(m_nameLabel);
    topLayout->addStretch();
    topLayout->addWidget(m_priceLabel);
    topLayout->addSpacing(20);
    topLayout->addWidget(m_changeLabel);

    mainLayout->addWidget(topBar);

    // ---- 图表 ----
    m_chart = new StockChartWidget(this);
    m_chart->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(m_chart, 1);

    // ---- 底栏 ----
    QFrame *bottomBar = new QFrame(this);
    bottomBar->setFixedHeight(44);
    bottomBar->setStyleSheet(
        "QFrame { background-color: #1e1e26; border-top: 1px solid #333340; }");
    QHBoxLayout *bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(12, 4, 12, 4);
    bottomLayout->setSpacing(12);

    QString btnBaseStyle =
        "QPushButton { color: #e0e0e0; border: 1px solid #444; border-radius: 4px; "
        "padding: 6px 20px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { border-color: #666; }"
        "QPushButton:disabled { color: #555; border-color: #333; }";

    m_buyBtn = new QPushButton("买入", bottomBar);
    m_buyBtn->setStyleSheet(
        "QPushButton { background-color: #c0392b; color: #fff; border: 1px solid #e74c3c; "
        "border-radius: 4px; padding: 6px 20px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #e74c3c; }"
        "QPushButton:disabled { background-color: #5a2a2a; color: #888; border-color: #444; }");
    connect(m_buyBtn, &QPushButton::clicked, this, [this]() {
        if (m_stock) {
            emit buyRequested(m_stock);
        }
    });

    m_sellBtn = new QPushButton("卖出", bottomBar);
    m_sellBtn->setStyleSheet(
        "QPushButton { background-color: #27ae60; color: #fff; border: 1px solid #2ecc71; "
        "border-radius: 4px; padding: 6px 20px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #2ecc71; }"
        "QPushButton:disabled { background-color: #2a5a3a; color: #888; border-color: #444; }");
    connect(m_sellBtn, &QPushButton::clicked, this, [this]() {
        if (m_stock) {
            emit sellRequested(m_stock);
        }
    });

    m_cancelBtn = new QPushButton("撤单", bottomBar);
    m_cancelBtn->setStyleSheet(btnBaseStyle);
    m_cancelBtn->setEnabled(false);

    m_pauseBtn = new QPushButton("⏸ 暂停", bottomBar);
    m_pauseBtn->setStyleSheet(
        "QPushButton { background-color: #b8860b; color: #fff; border: 1px solid #daa520; "
        "border-radius: 4px; padding: 6px 16px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #daa520; }");
    connect(m_pauseBtn, &QPushButton::clicked, this, &StockDetailWidget::pauseToggled);

    bottomLayout->addStretch();
    bottomLayout->addWidget(m_buyBtn);
    bottomLayout->addWidget(m_sellBtn);
    bottomLayout->addWidget(m_cancelBtn);
    bottomLayout->addSpacing(10);
    bottomLayout->addWidget(m_pauseBtn);
    bottomLayout->addStretch();

    mainLayout->addWidget(bottomBar);
}

void StockDetailWidget::setStock(StockData *stock)
{
    if (m_stock) {
        disconnect(m_stock, &StockData::priceChanged, this, &StockDetailWidget::refresh);
    }

    m_stock = stock;

    if (m_stock) {
        connect(m_stock, &StockData::priceChanged, this, &StockDetailWidget::refresh);
        m_chart->setPriceHistory(m_stock->priceHistory());
        m_chart->setCurrentTick(m_stock->currentTick());
        updateTopBar();
    }
}

void StockDetailWidget::refresh()
{
    if (!m_stock) {
        return;
    }
    m_chart->setCurrentTick(m_stock->currentTick());
    m_chart->setPriceHistory(m_stock->priceHistory());
    updateTopBar();
}

void StockDetailWidget::updateTopBar()
{
    if (!m_stock) {
        return;
    }

    m_nameLabel->setText(m_stock->name());

    double price = m_stock->currentPrice();
    m_priceLabel->setText(QString("¥%1").arg(price, 0, 'f', 2));

    double pct = m_stock->changePercent();
    QString sign = (pct >= 0) ? "+" : "";
    m_changeLabel->setText(QString("%1%2%").arg(sign).arg(pct, 0, 'f', 2));

    if (pct > 0) {
        m_priceLabel->setStyleSheet("color: #ff4646; font-size: 15px; font-weight: bold;");
        m_changeLabel->setStyleSheet("color: #ff4646; font-size: 14px; font-weight: bold;");
    } else if (pct < 0) {
        m_priceLabel->setStyleSheet("color: #46d246; font-size: 15px; font-weight: bold;");
        m_changeLabel->setStyleSheet("color: #46d246; font-size: 14px; font-weight: bold;");
    } else {
        m_priceLabel->setStyleSheet("color: #e0e0e0; font-size: 15px; font-weight: bold;");
        m_changeLabel->setStyleSheet("color: #b0b0c0; font-size: 14px; font-weight: bold;");
    }
}

void StockDetailWidget::setPaused(bool paused)
{
    if (paused) {
        m_pauseBtn->setText("▶ 继续");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #2a7a2a; color: #fff; border: 1px solid #3a9a3a; "
            "border-radius: 4px; padding: 6px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #3a9a3a; }");
    } else {
        m_pauseBtn->setText("⏸ 暂停");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #b8860b; color: #fff; border: 1px solid #daa520; "
            "border-radius: 4px; padding: 6px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #daa520; }");
    }
}

void StockDetailWidget::setTradeMarkers(const QVector<StockChartWidget::TradeMarker> &markers)
{
    m_chart->setTradeMarkers(markers);
}

void StockDetailWidget::setDayEnded(bool ended)
{
    if (ended) {
        m_pauseBtn->setText("▶▶ 下一交易日");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #1a6ab5; color: #fff; border: 1px solid #2a8ad5; "
            "border-radius: 4px; padding: 6px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #2a8ad5; }");
    }
}
