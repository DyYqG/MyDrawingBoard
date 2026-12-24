#ifndef SELECTSHAPE_H
#define SELECTSHAPE_H
#include "abstractshape.h"

class SelectShape : public AbstractShape
{
public:
    // 构造函数：预览阶段（仅虚线框，无Pixmap）
    SelectShape(const QPoint &start, const QPoint &end);
    // 构造函数：最终阶段（含Pixmap内容，支持移动）
    SelectShape(const QPixmap &content, const QPoint &pos);

    // 实现绘制：预览画虚线，最终画Pixmap
    void draw(QPainter *painter) const override;
    // 实现数据存储
    ShapeData data() const override;
    // 实现选中判断
    bool containsPoint(const QPoint &pos) const override;
    //旋转
    void rotateSelectedShape() override;
    AbstractShape* clone() const override;
    // 预览阶段：更新终点（与RectShape的updateEndPos一致）
    void updateEndPos(const QPoint &newEnd) { m_bottomRight = newEnd; }
    // 获取有效选择框（处理反向拖拽，与RectShape一致）
    QRect getValidRect() const;
    // 判断是否为预览状态（无Pixmap）
    bool isPreview() const { return m_content.isNull(); }
    void setTopLeft(QPoint pos);
    void setBottomRight(QPoint pos);

private:
    // 预览阶段：与RectShape一致的坐标
    QPoint m_topLeft;     // 选择框左上角
    QPoint m_bottomRight; // 选择框右下角
    // 最终阶段：Pixmap内容（移动用）
    QPixmap m_content;    // 选择框内的图像内容
};

#endif // SELECTSHAPE_H
