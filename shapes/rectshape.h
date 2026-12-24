#ifndef RECTSHAPE_H
#define RECTSHAPE_H
#include "abstractshape.h"
/**
 * @brief The RectShape class 方形框图形
 */
class RectShape: public AbstractShape
{
public:
    RectShape(const QPoint &start, const QPoint &end);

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

private:
    QRect getValidRect() const;

private:
    QPoint m_topLeft;     // 方形框左上角原始坐标
    QPoint m_bottomRight; // 方形框右下角原始坐标
    bool m_isMoving;
};


#endif // RECTSHAPE_H
