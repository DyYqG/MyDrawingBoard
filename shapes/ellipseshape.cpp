#include "ellipseshape.h"
#include <QPainter>
#include <QRectF>
#include <cmath>

EllipseShape::EllipseShape(const QPoint &topLeft, const QPoint &bottomRight)
    : m_topLeft(topLeft), m_bottomRight(bottomRight), m_isMoving(false) {}

QRect EllipseShape::getValidRect() const
{
    int x = qMin(m_topLeft.x(), m_bottomRight.x());
    int y = qMin(m_topLeft.y(), m_bottomRight.y());
    int width = qAbs(m_topLeft.x() - m_bottomRight.x());
    int height = qAbs(m_topLeft.y() - m_bottomRight.y());
    return QRect(x, y, width, height);
}

void EllipseShape::draw(QPainter *painter) const
{
    QRect rect = getValidRect();
    QRect actualRect = rect.translated(m_pos);
    QPen pen(m_color, m_lineWidth);
    painter->setPen(pen);
    painter->drawEllipse(actualRect);
}

ShapeData EllipseShape::data() const
{
    ShapeData data;
    data.type = ShapeData::Ellipse;
    data.color = m_color;
    data.lineWidth = m_lineWidth;
    data.pos = m_pos;
    data.startPos = m_topLeft;
    data.endPos = m_bottomRight;
    return data;
}
bool EllipseShape::containsPoint(const QPoint &pos) const
{
    QRect actualRect = getValidRect().translated(m_pos);
    QRectF actualRectF(actualRect);

    QPainterPath originalPath;
    originalPath.addEllipse(actualRectF);

    QRectF expandedRectF = actualRectF.adjusted(-2, -2, 2, 2); // 上下左右各扩2像素（容差2像素）
    QPainterPath expandedPath;
    expandedPath.addRect(expandedRectF); // 创建扩大后的矩形路径


    QPainterPath finalPath = originalPath.united(expandedPath);

    finalPath = finalPath.simplified();
    return finalPath.contains(QPointF(pos));
}
void EllipseShape::updateEndPos(const QPoint &newBottomRight)
{
    m_bottomRight = newBottomRight;
}

void EllipseShape::rotateSelectedShape()
{
    QRect rect = getValidRect();
    int cx = rect.center().x();
    int cy = rect.center().y();

    // 旋转90°：宽高互换，重新计算 topLeft 和 bottomRight
    int halfWidth = rect.height() / 2;
    int halfHeight = rect.width() / 2;

    m_topLeft = QPoint(cx - halfWidth, cy - halfHeight);
    m_bottomRight = QPoint(cx + halfWidth, cy + halfHeight);
}

//AbstractShape *EllipseShape::clone() const
//{
//    EllipseShape *newEllipse = new EllipseShape(m_topLeft, m_bottomRight);
//    newEllipse->setColor(m_color);
//    newEllipse->setLineWidth(m_lineWidth);
//    newEllipse->setPos(m_pos);
//    newEllipse->m_isMoving = m_isMoving;
//    return newEllipse;
//}

AbstractShape *EllipseShape::clone() const
{
    // 处理反选情况
    QRect originalValidRect = getValidRect();
    // 椭圆的宽高
    int width = originalValidRect.width();
    int height = originalValidRect.height();
    //设定新椭圆的起始坐标为(0,0)
    QPoint newTopLeft(0, 0);                  // 画布左上角为新起点
    QPoint newBottomRight(width, height);     // 基于原尺寸计算终点
    // 创建新椭圆对象
    EllipseShape *newEllipse = new EllipseShape(newTopLeft, newBottomRight);
    // 复制样式属性
    newEllipse->setColor(m_color);
    newEllipse->setLineWidth(m_lineWidth);
    // 重置位置偏移为(0,0)，确保从左上角绘制
    newEllipse->setPos(QPoint(0, 0));
    newEllipse->m_isMoving = m_isMoving;
    return newEllipse;
}
