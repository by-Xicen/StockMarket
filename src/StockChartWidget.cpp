/**
 * @file        StockChartWidget.cpp
 * @author      Yibin Zhu
 * @date        2026-06-15
 * @brief       股票分时走势图控件实现
 */

#include "StockChartWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QtMath>
#include <algorithm>

StockChartWidget::StockChartWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentTick(0)
    , m_visibleMinPrice(0)
    , m_visibleMaxPrice(0)
    , m_crosshairVisible(false)
    , m_crosshairPrice(0)
    , m_crosshairTick(0)
{
    setMouseTracking(true);
    setMinimumSize(400, 300);

    // 深色主题配色
    m_bgColor = QColor(22, 22, 28);
    m_chartBgColor = QColor(18, 18, 24);
    m_lineColor = QColor(64, 158, 255);
    m_lineFillColor = QColor(64, 158, 255, 30);
    m_gridColor = QColor(50, 50, 58);
    m_textColor = QColor(180, 180, 190);
    m_crosshairColor = QColor(220, 220, 220, 200);
    m_crosshairLabelBg = QColor(45, 45, 55);
    m_redColor = QColor(255, 70, 70);
    m_greenColor = QColor(70, 210, 70);
    m_lunchBgColor = QColor(35, 35, 42);

    // 初始化 x 轴标签
    m_xLabels.append({0,   "9:30"});
    m_xLabels.append({30,  "10:00"});
    m_xLabels.append({60,  "10:30"});
    m_xLabels.append({90,  "11:00"});
    m_xLabels.append({120, "13:00"});
    m_xLabels.append({150, "13:30"});
    m_xLabels.append({180, "14:00"});
    m_xLabels.append({210, "14:30"});
    m_xLabels.append({239, "15:00"});
}

void StockChartWidget::setPriceHistory(const QVector<double> &prices)
{
    m_priceHistory = prices;
    m_currentTick = qMax(0, prices.size() - 1);
    computePriceRange();
    update();
}

void StockChartWidget::setCurrentTick(int tick)
{
    m_currentTick = tick;
    computePriceRange();
    update();
}

void StockChartWidget::clearCrosshair()
{
    m_crosshairVisible = false;
    update();
}

QRect StockChartWidget::chartArea() const
{
    return QRect(MarginLeft, MarginTop,
                 width() - MarginLeft - MarginRight,
                 height() - MarginTop - MarginBottom);
}

void StockChartWidget::computePriceRange()
{
    if (m_priceHistory.isEmpty() || m_currentTick < 0) {
        m_visibleMinPrice = 0;
        m_visibleMaxPrice = 100;
        return;
    }

    int count = qMin(m_currentTick + 1, m_priceHistory.size());
    auto begin = m_priceHistory.begin();
    auto end = begin + count;
    auto [minIt, maxIt] = std::minmax_element(begin, end);
    double minP = *minIt;
    double maxP = *maxIt;

    double range = maxP - minP;
    if (range < 0.001) {
        range = qMax(maxP * 0.05, 0.5);
    }

    double padding = range * 0.12;
    m_visibleMinPrice = minP - padding;
    m_visibleMaxPrice = maxP + padding;

    if (m_visibleMinPrice < 0) {
        m_visibleMinPrice = 0;
    }
}

QPointF StockChartWidget::dataToPixel(int tick, double price) const
{
    QRect area = chartArea();
    if (area.width() <= 0 || area.height() <= 0) {
        return QPointF(0, 0);
    }

    double xRatio = (double)tick / 239.0;
    double x = area.left() + area.width() * xRatio;

    double priceRange = m_visibleMaxPrice - m_visibleMinPrice;
    if (priceRange < 0.001) {
        priceRange = 1.0;
    }
    double yRatio = (price - m_visibleMinPrice) / priceRange;
    double y = area.bottom() - area.height() * yRatio;

    return QPointF(x, y);
}

double StockChartWidget::pixelToPrice(int y) const
{
    QRect area = chartArea();
    if (area.height() <= 0) {
        return 0;
    }
    double yRatio = 1.0 - (double)(y - area.top()) / area.height();
    return m_visibleMinPrice + yRatio * (m_visibleMaxPrice - m_visibleMinPrice);
}

int StockChartWidget::pixelToTick(int x) const
{
    QRect area = chartArea();
    if (area.width() <= 0) {
        return 0;
    }
    double ratio = (double)(x - area.left()) / area.width();
    int tick = qRound(ratio * 239.0);
    return qBound(0, tick, 239);
}

QString StockChartWidget::tickToTimeString(int tick) const
{
    tick = qBound(0, tick, 239);

    int totalMinutes;
    if (tick < 120) {
        totalMinutes = 9 * 60 + 30 + tick;
    } else {
        totalMinutes = 13 * 60 + (tick - 120);
    }

    int hour = totalMinutes / 60;
    int minute = totalMinutes % 60;
    return QString("%1:%2").arg(hour, 2, 10, QChar('0')).arg(minute, 2, 10, QChar('0'));
}

QString StockChartWidget::tickToDisplayTimeString(int tick) const
{
    return tickToTimeString(tick);
}

void StockChartWidget::paintEvent(QPaintEvent * /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(painter);
    drawGridLines(painter);
    drawLunchBreakMarker(painter);
    drawPriceLine(painter);
    drawTradeMarkers(painter);
    drawAxesLabels(painter);

    if (m_crosshairVisible) {
        drawCrosshair(painter);
    }
}

void StockChartWidget::drawBackground(QPainter &painter)
{
    painter.fillRect(rect(), m_bgColor);

    QRect area = chartArea();
    painter.fillRect(area, m_chartBgColor);

    painter.setPen(QPen(m_gridColor, 1));
    painter.drawRect(area);
}

void StockChartWidget::drawGridLines(QPainter &painter)
{
    QRect area = chartArea();
    if (area.width() <= 0 || area.height() <= 0) {
        return;
    }

    painter.setPen(QPen(m_gridColor, 1, Qt::DotLine));

    // 水平网格线 - 5条等分
    int hLineCount = 5;
    for (int i = 0; i <= hLineCount; i++) {
        int y = area.top() + area.height() * i / hLineCount;
        painter.drawLine(area.left(), y, area.right(), y);
    }

    // 垂直网格线 - 在标签位置
    for (const auto &label : m_xLabels) {
        QPointF pt = dataToPixel(label.tick, m_visibleMinPrice);
        int x = qRound(pt.x());
        if (x >= area.left() && x <= area.right()) {
            painter.drawLine(x, area.top(), x, area.bottom());
        }
    }
}

void StockChartWidget::drawPriceLine(QPainter &painter)
{
    QRect area = chartArea();
    if (m_priceHistory.isEmpty() || area.width() <= 0 || area.height() <= 0) {
        return;
    }

    int visibleCount = qMin(m_currentTick + 1, m_priceHistory.size());
    if (visibleCount < 2) {
        return;
    }

    QPainterPath linePath;
    QPainterPath fillPath;

    QPointF firstPt = dataToPixel(0, m_priceHistory[0]);
    linePath.moveTo(firstPt);
    fillPath.moveTo(QPointF(firstPt.x(), area.bottom()));
    fillPath.lineTo(firstPt);

    for (int i = 1; i < visibleCount; i++) {
        QPointF pt = dataToPixel(i, m_priceHistory[i]);
        linePath.lineTo(pt);
        fillPath.lineTo(pt);
    }

    QPointF lastPt = dataToPixel(visibleCount - 1, m_priceHistory[visibleCount - 1]);
    fillPath.lineTo(QPointF(lastPt.x(), area.bottom()));
    fillPath.closeSubpath();

    // 填充渐变
    QLinearGradient gradient(0, area.top(), 0, area.bottom());
    QColor fillStart = m_lineFillColor;
    QColor fillEnd = QColor(m_lineColor.red(), m_lineColor.green(), m_lineColor.blue(), 5);
    gradient.setColorAt(0.0, fillStart);
    gradient.setColorAt(1.0, fillEnd);
    painter.fillPath(fillPath, gradient);

    // 折线
    QPen linePen(m_lineColor, 2);
    painter.setPen(linePen);
    painter.drawPath(linePath);
}

void StockChartWidget::drawLunchBreakMarker(QPainter &painter)
{
    QRect area = chartArea();
    if (area.width() <= 0) {
        return;
    }

    // 上午收盘 (tick 119) 到下午开盘 (tick 120) 之间绘制午休标记
    QPointF morningEnd = dataToPixel(119, m_visibleMinPrice);
    QPointF afternoonStart = dataToPixel(120, m_visibleMinPrice);

    int leftX = qRound(morningEnd.x());
    int rightX = qRound(afternoonStart.x());

    if (rightX - leftX > 4) {
        QRect gapRect(leftX, area.top(), rightX - leftX, area.height());
        painter.fillRect(gapRect, m_lunchBgColor);

        painter.setPen(QPen(m_gridColor, 1, Qt::DashLine));
        painter.drawLine(leftX, area.top(), leftX, area.bottom());
        painter.drawLine(rightX, area.top(), rightX, area.bottom());
    } else {
        painter.setPen(QPen(m_gridColor, 1, Qt::DashLine));
        painter.drawLine(leftX, area.top(), leftX, area.bottom());
    }
}

void StockChartWidget::drawAxesLabels(QPainter &painter)
{
    QRect area = chartArea();
    if (area.width() <= 0 || area.height() <= 0) {
        return;
    }

    QFont labelFont("Microsoft YaHei", 9);
    painter.setFont(labelFont);
    painter.setPen(m_textColor);

    // y轴价格标签
    int hLineCount = 5;
    for (int i = 0; i <= hLineCount; i++) {
        double price = m_visibleMinPrice + (m_visibleMaxPrice - m_visibleMinPrice) * (hLineCount - i) / hLineCount;
        int y = area.top() + area.height() * i / hLineCount;

        QString priceStr;
        if (price >= 1000) {
            priceStr = QString("%1").arg(price, 0, 'f', 0);
        } else if (price >= 10) {
            priceStr = QString("%1").arg(price, 0, 'f', 1);
        } else {
            priceStr = QString("%1").arg(price, 0, 'f', 2);
        }

        QRect textRect(0, y - 10, MarginLeft - 6, 20);
        painter.drawText(textRect, Qt::AlignRight | Qt::AlignVCenter, priceStr);
    }

    // x轴时间标签
    QFont smallFont("Microsoft YaHei", 8);
    painter.setFont(smallFont);

    for (const auto &label : m_xLabels) {
        QPointF pt = dataToPixel(label.tick, m_visibleMinPrice);
        int x = qRound(pt.x());

        if (x < area.left() - 20 || x > area.right() + 20) {
            continue;
        }

        QRect textRect(x - 28, area.bottom() + 4, 56, 18);
        painter.drawText(textRect, Qt::AlignHCenter | Qt::AlignTop, label.text);
    }
}

void StockChartWidget::drawCrosshair(QPainter &painter)
{
    QRect area = chartArea();
    if (area.width() <= 0 || area.height() <= 0) {
        return;
    }

    // 根据当前 Y 轴范围实时计算像素位置
    QPointF dataPt = dataToPixel(m_crosshairTick, m_crosshairPrice);
    int cx = qRound(dataPt.x());
    int cy = qRound(dataPt.y());

    QPen dashPen(m_crosshairColor, 1, Qt::DashLine);
    painter.setPen(dashPen);

    // 水平虚线
    int clampedY = qBound(area.top(), cy, area.bottom());
    painter.drawLine(area.left(), clampedY, area.right(), clampedY);

    // 垂直虚线
    int clampedX = qBound(area.left(), cx, area.right());
    painter.drawLine(clampedX, area.top(), clampedX, area.bottom());

    // 十字线圆点
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_crosshairColor);
    painter.drawEllipse(QPoint(clampedX, clampedY), 4, 4);

    QFont labelFont("Microsoft YaHei", 9);
    painter.setFont(labelFont);

    // 左侧价格标签
    QString priceStr = QString("¥%1").arg(m_crosshairPrice, 0, 'f', 2);
    QFontMetrics fm(labelFont);
    int priceTextWidth = fm.horizontalAdvance(priceStr) + 10;
    int priceTextHeight = fm.height() + 6;

    int labelY = clampedY - priceTextHeight / 2;
    labelY = qBound(0, labelY, height() - priceTextHeight);

    QRect priceBgRect(4, labelY, priceTextWidth, priceTextHeight);
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_crosshairLabelBg);
    painter.drawRoundedRect(priceBgRect, 3, 3);

    painter.setPen(m_textColor);
    painter.drawText(priceBgRect, Qt::AlignCenter, priceStr);

    // 底轴时间标签
    QString timeStr = m_crosshairTime;
    int timeTextWidth = fm.horizontalAdvance(timeStr) + 10;

    int timeX = clampedX - timeTextWidth / 2;
    timeX = qBound(area.left(), timeX, area.right() - timeTextWidth);

    QRect timeBgRect(timeX, area.bottom() + 6, timeTextWidth, priceTextHeight);
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_crosshairLabelBg);
    painter.drawRoundedRect(timeBgRect, 3, 3);

    painter.setPen(m_textColor);
    painter.drawText(timeBgRect, Qt::AlignCenter, timeStr);

    // 顶部气泡标签: 时间 + 价格
    QString topLabel = m_crosshairTime + "  ¥" + QString::number(m_crosshairPrice, 'f', 2);
    int topTextWidth = fm.horizontalAdvance(topLabel) + 16;
    int topTextHeight = fm.height() + 8;

    int topX = clampedX - topTextWidth / 2;
    topX = qBound(0, topX, width() - topTextWidth);

    QRect topBgRect(topX, area.top() - topTextHeight - 4, topTextWidth, topTextHeight);
    if (topBgRect.top() < 0) {
        topBgRect.moveTop(area.top() + 4);
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(m_crosshairLabelBg);
    painter.drawRoundedRect(topBgRect, 4, 4);

    // 顶部标签中的价格颜色：涨红跌绿
    if (m_priceHistory.size() > 0 && m_crosshairTick < m_priceHistory.size()) {
        double openP = m_priceHistory.first();
        if (m_crosshairPrice > openP) {
            painter.setPen(m_redColor);
        } else if (m_crosshairPrice < openP) {
            painter.setPen(m_greenColor);
        } else {
            painter.setPen(m_textColor);
        }
    } else {
        painter.setPen(m_textColor);
    }
    painter.drawText(topBgRect, Qt::AlignCenter, topLabel);
}

void StockChartWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint pos = event->pos();
        int tick = pixelToTick(pos.x());

        // 若该时刻尚未发生，竖线回到当前最新时刻
        if (m_priceHistory.isEmpty()) {
            return;
        }
        int lastIndex = m_priceHistory.size() - 1;
        if (tick > lastIndex) {
            tick = lastIndex;
        }

        m_crosshairTick = tick;
        m_crosshairTime = tickToTimeString(m_crosshairTick);
        m_crosshairPrice = m_priceHistory[tick];

        // X/Y 像素均对齐到实际数据点
        QPointF dataPt = dataToPixel(tick, m_crosshairPrice);
        m_crosshairPixel = QPoint(qRound(dataPt.x()), qRound(dataPt.y()));

        m_crosshairVisible = true;
        update();
    }
}

void StockChartWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_crosshairVisible && (event->buttons() & Qt::LeftButton)) {
        QPoint pos = event->pos();
        int tick = pixelToTick(pos.x());

        if (m_priceHistory.isEmpty()) {
            return;
        }
        int lastIndex = m_priceHistory.size() - 1;
        if (tick > lastIndex) {
            tick = lastIndex;
        }

        m_crosshairTick = tick;
        m_crosshairTime = tickToTimeString(m_crosshairTick);
        m_crosshairPrice = m_priceHistory[tick];

        QPointF dataPt = dataToPixel(tick, m_crosshairPrice);
        m_crosshairPixel = QPoint(qRound(dataPt.x()), qRound(dataPt.y()));

        update();
    }
}

void StockChartWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    computePriceRange();
}

void StockChartWidget::leaveEvent(QEvent *event)
{
    QWidget::leaveEvent(event);
    // 鼠标离开不自动清除十字标线，保留用户设置的参考线
}

void StockChartWidget::setTradeMarkers(const QVector<TradeMarker> &markers)
{
    m_tradeMarkers = markers;
    update();
}

void StockChartWidget::drawTradeMarkers(QPainter &painter)
{
    if (m_tradeMarkers.isEmpty()) {
        return;
    }

    QRect area = chartArea();
    if (area.width() <= 0 || area.height() <= 0) {
        return;
    }

    QFont markerFont("Microsoft YaHei", 9);
    markerFont.setBold(true);
    painter.setFont(markerFont);

    for (const auto &marker : m_tradeMarkers) {
        if (marker.tick < 0 || marker.tick > m_currentTick) {
            continue;
        }

        QPointF pt = dataToPixel(marker.tick, marker.price);
        int cx = qRound(pt.x());
        int cy = qRound(pt.y());

        if (cx < area.left() || cx > area.right() ||
            cy < area.top() || cy > area.bottom()) {
            continue;
        }

        // 标记点颜色
        QColor markColor = marker.isBuy ? QColor(255, 100, 80) : QColor(80, 200, 120);

        // 外圈
        painter.setPen(Qt::NoPen);
        painter.setBrush(markColor);
        painter.drawEllipse(QPoint(cx, cy), 6, 6);

        // 白色内圈
        painter.setBrush(QColor(30, 30, 38));
        painter.drawEllipse(QPoint(cx, cy), 4, 4);

        // B / S 文字
        QString label = marker.isBuy ? "B" : "S";
        QFontMetrics fm(markerFont);
        int textW = fm.horizontalAdvance(label);

        // 背景框
        int boxW = textW + 6;
        int boxH = fm.height() + 2;
        int boxX = cx - boxW / 2;
        int boxY = cy - 20 - boxH;

        if (boxY < 0) {
            boxY = cy + 8;
        }

        painter.setPen(Qt::NoPen);
        painter.setBrush(markColor);
        painter.drawRoundedRect(boxX, boxY, boxW, boxH, 3, 3);

        painter.setPen(Qt::white);
        painter.drawText(QRect(boxX, boxY, boxW, boxH), Qt::AlignCenter, label);
    }
}
