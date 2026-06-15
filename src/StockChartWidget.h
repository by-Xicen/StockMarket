/**
 * @file        StockChartWidget.h
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票分时走势图控件，支持折线图绘制与十字标线交互
 */

#ifndef STOCKCHARTWIDGET_H
#define STOCKCHARTWIDGET_H

#include <QWidget>
#include <QVector>
#include <QPoint>
#include <QString>

class StockChartWidget : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 交易标记 (用于在图表上标注买入/卖出点)
     */
    struct TradeMarker {
        int tick;
        double price;
        bool isBuy; // true=买入(B), false=卖出(S)
    };

    explicit StockChartWidget(QWidget *parent = nullptr);

    /**
     * @brief 设置价格历史数据
     */
    void setPriceHistory(const QVector<double> &prices);

    /**
     * @brief 设置当前 tick 索引 (决定绘制到哪个点为止)
     */
    void setCurrentTick(int tick);

    /**
     * @brief 设置交易标记点
     */
    void setTradeMarkers(const QVector<TradeMarker> &markers);

    /**
     * @brief 清除十字标线
     */
    void clearCrosshair();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QRect chartArea() const;
    QPointF dataToPixel(int tick, double price) const;
    double pixelToPrice(int y) const;
    int pixelToTick(int x) const;
    QString tickToTimeString(int tick) const;
    QString tickToDisplayTimeString(int tick) const;

    void drawBackground(QPainter &painter);
    void drawGridLines(QPainter &painter);
    void drawPriceLine(QPainter &painter);
    void drawLunchBreakMarker(QPainter &painter);
    void drawAxesLabels(QPainter &painter);
    void drawCrosshair(QPainter &painter);
    void drawTradeMarkers(QPainter &painter);

    void computePriceRange();

    QVector<double> m_priceHistory;
    int m_currentTick;

    double m_visibleMinPrice;
    double m_visibleMaxPrice;

    bool m_crosshairVisible;
    QPoint m_crosshairPixel;
    double m_crosshairPrice;
    int m_crosshairTick;
    QString m_crosshairTime;

    QVector<TradeMarker> m_tradeMarkers;

    // 边距
    static const int MarginLeft = 72;
    static const int MarginRight = 24;
    static const int MarginTop = 14;
    static const int MarginBottom = 42;

    // x轴标签位置 (tick, 时间字符串)
    struct TickLabel {
        int tick;
        QString text;
    };
    QVector<TickLabel> m_xLabels;

    // 颜色
    QColor m_bgColor;
    QColor m_chartBgColor;
    QColor m_lineColor;
    QColor m_lineFillColor;
    QColor m_gridColor;
    QColor m_textColor;
    QColor m_crosshairColor;
    QColor m_crosshairLabelBg;
    QColor m_redColor;
    QColor m_greenColor;
    QColor m_lunchBgColor;
};

#endif // STOCKCHARTWIDGET_H
