#include "drawcanvas.h"
#include <QDebug>
#include <QStack>
#include <QCoreApplication>
#include <QInputDialog>
#include <math.h>
DrawCanvas::DrawCanvas(QWidget *parent)
    : QWidget(parent),
      m_currentTool(ToolType::Pencil),
      m_oldTool(ToolType::Pencil),
      m_currentLineWidth(2),
      m_currentColor(Qt::black),
      m_hasPixmap(false),       // 初始化选择框移动状态
      m_minSelectSize(2),            // 初始化最小选择尺寸（避免误触）
      m_isMoving(false),
      m_movingShape(nullptr),
      m_selectedOffset(),
      m_zoomScale(1.0),
      m_minScale(0.1),               // 初始化最小缩放比例
      m_maxScale(10.0),               // 初始化最大缩放比例
      m_zoomStep(1.2),                  // 初始化缩放步长
      m_isPanning(false),
      m_panStartMousePos(QPoint()),
      m_panOffset(QPoint())
{
    // 背景设置
    QPalette palette;
    palette.setColor(QPalette::Window, Qt::white);
    this->setPalette(palette);
    this->setAutoFillBackground(true);
    //设置充满布局
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // 初始化画布缓存
    QSize canvasSize = size().isEmpty() ? QSize(800, 600) : size();  // 默认800x600，防止size()为0
    m_canvasCache = QPixmap(canvasSize);
    m_canvasCache.fill(Qt::white);  // 填充白色，确保是有效绘图设备
}

DrawCanvas::~DrawCanvas()
{
    // 释放所有已完成的图形
    qDeleteAll(m_shapeList);
}
// 计算两点距离（用于判断是否接近起点）
static int distanceBetweenPoints(const QPoint& p1, const QPoint& p2)
{
    int dx = p1.x() - p2.x();
    int dy = p1.y() - p2.y();
    return sqrt(dx*dx + dy*dy);
}
//接收工具改变
void DrawCanvas::onToolSelected(ToolType tool)
{
    m_oldTool = m_currentTool;
    m_currentTool = tool;
    this->setCursor(Qt::ArrowCursor);
    m_pendingSelectLastShape = false;
    //切换工具后，放弃不规则图形的绘制
    if (tool != ToolType::ClickShape && m_isDrawingIrregular) {
        // 放弃当前未完成的不规则图形
        delete m_tempIrregularShape;
        m_tempIrregularShape = nullptr;
        m_isDrawingIrregular = false;
        qDebug() << "警告,切换工具，放弃未完成的不规则图形";
    }
    // 激活/取消选择框工具：清空临时状态
    if(tool == ToolType::Glass)
    {
        this->setCursor(Qt::SizeAllCursor);
    }
    if(tool == ToolType::Picker)
    {
        this->setCursor(Qt::CrossCursor);
    }
    if (tool == ToolType::Select)
    {
        m_selectTool = ToolType::Select;
    } else
    {
        m_selectTool = ToolType::None;
        m_hasPixmap = false;
    }
}
//接受线条宽度改变
void DrawCanvas::onLineWidthChanged(int width) {
    m_currentLineWidth = width;
}
//改变画刷颜色
void DrawCanvas::onBrushColorChanged(QColor color)
{
    m_currentColor = color;
}
//设置缩放比例
void DrawCanvas::setZoom(double zoomScale)
{
    m_zoomScale = zoomScale;
    update();
}
// 返回当前更新缓存画布的函数
QPixmap DrawCanvas::getCurrentCanvas() const
{
    // 缓存尺寸
    QPixmap canvasCache(this->width(), this->height());
    canvasCache.fill(Qt::white); // 清空背景
    // QPainter 绘制所有图形
    QPainter painter(&canvasCache);
    for (auto *shape : m_shapeList)
    {
        shape->draw(&painter);
    }

    return canvasCache;
}
//生成一个pixmap
void DrawCanvas::addImportedImage(QPixmap pixmap)
{
    QSize canvasSize = this->size().isEmpty() ? QSize(800, 600) : this->size();
    int startX = (canvasSize.width() - pixmap.width()) / 2;
    int startY = (canvasSize.height() - pixmap.height()) / 2;
    QPoint imageStartPos(startX, startY);
    SelectShape *imageShape = new SelectShape(pixmap, imageStartPos);
    // 设置透明边框（避免图片周围显示多余线条）
    imageShape->setColor(Qt::transparent);
    imageShape->setLineWidth(0);
    m_shapeList.append(imageShape);
    m_pendingSelectLastShape = true;
    update(); // 重绘画布，显示导入的图片
    m_canvasCache = getCurrentCanvas();
}
//重置为原始缩放
void DrawCanvas::resetToInitialView()
{
    // 重置缩放相关参数
    m_zoomScale = 1.0;       // 缩放比例重置为1.0（无缩放）
    m_zoomCenter = QPoint(); // 缩放中心重置为空
    //重置平移相关参数
    if (m_isPanning) {
        m_isPanning = false;
        this->setCursor(Qt::ArrowCursor);
    }
    m_panOffset = QPoint();  // 平移偏移量重置为(0,0)

    //更新画布缓存
    m_canvasCache = getCurrentCanvas();
    update();

    qDebug() << "已还原初始视图：缩放=1.0，无平移";
}
//旋转
void DrawCanvas::rotateCurrentShape(int angle)
{
    Q_UNUSED(angle)
    if(m_shapeList.isEmpty()){ return; }
    AbstractShape *lastShape = m_shapeList.last();
    lastShape->rotateSelectedShape();
    update();
}
//复制
void DrawCanvas::copyShape()
{
    qDebug() << "进入复制功能";

    if(!m_shapeList.isEmpty())
    {
        m_lastShape = m_shapeList.last()->clone();
        qDebug() << "复制成功 - 复制了列表中最后一个形状，地址:" << m_lastShape;
    }
    else
    {
        qDebug() << "复制失败 - 形状列表为空，没有可复制的内容";
    }
}

//剪贴
void DrawCanvas::cutShape()
{
    qDebug() << "进入剪切功能";

    if(!m_shapeList.isEmpty())
    {
        // 记录要剪切的形状信息
        AbstractShape* lastShape = m_shapeList.last();
        qDebug() << "准备剪切形状 - 地址:" << lastShape;

        m_lastShape = lastShape->clone();
        m_shapeList.pop_back();
        update();

        qDebug() << "剪切成功 - 已克隆并移除最后一个形状，当前列表大小:" << m_shapeList.size();
    }
    else
    {
        qDebug() << "剪切失败 - 形状列表为空，没有可剪切的内容";
    }
}

//粘贴
void DrawCanvas::pasteShape()
{
    qDebug() << "进入粘贴功能";

    if(m_lastShape)
    {
        qDebug() << "准备粘贴形状 - 源形状地址:" << m_lastShape;
        //深拷贝一份
        AbstractShape *pastedShape = m_lastShape->clone();
        m_shapeList.append(pastedShape);
        m_pendingSelectLastShape = true;
        update();

        qDebug() << "粘贴成功 - 新形状地址:" << pastedShape
                 << "，调整后:" << pastedShape->pos()
                 << "，当前列表大小:" << m_shapeList.size();
    }
    else
    {
        qDebug() << "粘贴失败 - 没有可粘贴的形状（m_lastShape为空）";
    }
}

//鼠标点击
void DrawCanvas::mousePressEvent(QMouseEvent *event)
{
    QPoint originalPos = zoomToOriginalPoint(event->pos());
    //鼠标+ctrl显现拖拽
    if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::ControlModifier))
    {
        m_isPanning = true;                          // 标记为拖拽中
        m_panStartMousePos = event->pos();           // 记录开始拖拽时的鼠标屏幕坐标
        this->setCursor(Qt::ClosedHandCursor);       // 鼠标样式改为“闭合手型”，提示拖拽
        qDebug() << "ctrl+鼠标左键拖拽开始：初始鼠标位置" << m_panStartMousePos;
        QWidget::mousePressEvent(event);
        return;
    }
    //放大镜点击
    if(event->button() == Qt::LeftButton && m_currentTool == ToolType::Glass)
    {
        // 构造滚轮事件：delta=120（对应滚轮前进一格，Qt默认增量），缩放中心为点击位置
        QWheelEvent wheelEvent(
            event->pos(),          // 事件位置（缩放中心）
            120,                   // 滚轮增量（正=前进=放大）
            Qt::NoButton,          // 无实际按键
            Qt::NoModifier         // 无修饰键
        );
        // 发送事件到当前画布，复用wheelEvent缩放逻辑
        QCoreApplication::sendEvent(this, &wheelEvent);
        event->accept(); // 拦截左键事件，避免冲突
        QWidget::mousePressEvent(event);
        return;
    }
    if(event->button() == Qt::RightButton && m_currentTool == ToolType::Glass)
    {
        // 构造滚轮事件：delta=-120（对应滚轮后退一格）
        QWheelEvent wheelEvent(
            event->pos(),          // 缩放中心为右键点击位置
            -120,                  // 负增量=后退=缩小
            Qt::NoButton,
            Qt::NoModifier
        );
        QCoreApplication::sendEvent(this, &wheelEvent);
        event->accept(); // 拦截右键事件
        QWidget::mousePressEvent(event);
        return;
    }

    //获取点击点的颜色，取色器
    if (event->button() == Qt::LeftButton && m_currentTool == ToolType::Picker)
    {
        // 坐标转换
        QPoint originalPos = zoomToOriginalPoint(event->pos());
        m_canvasCache = getCurrentCanvas();
        this->setCursor(Qt::CrossCursor);
        QColor posColor;
        if (m_canvasCache.rect().contains(originalPos)) {
            posColor = m_canvasCache.toImage().pixelColor(originalPos);
        } else {
            posColor = Qt::transparent;
        }
        emit posColorChanged(posColor);
        QWidget::mousePressEvent(event);
        return;
    }
    //填充颜色
    if (event->button() == Qt::LeftButton && m_currentTool == ToolType::Bucket)
    {
        QPoint pos = zoomToOriginalPoint(event->pos()); // 转换为原始画布坐标
        qDebug()<<"正在填充";
        //调用填充方法
        handleFloodFill(pos);
        event->accept();
        QWidget::mousePressEvent(event);
        return;
    }
    // 仅处理不规则图形工具
    if (event->button() == Qt::LeftButton && m_currentTool == ToolType::ClickShape)
    {
        if(!m_shapeList.isEmpty()&& m_pendingSelectLastShape)
        {
            qDebug()<<"进入";
            if((*m_shapeList.rbegin())->containsPoint(originalPos))
            {
                m_movingShape = *m_shapeList.rbegin();

                if(m_movingShape)
                {
                    m_isMoving = true;
                    //此时记录一下鼠标点的坐标
                    m_selectedOffset = originalPos - m_movingShape->pos();
                    update();
                    return;
                }
            }
        }
        // 1. 首次点击：初始化不规则图形绘制状态
        if (!m_isDrawingIrregular)
        {
            // 重置绘制相关变量
            m_isDrawingIrregular = true;
            m_tempIrregularShape = nullptr;

            // 创建首个顶点（起点），初始化临时图形
            m_tempIrregularShape = new IrregularShape(originalPos);
            // 应用当前画笔样式（颜色、线宽）
            m_tempIrregularShape->setColor(m_currentColor);
            m_tempIrregularShape->setLineWidth(m_currentLineWidth);

            qDebug() << "[不规则图形] 初始化起点：" << originalPos;
            update(); // 刷新画布显示起点
            return;
        }

        // 2. 非首次点击：判断是否满足闭合条件
        if (m_tempIrregularShape && !m_tempIrregularShape->isClosed())
        {
            // 获取起点（第一个顶点）
            QPoint startPoint = m_tempIrregularShape->vertices().first();
            // 计算当前点击位置与起点的距离
            const int CLOSE_THRESHOLD = 15; // 闭合触发阈值
            int distance = distanceBetweenPoints(originalPos, startPoint);

            // 2.1 点击起点附近：闭合图形并保存
            if (distance <= CLOSE_THRESHOLD && m_tempIrregularShape->canClose())
            {
                m_tempIrregularShape->closeShape(); // 连接终点到起点
                m_shapeList.append(m_tempIrregularShape); // 加入正式图形列表
                qDebug() << "[不规则图形] 已闭合，顶点数：" << m_tempIrregularShape->vertices().size();
                // 重置绘制状态（准备下次绘制）
                m_pendingSelectLastShape = true;
                m_tempIrregularShape = nullptr;
                m_isDrawingIrregular = false;
            }
            // 2.2 点击其他位置：添加新顶点
            else
            {
                m_tempIrregularShape->addVertex(originalPos);   // 添加固定顶点
                qDebug() << "[不规则图形] 添加顶点：" << originalPos
                         << "，当前顶点数：" << m_tempIrregularShape->vertices().size();
            }

            update(); // 刷新画布显示最新连线
            return;
        }
        QWidget::mousePressEvent(event);
        return;
    }
    //判断是否点击了上一次新创建的图形
    if (event->button() == Qt::LeftButton )
    {
        if(!m_shapeList.isEmpty() && m_pendingSelectLastShape)
        {
            if((*m_shapeList.rbegin())->containsPoint(originalPos))
            {
                m_movingShape = *m_shapeList.rbegin();

                if(m_movingShape)
                {
                    m_isMoving = true;
                    //此时记录一下鼠标点的坐标
                    m_selectedOffset = originalPos - m_movingShape->pos();
                    update();
                    return;
                }
            }
        }

        if(m_currentTool != ToolType::None)
        {
            //交给工具层进行具体处理
            m_toolManager.onMousePress(m_currentTool,originalPos,m_currentColor,m_currentLineWidth);
        }
        QWidget::mousePressEvent(event);
        return;
    }
    m_pendingSelectLastShape = false;
}
//鼠标移动
void DrawCanvas::mouseMoveEvent(QMouseEvent *event)
{
    QPoint originalPos = zoomToOriginalPoint(event->pos());
    //鼠标拖动
    if (m_isPanning)
    {
        // 计算鼠标移动的偏移量（当前位置 - 开始位置）
        QPoint mouseDelta = event->pos() - m_panStartMousePos;
        // 更新画布总平移偏移量（累加鼠标偏移，实现连续拖拽）
        m_panOffset += mouseDelta;
        // 更新拖拽开始位置
        m_panStartMousePos = event->pos();
        update();
        qDebug() << "中键拖拽中：当前平移偏移量" << m_panOffset;
        return;
    }
    //选择框移动
    if(m_selectTool == ToolType::Select && m_isMoving && !m_isCovered)
    {
        //生成背景色矩形框覆盖
        int selectWidth = qAbs(m_selectStartPos.x() - m_selectEndPos.x());
        int selectHeight = qAbs(m_selectStartPos.y() - m_selectEndPos.y());
        QPixmap whitePixmap(selectWidth, selectHeight);
        whitePixmap.fill(Qt::white); // 填充为白色，实现覆盖效果
        int minX = qMin(m_selectStartPos.x(), m_selectEndPos.x());
        int minY = qMin(m_selectStartPos.y(), m_selectEndPos.y());
        QPoint coverPos(minX, minY); // 覆盖图形的起点 = 选择框左上角
        SelectShape *coverShape = new SelectShape(whitePixmap, coverPos);
        // 设置透明边框（避免覆盖时显示多余线条）
        coverShape->setColor(Qt::transparent);
        coverShape->setLineWidth(0);
        //将覆盖矩形加入绘制列表
        if (!m_shapeList.isEmpty())
        {
            int targetIndex = m_shapeList.length() - 1;
            m_shapeList.insert(targetIndex, coverShape);
        } else
        {
            // 若列表为空,直接插入末尾
            m_shapeList.append(coverShape);
        }
        update(); // 重绘后，白色 Pixmap 会遮挡下方图形
        m_isCovered = true;
    }
    if (m_isMoving && m_movingShape)
    {
        //更新坐标为：移动坐标 - 开始时点击坐标
        QPoint newPos = originalPos - m_selectedOffset;
        m_movingShape->setPos(newPos);
        update(); // 触发重绘，显示移动后的位置
        return;
    }
    //核心：移动绘制入口
    if (event->buttons() & Qt::LeftButton)
    {
        //交给工具层绘制
        m_toolManager.onMouseMove(originalPos);
        update(); // 触发paintEvent，绘制临时预览
    }
    QWidget::mouseMoveEvent(event);
}
//鼠标释放
void DrawCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    //处理拖拽
    if (event->button() == Qt::LeftButton && m_isPanning) {
        m_isPanning = false;                          // 取消拖拽标记
        this->setCursor(Qt::ArrowCursor);             // 鼠标样式恢复为默认箭头
        return;
    }
    //处理选择框
    if (m_selectTool == ToolType::Select && event->button() == Qt::LeftButton)
    {
        qDebug()<<"进入选择框鼠标释放";
        if (m_isMoving)
        {
            m_isMoving = false;
            QWidget::mouseReleaseEvent(event);
            return; // 直接返回，跳过创建逻辑
        } else
        {
            //创建pixmap来读取矩形内画布的内容
            qDebug()<<"创建pixmap";
            m_canvasCache = getCurrentCanvas();
            AbstractShape *tempLine  = m_toolManager.onMouseRelease();
            SelectShape *selectShape = dynamic_cast<SelectShape*>(tempLine);

            m_selectStartPos = selectShape->data().startPos;
            m_selectEndPos = selectShape->data().endPos;

            int selectWidth = qAbs(m_selectStartPos.x() - m_selectEndPos.x()); // 取绝对值，避免负宽
            int selectHeight = qAbs(m_selectStartPos.y() - m_selectEndPos.y()); // 取绝对值，避免负高
            int minX = qMin(m_selectStartPos.x(), m_selectEndPos.x()); // 取左边界（反选时自动交换）
            int minY = qMin(m_selectStartPos.y(), m_selectEndPos.y()); // 取上边界（反选时自动交换）
            QRect selectRect(minX, minY, selectWidth, selectHeight); // 生成有效矩形（宽高必为正）
            //防止选择框过小
            const int MIN_SELECT_SIZE = 5; // 最小选择尺寸
            if (selectWidth < MIN_SELECT_SIZE || selectHeight < MIN_SELECT_SIZE) {
                qDebug() << "点击过短，跳过创建（尺寸：" << selectWidth << "x" << selectHeight << "）";
                delete tempLine; // 释放临时图形
                m_isCovered = false;
                QWidget::mouseReleaseEvent(event);
                return;
            }
            //获取pixmap为当前矩形内容
            //QRect selectRect(m_selectStartPos, m_selectEndPos);
            QPixmap selectContent = m_canvasCache.copy(selectRect);
            SelectShape *finalSelectShape = new SelectShape(selectContent, selectRect.topLeft());

            m_shapeList.append(finalSelectShape); // 存储最终图形
            update();

            m_pendingSelectLastShape = true;

            QWidget::mouseReleaseEvent(event);
            delete tempLine;
            //每有一个新的pixmap就要将覆盖位置为false
            m_isCovered = false;
            return;
        }
    }
    //取消移动状态
    if (event->button() == Qt::LeftButton && m_isMoving)
    {
        m_isMoving = false;
    }
    if(m_currentTool == ToolType::ClickShape){ return; }
    //释放时处理文本框
    if(m_currentTool == ToolType::Text && event->button() == Qt::LeftButton)
    {
        AbstractShape *finishedShape = m_toolManager.onMouseRelease();
        if (finishedShape)
        {
            m_shapeList.append(finishedShape); // 存储最终图形
            update();
            TextShape* textShape = dynamic_cast<TextShape*>(finishedShape);
            // 调用系统输入框让用户编辑文本（支持换行）
            QString newText = QInputDialog::getMultiLineText(
                this, "编辑文本", "输入文本内容：",
                textShape->text() // 默认显示原有文本
            );
            // 若用户未取消，更新文本并刷新
            if (!newText.isNull())
            {
                textShape->setText(newText);
                update();
            }
            textShape->setColor(Qt::white);
            m_pendingSelectLastShape = true;
            return;
        }
    }
    //核心：处理一般情况下的释放
    if (event->button() == Qt::LeftButton)
    {
        AbstractShape *finishedShape = m_toolManager.onMouseRelease();
        if (finishedShape)
        {
            m_shapeList.append(finishedShape); // 存储最终图形
            update();
            m_pendingSelectLastShape = true;
        }
    }
    QWidget::mouseReleaseEvent(event);
}
//滚轮事件
void DrawCanvas::wheelEvent(QWheelEvent *event)
{
    // 记录缩放中心
    m_zoomCenter = event->pos();
    // 根据滑轮方向计算新缩放比例
    double newScale = m_zoomScale;
    if (event->delta() > 0)
    {
        newScale *= m_zoomStep;
    } else
    {
        newScale /= m_zoomStep;
    }
    // 限制缩放范围,防止过度缩放
    newScale = qBound(m_minScale, newScale, m_maxScale);
    // 更新缩放比例并触发重绘
    if (qFuzzyCompare(newScale, m_zoomScale))
    {
        return; // 缩放比例无变化，跳过重绘
    }
    m_zoomScale = newScale;
    update();
    // 阻止事件传递（避免窗口滚动等默认行为）
    event->accept();
}
//双击文本框
void DrawCanvas::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;
    QPoint originalPos = zoomToOriginalPoint(event->pos());
    // 如果双击在最新的文本框内
    if(!m_shapeList.isEmpty() && m_currentTool == ToolType::Text)
    {
        if((*m_shapeList.rbegin())->containsPoint(originalPos))
        {
            TextShape* textShape = dynamic_cast<TextShape*>(*m_shapeList.rbegin());
            // 调用系统输入框让用户编辑文本（支持换行）
            QString newText = QInputDialog::getMultiLineText(
                this, "编辑文本", "输入文本内容：",
                textShape->text() // 默认显示原有文本
            );
            // 若用户未取消，更新文本并刷新
            if (!newText.isNull())
            {
                textShape->setText(newText);
                update();
            }
            return; // 只处理第一个命中的文本框
        }
    }
    QWidget::mouseDoubleClickEvent(event);
}

void DrawCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event); //未使用event，消除警告
    QPainter painter(this);
    // 保存当前画笔状态
    painter.save();
    //处理平移
    painter.translate(m_panOffset);
    // 设置中心坐标，保证缩放不偏移
    painter.translate(m_zoomCenter);
    // 应用缩放比例x/y轴等比例缩放，m_zoomScale是缩放比
    painter.scale(m_zoomScale, m_zoomScale);
    // 恢复坐标
    painter.translate(-m_zoomCenter);
    //绘制已经完成的图形，也就是历史列表中的
    for (AbstractShape *shape : m_shapeList)
    {
        shape->draw(&painter);
    }
    // 绘制画布层的不规则图形临时预览
    if (m_isDrawingIrregular && m_tempIrregularShape != nullptr)
    {
        m_tempIrregularShape->draw(&painter);
    }
    //绘制临时的
    AbstractShape *tempShape = m_toolManager.tempShape();
    if (tempShape)
    {
        tempShape->draw(&painter);
    }
    //恢复画笔状态
    painter.restore();

}
QPoint DrawCanvas::zoomToOriginalPoint(const QPoint &scaledPos)
{
    // 先将QPoint转为QPointF，避免整数误差
    QPointF scaledPosF = scaledPos;
    QPointF zoomCenterF = m_zoomCenter;
    QPointF panOffsetF = m_panOffset; // 新增：获取平移偏移量

    // 修正后公式：原始坐标 = ((屏幕坐标 - 平移偏移) - 缩放中心) / 缩放比例 + 缩放中心
    QPointF offsetAfterPan = scaledPosF - panOffsetF;  // 关键：先补偿平移偏移
    QPointF offsetFromCenter = offsetAfterPan - zoomCenterF;  // 再计算与缩放中心的偏移
    QPointF originalPosF = (offsetFromCenter / m_zoomScale) + zoomCenterF;  // 最后补偿缩放

    // 转为QPoint
    return originalPosF.toPoint();
}
QPoint DrawCanvas::originalToScaledPoint(const QPoint &originalPos)
{
    // 屏幕坐标 = (原始坐标 - 缩放中心) × 缩放比例 + 缩放中心
    QPointF originalPosF = originalPos;
    QPointF zoomCenterF = m_zoomCenter;

    //计算原始坐标相对于缩放中心的偏移
    QPointF offsetF = originalPosF - zoomCenterF;
    // 应用缩放比例
    QPointF scaledOffsetF = offsetF * m_zoomScale;
    // 叠加缩放中心，得到最终屏幕坐标
    QPointF scaledPosF = scaledOffsetF + zoomCenterF;

    return scaledPosF.toPoint(); // 转为整数坐标，避免浮点数误差
}

void DrawCanvas::handleFloodFill(const QPoint &seedPos)
{
    if (m_canvasCache.isNull()) return;
    // 获取当前完整画布图像（包含所有已绘制图形）
    m_canvasCache = getCurrentCanvas();
    QImage image = m_canvasCache.toImage();

    // 检查点是否在图像范围内
    if (!image.rect().contains(seedPos))
    {
        qDebug() << "FloodFill: Seed point out of bounds:" << seedPos;
        return;
    }
    QRgb targetColor = image.pixel(seedPos);
    QRgb newColor = m_currentColor.rgba();

    // 如果目标色和新颜色相同，无需填充
    if (targetColor == newColor)
    {
        qDebug() << "FloodFill: Target color is same as new color.";
        return;
    }
    // 泛洪填充（四连通，使用栈避免递归溢出）
    QStack<QPoint> stack;
    stack.push(seedPos);
    QRect bounds(0, 0, image.width(), image.height());
    while (!stack.isEmpty())
    {
        QPoint pt = stack.pop();
        if (!bounds.contains(pt)) continue;
        QRgb current = image.pixel(pt);
        if (current != targetColor) continue;
        image.setPixel(pt, newColor);
        // 四方向扩展
        static const QPoint dirs[4] = {{1,0}, {-1,0}, {0,1}, {0,-1}};
        for (const QPoint &dir : dirs)
        {
            stack.push(pt + dir);
        }
    }
    // 填充完成，将 QImage 转回 QPixmap
    QPixmap filledPixmap = QPixmap::fromImage(image);
    // 创建一个 SelectShape，用整个画布的 pixmap 初始化（位置为 (0,0)）
    SelectShape *fillShape = new SelectShape(filledPixmap, QPoint(0, 0));
    fillShape->setColor(Qt::transparent);
    fillShape->setLineWidth(0);

    // 清空旧的图形列表，并添加这个新的 filledShape
    qDeleteAll(m_shapeList);
    m_shapeList.clear();
    m_shapeList.append(fillShape);
    m_pendingSelectLastShape = true;
    // 更新画布缓存和界面
    m_canvasCache = filledPixmap;
    update();
    qDebug() << "FloodFill: Fill completed and saved as SelectShape.";
}
void DrawCanvas::convertToRegularPolygon()
{
    // 校验是否有可转换的不规则多边形
    if (m_shapeList.isEmpty())
    {
        qDebug() << "无图形可转换";
        return;
    }
    // 获取最后一个图形
    AbstractShape* lastShape = m_shapeList.last();
    IrregularShape* irregular = dynamic_cast<IrregularShape*>(lastShape);
    if (!irregular || irregular->vertices().size() < 3)
    {
        qDebug() << "最后一个图形不是有效的不规则多边形（至少需要3个顶点）";
        return;
    }
    // 提取原多边形参数
    const QVector<QPoint>& vertices = irregular->vertices();
    int n = vertices.size(); // 正多边形边数 = 原顶点数
    // 计算几何中心（所有顶点的平均坐标）
    QPointF center(0, 0);
    for (const QPoint& pt : vertices)
    {
        center += QPointF(pt);
    }
    center /= n; // 平均坐标作为中心
    // 计算平均半径（顶点到中心的平均距离，控制正多边形大小）
    double avgRadius = 0;
    for (const QPoint& pt : vertices)
    {
        QPointF diff = QPointF(pt) - center;
        avgRadius += sqrt(diff.x()*diff.x() + diff.y()*diff.y()); // 累加距离
    }
    avgRadius /= n; // 平均距离作为半径
    // 生成正多边形顶点（从0度开始，按角度均匀分布）
    QVector<QPoint> regularVertices;
    for (int i = 0; i < n; ++i)
    {
        // 计算当前顶点的角度（弧度），每步增加 2π/n
        double angle = 2 * M_PI * i / n;
        // 极坐标转直角坐标（中心 + 半径*三角函数）
        QPointF vertex;
        vertex = QPointF(center.x() + avgRadius * cos(angle),
                         center.y() + avgRadius * sin(angle));
        regularVertices.append(vertex.toPoint()); // 转为整数坐标
    }
    // 创建新的正多边形
    IrregularShape* regular = new IrregularShape(regularVertices.first());
    for (int i = 1; i < n; ++i)
    {
        regular->addVertex(regularVertices[i]);
    }
    regular->closeShape(); // 闭合图形
    // 继承原多边形的样式（颜色、线宽）
    regular->setColor(irregular->data().color);
    regular->setLineWidth(irregular->data().lineWidth);
    //替换原多边形（
    m_shapeList.replace(m_shapeList.size() - 1, regular);
    delete irregular; // 释放原图形内存
    update(); // 刷新画布
    qDebug() << "已将不规则多边形转换为" << n << "边形正多边形";
}
//清空画布
void DrawCanvas::clearCanvas()
{
    m_shapeList.clear();
}
