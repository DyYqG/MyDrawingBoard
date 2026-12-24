#ifndef IRREGULARSHAPE_H
#define IRREGULARSHAPE_H

#include "abstractshape.h"
#include <QVector>
#include <QPoint>

/**
 * @brief The IrregularShape class
 * 不规则多边形图形：支持点击添加顶点、自动闭合、填充、旋转、克隆
 */
class IrregularShape : public AbstractShape
{
public:
    // 构造函数：传入第一个顶点（起点）
    explicit IrregularShape(const QPoint& start);

    // 添加顶点（点击时调用）
    void addVertex(const QPoint& vertex);
    // 闭合图形（将终点连回起点）
    void closeShape();
    // 是否可以闭合（至少2个点）
    bool canClose() const;
    // 获取顶点列表（用于预览）
    const QVector<QPoint>& vertices() const { return m_vertices; }
    bool isClosed() const;
    // 实现基类抽象方法
    void draw(QPainter* painter) const override;
    ShapeData data() const override;
    bool containsPoint(const QPoint& point) const override;
    void rotateSelectedShape() override;
    AbstractShape* clone() const override;
    void setVertices(QVector<QPoint> vertices);
private:
    QVector<QPoint> m_vertices; // 所有顶点（按顺序）
    bool m_isClosed = false;    // 是否已闭合
};

#endif // IRREGULARSHAPE_H
