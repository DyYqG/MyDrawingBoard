#ifndef TEXTSHAPE_H
#define TEXTSHAPE_H
#include "abstractshape.h"
#include <QString>
#include <QFont>
#include <QRect>

class TextShape : public AbstractShape
{
public:
    // 构造函数：接收文本框对角坐标（startPos=左上角，endPos=右下角）
    TextShape(const QPoint& startPos, const QPoint& endPos);

    // 核心功能：设置/获取文本
    void setText(const QString& text);
    QString text() const;

    // 设置/获取字体（支持自定义大小、样式）
    void setFont(const QFont& font);
    QFont font() const;

    // 绘制文本框（边框+文本）
    void draw(QPainter* painter) const override;

    // 检测点是否在文本框内（用于双击编辑判断）
    bool containsPoint(const QPoint& point) const override;
    //克隆
    AbstractShape* clone() const override;
    // 获取文本框实际矩形（规范化，确保宽高为正）
    QRect textRect() const;

    // 数据封装（适配现有 data() 接口）
    ShapeData data() const override;
    void rotateSelectedShape() override;
    //更新endpos
    void updateEndPos(const QPoint &end);
private:
    QPoint m_startPos;   // 文本框左上角坐标
    QPoint m_endPos;     // 文本框右下角坐标
    QString m_text;      // 文本内容（默认空，双击后编辑）
    QFont m_font;        // 文本字体（默认 12号微软雅黑）
    QColor m_textColor;  // 文本颜色（默认黑色，继承自父类 m_color）
};

#endif // TEXTSHAPE_H
