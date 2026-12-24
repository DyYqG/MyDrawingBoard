#ifndef ABSTRACTSHAPE_H
#define ABSTRACTSHAPE_H
#include <QColor>
#include <QPoint>
#include <QPainter>
//存储数据结构
struct ShapeData {
    enum ShapeType { Line, Pencil, Rect, Ellipse, Select, Text, ClickShape} type; // 图形类型
    QColor color;                 // 颜色
    int lineWidth;                // 线宽
    QPoint pos;                 //移动时的偏离量
    QPoint startPos;              //开始点
    QPoint endPos;                //终止点
    QPainterPath path;            //曲线路径
    QString text;                 //文本
    QVector<QPoint> vertices;
};
/**
 * @brief The AbstractShape class 抽象图形类
 */
class AbstractShape
{
public:

    //基类构造，默认黑色，宽度2线条
    AbstractShape():m_color(Qt::black),m_lineWidth(2),m_pos(QPoint(0,0)){}
    virtual ~AbstractShape() = default;
    // 纯虚函数：绘制接口（子类必须实现）
    virtual void draw(QPainter *painter) const = 0;
    // 纯虚函数：获取图形数据（用于存储）
    virtual ShapeData data() const = 0;
    // 纯虚函数：判断鼠标点是否在图形上（用于选中）
    virtual bool containsPoint(const QPoint &pos) const = 0;
    //纯虚函数：旋转
    virtual void rotateSelectedShape()  = 0;
    //纯虚函数：复制自身
    virtual AbstractShape* clone() const = 0;
    // 共性属性的setter（供外部设置颜色、线宽）
    void setColor(const QColor &color) { m_color = color; }
    void setLineWidth(int width) { m_lineWidth = width; }
    //位置
    void setPos(const QPoint &pos) { m_pos = pos; }
    QPoint pos() const { return m_pos; }
protected:

    //图形公共特性
    QColor m_color;    // 颜色
    int m_lineWidth;   // 线宽
    QPoint m_pos;         // 图形基准位置（移动偏离量）
   // bool m_isSelected;    // 是否被选中

};

#endif // ABSTRACTSHAPE_H
