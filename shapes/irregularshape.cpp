#include "irregularshape.h"
#include <QPainter>
#include <QPolygon>
#include <QRect>
#include <algorithm>

// 构造函数：必须传入起点
IrregularShape::IrregularShape(const QPoint& start)
{
    addVertex(start); // 自动添加第一个点
}

// 添加顶点
void IrregularShape::addVertex(const QPoint& vertex)
{
    if (m_isClosed) return;
    m_vertices.append(vertex);
}

// 闭合图形
void IrregularShape::closeShape()
{
    if (!canClose() || m_isClosed) return;
    m_isClosed = true;
}

// 是否可闭合
bool IrregularShape::canClose() const
{
    return m_vertices.size() >= 2;
}

bool IrregularShape::isClosed() const { return m_isClosed; }

void IrregularShape::draw(QPainter* painter) const
{
    if (!painter || m_vertices.size() < 2) return;
    painter->save();
    // 设置画笔
    QPen pen(m_color, m_lineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter->setPen(pen);
    // 创建路径
    QPainterPath path;
    bool first = true;
    for (const QPoint& pt : m_vertices) {
        QPoint offsetPt = pt + m_pos;

        if (first) {
            path.moveTo(offsetPt);  // 移动到第一个点
            first = false;
        } else {
            path.lineTo(offsetPt);  // 从上一个点画线到当前点
        }
    }
    // 根据 m_isClosed 决定是否闭合路径
    if (m_isClosed) {
        path.closeSubpath();  // 自动从最后一个点画线回到第一个点
    }
    // 绘制路径
    painter->drawPath(path);
    painter->restore();
}

// 旋转90度（绕图形中心顺时针）
void IrregularShape::rotateSelectedShape()
{
    if (m_vertices.isEmpty()) return;

    // 计算中心点（所有顶点的平均值）
    QPointF center(0, 0);
    for (const QPoint& pt : m_vertices) {
        center += pt;
    }
    center /= static_cast<qreal>(m_vertices.size());

    // 顺时针旋转90°：(x, y) -> (y, -x)
    for (QPoint& pt : m_vertices) {
        QPointF offset = pt - center;
        QPointF rotated(offset.y(), -offset.x());
        pt = (rotated + center).toPoint();
    }
}
void IrregularShape::setVertices(QVector<QPoint> vertices)
{
    m_vertices = vertices;
}
// 克隆：深拷贝所有顶点和状态
AbstractShape* IrregularShape::clone() const
{
    // 遍历所有顶点，找到最左（minX）、最上（minY）坐标
    int minX = m_vertices.first().x();
    int minY = m_vertices.first().y();
    for (const QPoint& pt : m_vertices) {
        minX = qMin(minX, pt.x()); // 更新最左X
        minY = qMin(minY, pt.y()); // 更新最上Y
    }

    IrregularShape* newShape = new IrregularShape(QPoint(0, 0));

    newShape->setVertices(m_vertices);
    newShape->setColor(m_color);
    newShape->setLineWidth(m_lineWidth);
    newShape->m_isClosed = m_isClosed;

    QPoint offset(-minX, -minY);
    newShape->setPos(offset);

    return newShape;
}

// 序列化数据
ShapeData IrregularShape::data() const
{
    ShapeData data;
    data.type = ShapeData::ClickShape;
    data.color = m_color;
    data.lineWidth = m_lineWidth;
    data.pos = m_pos;
    data.vertices = m_vertices;           // 需在 ShapeData 中添加 vertices 字段
    return data;
}

bool IrregularShape::containsPoint(const QPoint& point) const
{
    if (!m_isClosed || m_vertices.size() < 3) return false;

    QPolygon poly;
    for (const QPoint& pt : m_vertices) {
        poly.append(pt + m_pos); // 考虑 m_pos 偏移
    }
    return poly.containsPoint(point, Qt::OddEvenFill);
}
