#ifndef ELLIPSESHAPE_H
#define ELLIPSESHAPE_H
#include "abstractshape.h"

/**
 * @brief The EllipseShape class 椭圆/圆形图形（仿照RectShape结构）
 */
class EllipseShape : public AbstractShape
{
public:
    EllipseShape(const QPoint &topLeft, const QPoint &bottomRight);
    void draw(QPainter *painter) const override;
    ShapeData data() const override;
    bool containsPoint(const QPoint &pos) const override;
    void updateEndPos(const QPoint &newBottomRight);
    void rotateSelectedShape() override;
    AbstractShape* clone() const override;
private:
    // 辅助函数：获取有效椭圆矩形
    QRect getValidRect() const;

private:
    QPoint m_topLeft;
    QPoint m_bottomRight;
    bool m_isMoving;
};

#endif // ELLIPSESHAPE_H
