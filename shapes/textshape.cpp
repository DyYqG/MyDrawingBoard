#include "textshape.h"
#include <QPainter>
#include <QFontMetrics>

// 构造函数
TextShape::TextShape(const QPoint& startPos, const QPoint& endPos)
    : m_startPos(startPos), m_endPos(endPos)
{
    // 设置默认字体
    m_font.setFamily("Microsoft YaHei");
    m_font.setPointSize(12);

    // 初始化父类属性（假设 AbstractShape 提供 setColor 和 setLineWidth）
    setColor(Qt::black);      // 默认边框颜色
    setLineWidth(1);          // 默认线宽

    m_textColor = Qt::black;  // 默认文本颜色
}

void TextShape::setText(const QString &text)
{
    m_text = text;
}

QString TextShape::text() const
{
    return m_text;
}

void TextShape::setFont(const QFont &font)
{
    m_font = font;
}

QFont TextShape::font() const
{
    return m_font;
}


// 获取文本框矩形
QRect TextShape::textRect() const
{
    int x = qMin(m_startPos.x(), m_endPos.x());
    int y = qMin(m_startPos.y(), m_endPos.y());
    int width = qAbs(m_startPos.x() - m_endPos.x());
    int height = qAbs(m_startPos.y() - m_endPos.y());

    // 最小尺寸限制
    width = qMax(width, 50);
    height = qMax(height, 30);

    QRect baseRect(x, y, width, height);
    return baseRect.translated(m_pos); // 注意：支持移动偏移
}

// 绘制文本框
void TextShape::draw(QPainter *painter) const
{
    if (!painter) return;
    painter->save();

    // 使用继承的颜色和线宽绘制虚线边框
    QPen borderPen(m_color, m_lineWidth, Qt::DashLine);
    painter->setPen(borderPen);
    painter->setBrush(Qt::NoBrush);

    // 绘制实际位置的矩形（考虑 m_pos 偏移）
    QRect rect = textRect();
    painter->drawRect(rect);

    // 绘制文本
    if (!m_text.isEmpty())
    {
        painter->setPen(m_textColor);    // 设置文本颜色（不改变）
        painter->setFont(m_font);        // 设置文本字体（不改变）
        painter->setBrush(Qt::NoBrush);  // 无需画刷（文本绘制仅需画笔）
        // 获取字体度量工具，用于计算文本尺寸
        QFontMetrics fm(m_font);
        QRect textRect = fm.boundingRect(rect, Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_text);
        // 按“左上角对齐”绘制文本，与计算的textRect对齐方式一致
        painter->drawText(textRect, Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_text);
    }
    painter->restore();
}

// 判断点是否在文本框内（考虑边框和微小容差）
bool TextShape::containsPoint(const QPoint &point) const
{
    return textRect().contains(point);
}

// 克隆方法：深拷贝当前文本框
AbstractShape *TextShape::clone() const
{
    // 获取原文本框的有效矩形（已处理反选、宽高为负、最小尺寸限制）
    QRect originalValidRect = textRect();
    // 包含 m_pos 偏移
    QRect originalRectWithoutPos = originalValidRect.translated(-m_pos);
    // 取原文本框的宽高
    int width = originalRectWithoutPos.width();
    int height = originalRectWithoutPos.height();
    // 设定新文本框的坐标
    QPoint newTopLeft(0, 0);                  // 新起点：画布左上角
    QPoint newBottomRight(width, height);     // 新终点：基于原尺寸计算
    TextShape *newText = new TextShape(newTopLeft, newBottomRight);

    newText->setText(m_text);                 // 复制文本内容
    newText->setFont(m_font);                 // 复制字体（大小、样式）
    newText->setColor(m_color);               // 复制边框颜色
    newText->setLineWidth(m_lineWidth);       // 复制边框线宽
    newText->m_textColor = m_textColor;       // 复制文本颜色（私有成员需手动复制）
    newText->setPos(QPoint(0, 0));
    return newText;
}

// 序列化数据
ShapeData TextShape::data() const
{
    ShapeData data;
    data.type = ShapeData::Text;
    data.startPos = m_startPos;
    data.endPos = m_endPos;
    data.pos = m_pos;
    data.color = m_color;
    data.lineWidth = m_lineWidth;
    data.text = m_text;
    return data;
}

void TextShape::rotateSelectedShape()
{
    return;
}

void TextShape::updateEndPos(const QPoint &end)
{
    m_endPos = end;
}
