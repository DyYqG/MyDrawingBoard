#include "drawtoolmanager.h"

DrawToolManager::DrawToolManager() : m_currentTool(ToolType::None), m_tempShape(nullptr) {}

DrawToolManager::~DrawToolManager() { delete m_tempShape; }

void DrawToolManager::onMousePress(ToolType tool, const QPoint &pos, const QColor &color, int lineWidth)
{
    m_currentTool = tool;
    //根据传入的值，修改相关图形的属性
    switch (tool)
    {
    case ToolType::Line :
        m_tempShape = new LineShape(pos,pos);
        break;
    case ToolType::Pencil :
        m_tempShape = new Pencil(pos);
        break;
    case ToolType::Rect :
        m_tempShape = new RectShape(pos,pos);
        break;
    case ToolType::Ellipse :
        m_tempShape = new EllipseShape(pos,pos);
        break;
    case ToolType::Select :
        m_tempShape = new SelectShape(pos,pos);
        break;
    case ToolType::Text :
        m_tempShape = new TextShape(pos,pos);
    default:
        break;
    }
    m_tempShape->setColor(color);
    m_tempShape->setLineWidth(lineWidth);
}

void DrawToolManager::onMouseMove(const QPoint &pos)
{
    if(!m_tempShape) return;

    switch (m_currentTool)
    {
    case ToolType::Line:
    {
        //将抽象对象转换为具体的对象
        LineShape *tempLine = dynamic_cast<LineShape*>(m_tempShape);
        if(tempLine)
        {
            //更新结束坐标
            tempLine->updateEndPos(pos);
        }
        break;
    }
    case ToolType::Pencil:
    {
        //将抽象对象转换为具体的对象
        Pencil *tempPencil = dynamic_cast<Pencil*>(m_tempShape);
        if(tempPencil)
        {
            //更新坐标
            tempPencil->appendPathPoint(pos);
        }
        break;
    }
    case ToolType::Rect:
    {
        //将抽象对象转换为具体的对象
        RectShape *tempLine = dynamic_cast<RectShape*>(m_tempShape);
        if(tempLine)
        {
            //更新结束坐标
            tempLine->updateEndPos(pos);
        }
        break;
    }
    case ToolType::Ellipse:
    {
        //将抽象对象转换为具体的对象
        EllipseShape *tempLine = dynamic_cast<EllipseShape*>(m_tempShape);
        if(tempLine)
        {
            //更新结束坐标
            tempLine->updateEndPos(pos);
        }
        break;
    }
    case ToolType::Select:
    {
        //将抽象对象转换为具体的对象
        SelectShape *tempPencil = dynamic_cast<SelectShape*>(m_tempShape);
        if(tempPencil)
        {
            //更新坐标
            tempPencil->updateEndPos(pos);
        }
        break;
    }
    case ToolType::Text:
    {
        //将抽象对象转换为具体的对象
        TextShape *tempLine = dynamic_cast<TextShape*>(m_tempShape);
        if(tempLine)
        {
            //更新结束坐标
            tempLine->updateEndPos(pos);
        }
        break;
    }
    default:
        break;
    }
}

AbstractShape *DrawToolManager::onMouseRelease()
{
    AbstractShape *finishedShape = nullptr;
    if(m_tempShape)
    {
        switch (m_currentTool)
        {
        case ToolType::Line:
        {
            //将抽象对象转换为具体的对象
            LineShape *tempLine = dynamic_cast<LineShape*>(m_tempShape);
            //将m_tempShape移动给finishedShape
            finishedShape = new LineShape(
                            tempLine->data().startPos,
                            tempLine->data().endPos
                        );
            finishedShape->setColor(tempLine->data().color);
            finishedShape->setLineWidth(tempLine->data().lineWidth);
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        case ToolType::Pencil:
        {
            Pencil *tempPencil = dynamic_cast<Pencil*>(m_tempShape);
            if (tempPencil)
            {
                ShapeData pencilData = tempPencil->data();

                if (pencilData.path.elementCount() <= 1)
                {
                    // 避免创建0长度铅笔
                    delete m_tempShape;
                    m_tempShape = nullptr;
                    m_currentTool = ToolType::None;
                    break;
                }
                // 路径第一个元素坐标
                QPainterPath::Element firstElem = pencilData.path.elementAt(0);
                QPoint absStartPos = QPoint(firstElem.x, firstElem.y);

                // 创建最终铅笔实例
                finishedShape = new Pencil(absStartPos);

                // 复制临时铅笔的属性
                Pencil *finalPencil = dynamic_cast<Pencil*>(finishedShape);
                if (finalPencil)
                {
                    finalPencil->setColor(pencilData.color);
                    finalPencil->setLineWidth(pencilData.lineWidth);

                    // 重建完整路径
                    for (int i = 1; i < pencilData.path.elementCount(); ++i)
                    {
                        QPainterPath::Element elem = pencilData.path.elementAt(i);
                        QPoint absPathPoint = QPoint(elem.x, elem.y);
                        finalPencil->appendPathPoint(absPathPoint);
                    }
                }
            }
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        case ToolType::Rect:
        {
            //将抽象对象转换为具体的对象
            RectShape *tempLine = dynamic_cast<RectShape*>(m_tempShape);
            //将m_tempShape移动给finishedShape
            finishedShape = new RectShape(
                            tempLine->data().startPos,
                            tempLine->data().endPos
                        );
            finishedShape->setColor(tempLine->data().color);
            finishedShape->setLineWidth(tempLine->data().lineWidth);
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        case ToolType::Ellipse:
        {
            //将抽象对象转换为具体的对象
            EllipseShape *tempLine = dynamic_cast<EllipseShape*>(m_tempShape);
            //将m_tempShape移动给finishedShape
            finishedShape = new EllipseShape(
                            tempLine->data().startPos,
                            tempLine->data().endPos
                        );
            finishedShape->setColor(tempLine->data().color);
            finishedShape->setLineWidth(tempLine->data().lineWidth);
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        case ToolType::Select:
        {
            //将抽象对象转换为具体的对象
            SelectShape *tempLine = dynamic_cast<SelectShape*>(m_tempShape);
            //将m_tempShape移动给finishedShape
            finishedShape = new SelectShape(
                            tempLine->data().startPos,
                            tempLine->data().endPos
                        );
            finishedShape->setColor(tempLine->data().color);
            finishedShape->setLineWidth(tempLine->data().lineWidth);
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        case ToolType::Text:
        {
            //将抽象对象转换为具体的对象
            TextShape *tempLine = dynamic_cast<TextShape*>(m_tempShape);
            //将m_tempShape移动给finishedShape
            finishedShape = new TextShape(
                            tempLine->data().startPos,
                            tempLine->data().endPos
                        );
            finishedShape->setColor(tempLine->data().color);
            finishedShape->setLineWidth(tempLine->data().lineWidth);
            // 清空临时图形
            delete m_tempShape;
            m_tempShape = nullptr;
            m_currentTool = ToolType::None;
            break;
        }
        default:
            break;

        }

    }
    return finishedShape;
}

AbstractShape *DrawToolManager::tempShape() const { return m_tempShape; }
