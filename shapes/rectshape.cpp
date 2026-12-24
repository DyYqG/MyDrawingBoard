#include "rectshape.h"
#include <QPainter>
#include <QLineF>
#include <QRectF>
#include <cmath>

// 构造函数：初始化方形框的左上角和右下角
RectShape::RectShape(const QPoint &topLeft, const QPoint &bottomRight)
    : m_topLeft(topLeft), m_bottomRight(bottomRight),m_isMoving(false) {}
//保证坐标为正，防止反拉出现负数
QRect RectShape::getValidRect() const
{
    // 左上角取x/y最小值，右下角取x/y最大值，保证宽高为正
    int x = qMin(m_topLeft.x(), m_bottomRight.x());
    int y = qMin(m_topLeft.y(), m_bottomRight.y());
    int width = qAbs(m_topLeft.x() - m_bottomRight.x());
    int height = qAbs(m_topLeft.y() - m_bottomRight.y());
    return QRect(x, y, width, height);
}

// 实现抽象方法：绘制方形框（含选中高亮，与LineShape的draw逻辑对齐）
void RectShape::draw(QPainter *painter) const
{
    // 获取有效矩形（处理反向拖拽）
    QRect rect = getValidRect();
    // 叠加基准位置（支持移动功能，与LineShape的pos逻辑一致）
    QRect actualRect = rect.translated(m_pos);

    //设置画笔（
    QPen pen(m_color, m_lineWidth);
    painter->setPen(pen);
    // 绘制方形框
    painter->drawRect(actualRect);
}

// 实现抽象方法：提供方形框数据
ShapeData RectShape::data() const
{
    ShapeData data;
    data.type = ShapeData::Rect;       // 类型：方形框
    data.color = m_color;              // 继承的颜色
    data.lineWidth = m_lineWidth;      // 继承的线宽
    data.pos = m_pos;                  // 继承的基准位置
    data.startPos = m_topLeft;
    data.endPos = m_bottomRight;
    return data;
}

// 是否选中方形框
bool RectShape::containsPoint(const QPoint &pos) const
{
    // 获取实际绘制的矩形
    QRect actualRect = getValidRect().translated(m_pos);
    return actualRect.contains(pos) || actualRect.adjusted(-2, -2, 2, 2).contains(pos);

}

void RectShape::rotateSelectedShape()
{
    QRect rect = getValidRect();           // 获取原始有效矩形
    QPoint center = rect.center();         // 中心点（不变）

    int halfWidth = rect.height() / 2;     // 新宽度是原高度的一半
    int halfHeight = rect.width() / 2;     // 新高度是原宽度的一半

    // 计算旋转后的 topLeft 和 bottomRight
    m_topLeft = QPoint(center.x() - halfWidth, center.y() - halfHeight);
    m_bottomRight = QPoint(center.x() + halfWidth, center.y() + halfHeight);
}
AbstractShape *RectShape::clone() const
{
    // 处理反选情况
    QRect originalValidRect = getValidRect();
    int width = originalValidRect.width();
    int height = originalValidRect.height();
    //设定新的起始坐标为(0,0)
    QPoint newTopLeft(0, 0);                  // 画布左上角为新起点
    QPoint newBottomRight(width, height);     // 基于原尺寸计算终点
    // 创建新对象
    RectShape *newEllipse = new RectShape(newTopLeft, newBottomRight);
    // 复制样式属性
    newEllipse->setColor(m_color);
    newEllipse->setLineWidth(m_lineWidth);
    // 重置位置偏移为(0,0)，确保从左上角绘制
    newEllipse->setPos(QPoint(0, 0));
    newEllipse->m_isMoving = m_isMoving;
    return newEllipse;
}

// 更新方形框终点
void RectShape::updateEndPos(const QPoint &newBottomRight)
{
    m_bottomRight = newBottomRight;
}
