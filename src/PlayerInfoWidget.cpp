/**
 * @file        PlayerInfoWidget.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       玩家账户信息面板实现
 */

#include "PlayerInfoWidget.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QFont>

PlayerInfoWidget::PlayerInfoWidget(QWidget *parent)
    : QWidget(parent)
    , m_totalFundsValue(nullptr)
    , m_stockValueValue(nullptr)
    , m_dailyProfitValue(nullptr)
    , m_dailyProfitPctValue(nullptr)
    , m_totalProfitValue(nullptr)
    , m_totalProfitPctValue(nullptr)
    , m_pauseBtn(nullptr)
{
    setupUI();
}

void PlayerInfoWidget::setupUI()
{
    setFixedWidth(220);
    setStyleSheet("background-color: #1a1a24;");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(12, 16, 12, 16);
    mainLayout->setSpacing(0);

    // 标题
    QLabel *titleLabel = new QLabel("账户信息", this);
    titleLabel->setStyleSheet(
        "color: #9090a0; font-size: 12px; font-weight: bold; "
        "padding-bottom: 8px; border-bottom: 2px solid #333340; margin-bottom: 12px;");
    mainLayout->addWidget(titleLabel);

    // 辅助函数：创建一行信息
    auto createInfoRow = [this](const QString &label, QLabel **valueLabel) -> QFrame * {
        QFrame *row = new QFrame(this);
        QVBoxLayout *rowLayout = new QVBoxLayout(row);
        rowLayout->setContentsMargins(0, 8, 0, 8);
        rowLayout->setSpacing(4);

        QLabel *titleLbl = new QLabel(label, row);
        titleLbl->setStyleSheet("color: #707080; font-size: 11px;");
        rowLayout->addWidget(titleLbl);

        *valueLabel = new QLabel("¥0.00", row);
        (*valueLabel)->setStyleSheet("color: #e0e0e0; font-size: 15px; font-weight: bold;");
        rowLayout->addWidget(*valueLabel);

        return row;
    };

    // 总资金
    mainLayout->addWidget(createInfoRow("总资金", &m_totalFundsValue));

    // 分隔线
    QFrame *sep1 = new QFrame(this);
    sep1->setFrameShape(QFrame::HLine);
    sep1->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep1);

    // 持仓市值
    mainLayout->addWidget(createInfoRow("持仓市值", &m_stockValueValue));

    // 分隔线
    QFrame *sep2 = new QFrame(this);
    sep2->setFrameShape(QFrame::HLine);
    sep2->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep2);

    // 当日收益
    mainLayout->addWidget(createInfoRow("当日收益", &m_dailyProfitValue));

    // 分隔线
    QFrame *sep3 = new QFrame(this);
    sep3->setFrameShape(QFrame::HLine);
    sep3->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep3);

    // 当日收益率
    mainLayout->addWidget(createInfoRow("当日收益率", &m_dailyProfitPctValue));

    // 分隔线
    QFrame *sep4 = new QFrame(this);
    sep4->setFrameShape(QFrame::HLine);
    sep4->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep4);

    // 总收益
    mainLayout->addWidget(createInfoRow("总收益", &m_totalProfitValue));

    // 分隔线
    QFrame *sep5 = new QFrame(this);
    sep5->setFrameShape(QFrame::HLine);
    sep5->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep5);

    // 总收益率
    mainLayout->addWidget(createInfoRow("总收益率", &m_totalProfitPctValue));

    // 分隔线
    QFrame *sep6 = new QFrame(this);
    sep6->setFrameShape(QFrame::HLine);
    sep6->setStyleSheet("color: #2a2a36;");
    mainLayout->addWidget(sep6);

    mainLayout->addSpacing(8);

    // 暂停 / 继续按钮
    m_pauseBtn = new QPushButton("⏸ 暂停", this);
    m_pauseBtn->setStyleSheet(
        "QPushButton { background-color: #b8860b; color: #fff; border: 1px solid #daa520; "
        "border-radius: 4px; padding: 8px 16px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #daa520; }");
    connect(m_pauseBtn, &QPushButton::clicked, this, &PlayerInfoWidget::pauseToggled);
    mainLayout->addWidget(m_pauseBtn);

    mainLayout->addStretch();

    // 默认值
    setTotalFunds(100000.00);
    setStockValue(0);
    setDailyProfit(0, 0);
    setTotalProfit(0, 0);
}

void PlayerInfoWidget::setTotalFunds(double funds)
{
    m_totalFundsValue->setText(QString("¥%1").arg(funds, 0, 'f', 2));
}

void PlayerInfoWidget::setStockValue(double value)
{
    m_stockValueValue->setText(QString("¥%1").arg(value, 0, 'f', 2));
}

void PlayerInfoWidget::setDailyProfit(double profit, double profitPercent)
{
    QString sign = (profit >= 0) ? "+" : "";
    m_dailyProfitValue->setText(QString("%1¥%2").arg(sign).arg(profit, 0, 'f', 2));
    m_dailyProfitPctValue->setText(
        QString("%1%2%").arg(sign).arg(profitPercent, 0, 'f', 2));

    if (profit > 0) {
        m_dailyProfitValue->setStyleSheet(
            "color: #ff4646; font-size: 15px; font-weight: bold;");
        m_dailyProfitPctValue->setStyleSheet(
            "color: #ff4646; font-size: 15px; font-weight: bold;");
    } else if (profit < 0) {
        m_dailyProfitValue->setStyleSheet(
            "color: #46d246; font-size: 15px; font-weight: bold;");
        m_dailyProfitPctValue->setStyleSheet(
            "color: #46d246; font-size: 15px; font-weight: bold;");
    } else {
        m_dailyProfitValue->setStyleSheet(
            "color: #e0e0e0; font-size: 15px; font-weight: bold;");
        m_dailyProfitPctValue->setStyleSheet(
            "color: #e0e0e0; font-size: 15px; font-weight: bold;");
    }
}

void PlayerInfoWidget::setTotalProfit(double profit, double profitPercent)
{
    QString sign = (profit >= 0) ? "+" : "";
    m_totalProfitValue->setText(QString("%1¥%2").arg(sign).arg(profit, 0, 'f', 2));
    m_totalProfitPctValue->setText(
        QString("%1%2%").arg(sign).arg(profitPercent, 0, 'f', 2));

    if (profit > 0) {
        m_totalProfitValue->setStyleSheet(
            "color: #ff4646; font-size: 15px; font-weight: bold;");
        m_totalProfitPctValue->setStyleSheet(
            "color: #ff4646; font-size: 15px; font-weight: bold;");
    } else if (profit < 0) {
        m_totalProfitValue->setStyleSheet(
            "color: #46d246; font-size: 15px; font-weight: bold;");
        m_totalProfitPctValue->setStyleSheet(
            "color: #46d246; font-size: 15px; font-weight: bold;");
    } else {
        m_totalProfitValue->setStyleSheet(
            "color: #e0e0e0; font-size: 15px; font-weight: bold;");
        m_totalProfitPctValue->setStyleSheet(
            "color: #e0e0e0; font-size: 15px; font-weight: bold;");
    }
}

void PlayerInfoWidget::setPaused(bool paused)
{
    if (paused) {
        m_pauseBtn->setText("▶ 继续");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #2a7a2a; color: #fff; border: 1px solid #3a9a3a; "
            "border-radius: 4px; padding: 8px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #3a9a3a; }");
    } else {
        m_pauseBtn->setText("⏸ 暂停");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #b8860b; color: #fff; border: 1px solid #daa520; "
            "border-radius: 4px; padding: 8px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #daa520; }");
    }
}

void PlayerInfoWidget::setDayEnded(bool ended)
{
    if (ended) {
        m_pauseBtn->setText("▶▶ 下一交易日");
        m_pauseBtn->setStyleSheet(
            "QPushButton { background-color: #1a6ab5; color: #fff; border: 1px solid #2a8ad5; "
            "border-radius: 4px; padding: 8px 16px; font-size: 13px; font-weight: bold; }"
            "QPushButton:hover { background-color: #2a8ad5; }");
    }
}
