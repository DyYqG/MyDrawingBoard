#ifndef DRAWCANVAS_H
#define DRAWCANVAS_H
#include <QWidget>
#include <QList>
#include <QEvent>
#include <QMouseEvent>
#include "shapes/abstractshape.h"
#include "tool/drawtoolmanager.h"
#include "shapes/irregularshape.h"

class DrawCanvas : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief DrawCanvas
     * @param parent
     */
    explicit DrawCanvas(QWidget *parent = nullptr);
    ~DrawCanvas();
signals:
    void posColorChanged(const QColor &color);
public slots:
    /**
     * @brief onToolSelected 接收控制面板的信号：切换工具
     * @param tool 绘制工具
     */
    void onToolSelected(ToolType tool);
    /**
     * @brief onLineWidthChanged 接收控制面板的信号：调节线宽
     * @param width 线宽
     */
    void onLineWidthChanged(int width);
    //设置画刷颜色
    void onBrushColorChanged(QColor color);
    //设置缩放
    void setZoom(double zoomScale);
    // 返回当前画布
    QPixmap getCurrentCanvas() const;
    //将图片加入画布
    void addImportedImage(QPixmap pixmap);
    //还原初始视图
    void resetToInitialView();
    //旋转当前图形
    void rotateCurrentShape(int angle);
    //复制操作
    void copyShape();
    //剪贴操作
    void cutShape();
    //粘贴操作
    void pasteShape();
    //转换成正多边形
    void convertToRegularPolygon();
    //清空画布
    void clearCanvas();
protected:
    //重写鼠标点击事件
    void mousePressEvent(QMouseEvent *event) override;
    //重写鼠标移动事件
    void mouseMoveEvent(QMouseEvent *event) override;
    //重写鼠标释放事件
    void mouseReleaseEvent(QMouseEvent *event) override;
    //重写鼠标滑轮事件
    void wheelEvent(QWheelEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    //核心，重写paint事件
    void paintEvent(QPaintEvent *event) override;
private:
    //坐标缩放函数
    QPoint zoomToOriginalPoint(const QPoint &scaledPos);
    // 原始坐标到缩放后屏幕坐标
    QPoint originalToScaledPoint(const QPoint &originalPos);
    //颜料填充
    void handleFloodFill(const QPoint &seedPos);

private:
    ToolType m_currentTool;               // 当前激活的工具
    ToolType m_oldTool;                   //上一次的工具（用户状态判断）
    int m_currentLineWidth;               // 当前线宽
    QColor m_currentColor;                // 当前颜色
    QList<AbstractShape*> m_shapeList;    // 存储所有已完成的图形（抽象基类指针）
    DrawToolManager m_toolManager;        // 工具管理实例（画布持有工具）

    // 新增：选择框相关状态（Canvas内独立维护）
    ToolType m_selectTool = ToolType::None;       // 是否激活选择框工具
    //SelectShape *m_tempSelectShape = nullptr;     // 临时选择框（预览用）
    bool m_hasPixmap = false;                // 是否在移动选择框
    QPoint m_selectOffset;                        // 选择框与鼠标的偏移量
    const int m_minSelectSize = 2;                // 最小选择尺寸（避免误触）
    bool m_isCovered = false;                       //是否覆盖了
    QPoint m_selectStartPos;                        //选择起始坐标
    QPoint m_selectEndPos;                        //选择终点坐标

    //移动相关
    bool m_isMoving;                      //判断是否在移动
    AbstractShape* m_movingShape;       //移动的图形
    QPoint m_selectedOffset;        // 鼠标相对于选中图形的偏移量（防跳变）
    bool m_pendingSelectLastShape = false; //当前是否允许移动
    //缩放相关
    double m_zoomScale;        // 缩放比例（初始1.0=100%）
    QPoint m_zoomCenter;       // 缩放中心（鼠标当前位置，保证缩放不偏移）
    const double m_minScale = 0.1;  // 最小缩放比例（防止过度缩小）
    const double m_maxScale = 10.0; // 最大缩放比例（防止过度放大）
    const double m_zoomStep = 1.2;  // 每次滑轮滚动的缩放倍数（1.2=放大20%，1/1.2≈缩小17%

    //代替存储已经完成的图形项
    QPixmap m_canvasCache;    // 画布缓存（存储已完成图形的“快照”）
    bool m_cacheDirty = true; // 缓存脏标记（true=需要重新生成缓存）

    //拖拽相关
    bool m_isPanning;          // 是否处于中键拖拽平移状态
    QPoint m_panStartMousePos; // 拖拽开始时的鼠标位置（窗口坐标）
    QPoint m_panOffset;        // 画布总平移偏移量（X/Y方向偏移）
    //剪贴操作
    AbstractShape* m_lastShape; //记录最后一次操作图形
    // 不规则图形绘制状态
    bool m_isDrawingIrregular = false;       // 是否处于不规则图形绘制中
    IrregularShape* m_tempIrregularShape = nullptr; // 临时不规则图形（预览用）
    QVector<QPoint> m_currentIrregularPoints; // 当前已点击的顶点列表

};

#endif // DRAWCANVAS_H
