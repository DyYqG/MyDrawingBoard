#ifndef DRAWTOOLMANAGER_H
#define DRAWTOOLMANAGER_H
#include <QPoint>
#include "shapes/abstractshape.h"
#include "shapes/lineshape.h"
#include "shapes/pencil.h"
#include "shapes/rectshape.h"
#include "shapes/ellipseshape.h"
#include "shapes/selectshape.h"
#include "shapes/textshape.h"
// 工具类型枚举
enum class ToolType { None, Line, Pencil, Rect, Ellipse, Select, Picker, Bucket, Glass, Text, ClickShape};

class DrawToolManager
{
public:
    DrawToolManager();
    ~DrawToolManager(); // 释放临时图形
    /**
     * @brief onMousePress 鼠标点击
     * @param tool 绘制工具
     * @param pos 绘制起点坐标
     * @param color 绘制颜色
     * @param lineWidth 绘制宽度
     */
    void onMousePress(ToolType tool, const QPoint &pos, const QColor &color, int lineWidth);
    /**
     * @brief onMouseMove 鼠标移动
     * @param pos 移动时坐标
     */
    void onMouseMove(const QPoint &pos);
    //鼠标释放
    AbstractShape* onMouseRelease();

    // 获取临时图形（供画布绘制预览）
    AbstractShape* tempShape() const;

private:
    ToolType m_currentTool;
    AbstractShape *m_tempShape;
};

#endif // DRAWTOOLMANAGER_H
