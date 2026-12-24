#include "lineshape.h"
#include <QLineF>
#include <QtMath>
LineShape::LineShape(const QPoint &start, const QPoint &end)
    : m_startPos(start), m_endPos(end) {}

void LineShape::draw(QPainter *painter) const
{
    QPen pen(m_color, m_lineWidth); // 用基类的颜色、线宽
    painter->setPen(pen);
    painter->drawLine(m_startPos + m_pos, m_endPos + m_pos); // 画直线
}

ShapeData LineShape::data() const
{
    ShapeData data;
    data.type = ShapeData::Line;          //类型
    data.color = m_color;                 // 颜色
    data.lineWidth = m_lineWidth;         // 线宽
    data.startPos = m_startPos;           //开始点
    data.endPos = m_endPos;               //终点
    data.pos = m_pos;
    return data;
}

bool LineShape::containsPoint(const QPoint &pos) const
{
    QPoint actualStart = m_pos + m_startPos;
    QPoint actualEnd = m_pos + m_endPos;
    QLineF line(actualStart, actualEnd);

    qreal distance = calculateDistanceToLine(line,pos);
    return distance < 5; // 阈值5像素，可调整
}

void LineShape::rotateSelectedShape()
{

    QPointF center(
        (m_startPos.x() + m_endPos.x()) / 2.0,
        (m_startPos.y() + m_endPos.y()) / 2.0
    );


    QPointF startOffset = m_startPos - center;
    QPointF endOffset = m_endPos - center;

    // 顺时针旋转 90° 的变换矩阵：
    QPointF rotatedStartOffset(startOffset.y(), -startOffset.x());
    QPointF rotatedEndOffset(endOffset.y(), -endOffset.x());

    // 重新加回中心点，得到旋转后的绝对位置
    m_startPos = rotatedStartOffset.toPoint() + center.toPoint();
    m_endPos = rotatedEndOffset.toPoint() + center.toPoint();
}

AbstractShape *LineShape::clone() const
{
    // 计算原线条的边界矩形处理所有绘制方向
    int minX = qMin(m_startPos.x(), m_endPos.x());
    int minY = qMin(m_startPos.y(), m_endPos.y());
    // 计算原线条相对于矩形左上角的偏移保持线条方向
    QPoint startOffset = m_startPos - QPoint(minX, minY);
    QPoint endOffset = m_endPos - QPoint(minX, minY);
    // 新线条以(0,0)为基准，保持相对位置关系
    QPoint newStart = startOffset;  // 相对于左上角的偏移作为新起点
    QPoint newEnd = endOffset;      // 相对于左上角的偏移作为新终点
    // 创建新线条并设置属性
    LineShape *newLine = new LineShape(newStart, newEnd);
    newLine->setColor(m_color);
    newLine->setLineWidth(m_lineWidth);
    newLine->setPos(QPoint(0, 0));  // 固定在画布左上角
    return newLine;
}

void LineShape::updateEndPos(const QPoint &end)
{
    m_endPos = end;
}

qreal LineShape::calculateDistanceToLine(const QLineF& line, const QPointF& point) const
{
    qreal A = line.p2().y() - line.p1().y();
    qreal B = line.p1().x() - line.p2().x();
    qreal C = line.p2().x() * line.p1().y() - line.p1().x() * line.p2().y();
    return qAbs(A * point.x() + B * point.y() + C) / qSqrt(A * A + B * B);
}
