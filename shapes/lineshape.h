#ifndef LINESHAPE_H
#define LINESHAPE_H
#include "abstractshape.h"
/**
 * @brief The LineShape class 直线图形
 */
class LineShape : public AbstractShape
{
public:
    LineShape(const QPoint &start, const QPoint &end);

    //实现绘制方法
    void draw(QPainter *painter) const override;
    //实现提供存储接口
    ShapeData data() const override;
    //实现是否选中
    bool containsPoint(const QPoint &pos)const override;
    //旋转
    void rotateSelectedShape() override;

    AbstractShape* clone() const override;
    // 提供方法：更新直线终点（用于拖拽预览）
    void updateEndPos(const QPoint &end);
    //辅助函数，计算距离
    qreal calculateDistanceToLine(const QLineF& line, const QPointF& point) const;
private:
    QPoint m_startPos;
    QPoint m_endPos;
};

#endif // LINESHAPE_H
