#include "selectshape.h"
#include <QPainter>
#include <QDebug>
// 预览阶段构造（虚线框）
SelectShape::SelectShape(const QPoint &start, const QPoint &end)
    : m_topLeft(start), m_bottomRight(end){}

// Pixmap模式构造
SelectShape::SelectShape(const QPixmap &content, const QPoint &pos)
    : m_content(content)
{
    // 给父类m_pos赋值（最终模式：基准位置设为Pixmap左上角）
    this->m_pos = pos;
    // 同步预览框坐标（避免预览逻辑异常，与Pixmap范围一致）
    m_topLeft = pos;
    m_bottomRight = pos + QPoint(content.width(), content.height());
}
// 处理反向拖拽（与RectShape的getValidRect完全一致）
QRect SelectShape::getValidRect() const
{
    int x = qMin(m_topLeft.x(), m_bottomRight.x());
    int y = qMin(m_topLeft.y(), m_bottomRight.y());
    int width = qAbs(m_topLeft.x() - m_bottomRight.x());
    int height = qAbs(m_topLeft.y() - m_bottomRight.y());
    return QRect(x, y, width, height);
}

void SelectShape::setTopLeft(QPoint pos)
{
    m_topLeft = pos;
}

void SelectShape::setBottomRight(QPoint pos)
{
    m_bottomRight = pos;
}


// 绘制逻辑：预览虚线框，最终Pixmap（核心差异点）
void SelectShape::draw(QPainter *painter) const
{
    if (isPreview())
    {  //
        // 预览阶段：画蓝色虚线框（区别于RectShape的实线）
        QRect rect = getValidRect();
        QRect actualRect = rect.translated(m_pos); // 兼容移动基准位置

        QPen pen(Qt::blue, 1, Qt::DashLine);       // 虚线样式
        pen.setDashPattern({5, 3});                // 虚线间隔：5px实线+3px空白
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);            // 无填充（仅框）
        painter->drawRect(actualRect);
    } else
    {
        // 最终阶段：画选择框内的Pixmap内容（支持移动）
        painter->drawPixmap(m_pos, m_content);
    }
}

// 数据存储
ShapeData SelectShape::data() const
{
    ShapeData data;
    data.type = ShapeData::Select; // 新增：SelectRect类型（需在ShapeData枚举中添加）
    data.color = Qt::transparent;     // 透明色（无实际画笔颜色）
    data.lineWidth = 1;
    data.pos = m_pos;

    if (isPreview())
    {
        // 预览阶段：存储起点终点（与RectShape一致）
        data.startPos = m_topLeft;
        data.endPos = m_bottomRight;
    } else
    {
        // 最终阶段：存储Pixmap尺寸和位置
        data.startPos = QPoint(m_content.width(), m_content.height()); // 宽高
        data.endPos = m_pos;                                           // 基准位置
    }
    return data;
}
//是否选中
bool SelectShape::containsPoint(const QPoint &pos) const
{
    if (isPreview())
    {
        // 预览模式：判断点击是否在选择框内（含2px宽松容错，与RectShape一致）
        QRect validRect = getValidRect();
        QRect actualRect = validRect.translated(m_pos); // 叠加基准位置（关键！）
        // 宽松选中：点击在框内或边缘外2px内
        return actualRect.contains(pos) || actualRect.adjusted(-2, -2, 2, 2).contains(pos);
    } else
    {
        // 最终模式：判断点击是否在Pixmap内（原有逻辑保留）
        qDebug()<<"选正了pixmap";
        if (m_content.isNull()) return false;
        QRect contentRect(m_pos, m_content.size());
        return contentRect.contains(pos) || contentRect.adjusted(-2, -2, 2, 2).contains(pos);
    }
}

void SelectShape::rotateSelectedShape()
{
    if (m_content.isNull()) return; // 如果没有内容，直接返回

    // 计算旋转前的中心点
    QPoint center = m_pos + QPoint(m_content.width() / 2, m_content.height() / 2);

    // 创建一个 QTransform 对象并设置旋转角度为 90 度
    QTransform transform;
    transform.rotate(90);

    // 执行旋转操作
    QPixmap rotatedPixmap = m_content.transformed(transform);

    // 更新 m_content
    m_content = rotatedPixmap;

    // 根据旋转后的 Pixmap 尺寸重新计算 m_pos，使旋转中心保持不变
    m_pos = center - QPoint(m_content.width() / 2, m_content.height() / 2);
}

//AbstractShape *SelectShape::clone() const
//{

//    SelectShape *newSelect = new SelectShape(m_content, this->pos());
//    // 复制其他必要的属性
//    newSelect->setColor(m_color);
//    newSelect->setLineWidth(m_lineWidth);
//    newSelect->setPos(m_pos);
//    return newSelect;

//}
AbstractShape *SelectShape::clone() const
{
    // 处理反选情况
    QRect originalValidRect = getValidRect();
    int width = originalValidRect.width();
    int height = originalValidRect.height();
    //设定新的起始坐标为(0,0)
    QPoint newTopLeft(0, 0);                  // 画布左上角为新起点
    QPoint newBottomRight(width, height);     // 基于原尺寸计算终点
    // 创建新对象
    SelectShape *newEllipse = new SelectShape(m_content, this->pos());
    // 复制样式属性
    newEllipse->setTopLeft(newTopLeft);
    newEllipse->setBottomRight(newBottomRight);

    newEllipse->setColor(m_color);
    newEllipse->setLineWidth(m_lineWidth);
    // 重置位置偏移为(0,0)，确保从左上角绘制
    newEllipse->setPos(QPoint(0, 0));
    return newEllipse;
}
