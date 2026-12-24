#ifndef PENCIL_H
#define PENCIL_H
#include "abstractshape.h"
#include <QPainterPath>
/**
 * @brief The Pencil class 铅笔类
 */
class Pencil : public AbstractShape
{
public:
    explicit Pencil(const QPoint &startPos);

    //实现绘制方法
    void draw(QPainter *painter) const override;
    //实现提供存储接口
    ShapeData data() const override;
    AbstractShape* clone() const override;
    //实现是否选中
    bool containsPoint(const QPoint &pos)const override;
    //旋转
    void rotateSelectedShape() override;
    // 追加路径点（鼠标移动时调用，持续扩展路径）
    void appendPathPoint(const QPoint &pos);

private:
    QPainterPath m_path;
};
#endif // PENCIL_H
