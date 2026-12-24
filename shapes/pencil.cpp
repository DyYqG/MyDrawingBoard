#include "pencil.h"

Pencil::Pencil(const QPoint &startPos)
{
    // 路径初始化
    m_path.moveTo(startPos);
}

void Pencil::draw(QPainter *painter) const
{
    QPen pen(m_color, m_lineWidth);
    painter->setPen(pen);
    QPainterPath translatedPath = m_path.translated(m_pos);
    painter->drawPath(translatedPath);
}

ShapeData Pencil::data() const
{
    ShapeData data;
    data.type = ShapeData::Pencil;          //类型
    data.color = m_color;                 // 颜色
    data.lineWidth = m_lineWidth;         // 线宽
    data.path = m_path;                    //曲线路径
    return data;
}

AbstractShape *Pencil::clone() const
{
    // 计算铅笔路径的边界矩形（获取所有点的最小X、最小Y，确定偏移量）
    QRectF pathRect = m_path.boundingRect(); // 自动计算路径的最小包围矩形
    int minX = static_cast<int>(pathRect.left());  // 路径最左侧X坐标
    int minY = static_cast<int>(pathRect.top());   // 路径最上侧Y坐标

    // 创建新的铅笔对象（初始点无意义，后续会复制完整路径）
    Pencil* newPencil = new Pencil(QPoint(0, 0));

    // 复制原铅笔的核心属性（路径、颜色、线宽）
    newPencil->m_path = m_path;                  // 复制完整绘制路径
    newPencil->setColor(m_color);                // 继承颜色
    newPencil->setLineWidth(m_lineWidth);        // 继承线宽

    // 计算偏移量，将路径左上角对齐到画布(0,0)
    // 偏移逻辑：原路径左边界→0，上边界→0，偏移量 = -(左边界, 上边界)
    QPoint offset(-minX, -minY);
    newPencil->setPos(offset);                   // 通过pos偏移实现位置重置

    return newPencil;
}

bool Pencil::containsPoint(const QPoint &pos) const
{
    Q_UNUSED(pos);
    return false;
}

void Pencil::rotateSelectedShape()
{
    if (m_path.isEmpty()) {
        return; // 如果路径为空，则无需操作
    }

    // 计算路径边界
    QPainterPath::Element first = m_path.elementAt(0);
    QRectF boundingRect(first.x, first.y, 0, 0);

    for (int i = 1; i < m_path.elementCount(); ++i) {
        QPainterPath::Element elem = m_path.elementAt(i);
        boundingRect = boundingRect.united(QRectF(elem.x, elem.y, 0, 0));
    }

    QPointF center = boundingRect.center();

    QPainterPath rotatedPath;
    for (int i = 0; i < m_path.elementCount(); ++i) {
        QPainterPath::Element elem = m_path.elementAt(i);
        QPointF point(elem.x, elem.y);

        // 将每个点平移到以中心为原点的位置
        point -= center;

        // 顺时针旋转 90° 的变换公式：(x, y) -> (y, -x)
        QPointF rotatedPoint(point.y(), -point.x());

        // 加回中心点，得到旋转后的绝对位置
        rotatedPoint += center;

        // 对于第一个点，移动到该点；对于后续点，连接到该点
        if (i == 0) {
            rotatedPath.moveTo(rotatedPoint);
        } else {
            rotatedPath.lineTo(rotatedPoint);
        }
    }

    // 更新原始路径
    m_path = rotatedPath;
}

void Pencil::appendPathPoint(const QPoint &pos)
{
    m_path.lineTo(pos);
}

