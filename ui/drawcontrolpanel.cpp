#include "drawcontrolpanel.h"
#include "./ui_drawcontrolpanel.h"
#include <QFileDialog>
#include <QColorDialog>
#include <QDebug>
#include <QButtonGroup>
#include <QMessageBox>
// 静态常量：线条宽度
static const int FINE_LINE_WIDTH = 2;
static const int MEDIUM_LINE_WIDTH = 5;
static const int COARSE_LINE_WIDTH = 10;

DrawControlPanel::DrawControlPanel(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::DrawControlPanel)
{
    setWindowIcon(QIcon(":/new/prefix1/Images/IconParkCosmeticBrush.png"));
    ui->setupUi(this);
    _init();
    _initButton();
    _initStyleSheet();
}

DrawControlPanel::~DrawControlPanel()
{
    delete ui;
}

void DrawControlPanel::_init()
{
    setWindowTitle("画图");
    //初始化画刷颜色
    m_color = Qt::black;
//    DrawCanvas *canvas = new DrawCanvas(this);
    m_canvas = new DrawCanvas(this);
    //添加到布局2
    ui->horizontalLayout_2->addWidget(m_canvas);

    connect(this, &DrawControlPanel::toolSelected,
            m_canvas, &DrawCanvas::onToolSelected);
    connect(this, &DrawControlPanel::lineWidthChanged,
            m_canvas, &DrawCanvas::onLineWidthChanged);
    connect(this, &DrawControlPanel::brushColorChanged,
            m_canvas, &DrawCanvas::onBrushColorChanged);
    //链接发送图片信号和槽
    connect(this, &DrawControlPanel::senderImage,
            m_canvas, &DrawCanvas::addImportedImage);
    //链接重置视口
    connect(this, &DrawControlPanel::resetView,
            m_canvas, &DrawCanvas::resetToInitialView);
    //旋转
    connect(this, &DrawControlPanel::rotateShape,
            m_canvas, &DrawCanvas::rotateCurrentShape);
    //连接复制
    connect(this,&DrawControlPanel::copyShape,
            m_canvas, &DrawCanvas::copyShape);
    //连接粘贴
    connect(this,&DrawControlPanel::pasteShape,
            m_canvas, &DrawCanvas::pasteShape);
    //连接剪贴
    connect(this,&DrawControlPanel::cutShape,
            m_canvas, &DrawCanvas::cutShape);
    //连接转成正多边形
    connect(this,&DrawControlPanel::toRegularPolygon,
            m_canvas, &DrawCanvas::convertToRegularPolygon);
    //连接清空画布
    connect(this,&DrawControlPanel::clearCanvas,
            m_canvas, &DrawCanvas::clearCanvas);
    //设置画笔粗细按钮下拉
    QMenu* lineWidthMenu = new QMenu(this);
    QAction* fineAction = lineWidthMenu->addAction("细");
    fineAction->setIcon(QIcon(":/new/prefix1/Images/FluentLineHorizontal116Regular.png"));
    QAction* mediumAction = lineWidthMenu->addAction("中");
    mediumAction->setIcon(QIcon(":/new/prefix1/Images/FluentLineHorizontal116Regular.png"));
    QAction* coarseAction = lineWidthMenu->addAction("粗");
    coarseAction->setIcon(QIcon(":/new/prefix1/Images/FluentLineHorizontal116Regular.png"));

    connect(fineAction, &QAction::triggered, this, [=]() {
        emit lineWidthChanged(FINE_LINE_WIDTH);
    });
    connect(mediumAction, &QAction::triggered, this, [=]() {
        emit lineWidthChanged(MEDIUM_LINE_WIDTH);
    });
    connect(coarseAction, &QAction::triggered, this, [=]() {
        emit lineWidthChanged(COARSE_LINE_WIDTH);
    });   
    // 设置按钮为下拉菜单模式
    ui->button_lineWidth->setMenu(lineWidthMenu);
    ui->button_lineWidth->setPopupMode(QToolButton::InstantPopup);
    //点击主页，下拉工具框
    connect(ui->menu_2, &QMenu::aboutToShow, this, &DrawControlPanel::onSwitchTableWidget);
    //连接根据取色器获取颜色
    connect(m_canvas, &DrawCanvas::posColorChanged, this, [=](const QColor &color){
        m_color = color;
        ui->button_color->setStyleSheet(
            QString("background-color: %1").arg(m_color.name(QColor::HexRgb))
        );
        emit brushColorChanged(m_color);
    });
    // 剪切：Ctrl+X
    ui->button_cut->setShortcut(QKeySequence("Ctrl+Z"));
    // 复制：Ctrl+C
    ui->button_copy->setShortcut(QKeySequence("Ctrl+C"));
    // 粘贴：Ctrl+V
    ui->button_paste->setShortcut(QKeySequence("Ctrl+V"));
}

void  DrawControlPanel::_initButton()
{
    QButtonGroup *toolGroup = new QButtonGroup(this);
    toolGroup->setExclusive(true); // 开启互斥模式

    toolGroup->addButton(ui->button_select);
    toolGroup->addButton(ui->button_pencil);
    toolGroup->addButton(ui->button_fill);
    toolGroup->addButton(ui->button_text);
    toolGroup->addButton(ui->button_rubber);
    toolGroup->addButton(ui->button_picker);
    toolGroup->addButton(ui->button_glass);
    toolGroup->addButton(ui->button_brush);
    toolGroup->addButton(ui->button_line);
    toolGroup->addButton(ui->pushButton_47);
    toolGroup->addButton(ui->button_rect);
    toolGroup->addButton(ui->button_ellipse);
    toolGroup->addButton(ui->button_clickShape);

    // 设置默认选中的按钮
    ui->button_pencil->setChecked(true);

    //设置剪贴按钮状态
//    ui->button_copy->setEnabled(false);
//    ui->button_cut->setEnabled(false);
    ui->button_paste->setEnabled(false);
}

void DrawControlPanel::_initStyleSheet()
{
    //设置工具窗口的样式
    ui->widget->setStyleSheet(R"(
                                  QLabel {border: none;background: transparent;}
                                  background-color: #F0F0F0;border: 1px solid #CCCCCC;border-radius: 4px;
                                  QPushButton {border: 1px solid #AAAAAA;border-radius: 4px;padding: 5px;background: white;}}
                              QPushButton {
                                  border: none; /* 去掉初始状态下的边框 */
                                  border-radius: 4px;
                                  padding: 5px;
                                  background: transparent; /* 仅修改：初始背景色改为浅灰色 */
                              }
                                  QPushButton:hover {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #E6F3FF, stop:1 #FFFFFF);border: 1px solid #4A90E2;}
                                  QPushButton:pressed {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #DCEBFA, stop:1 #E6F3FF);
                                          border: 1px solid #357AE8;padding: 9px 9px 7px 9px;}
                                  QPushButton:checked {    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                              stop:0 rgba(74, 144, 226, 96),
                              stop:1 rgba(58, 126, 203, 96));
                                          border: 1px solid #2C5F9E;color: white;}
                                  QPushButton:checked:hover {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #5A9EE3, stop:1 #4A8FD2);}

                              QToolButton {
                                  border: none; /* 去掉初始状态下的边框 */
                                  border-radius: 4px;
                                  padding: 5px;
                                  background: transparent; /* 仅修改：初始背景色改为浅灰色 */
                              }
                              QToolButton:hover {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #E6F3FF, stop:1 #FFFFFF);border: 1px solid #4A90E2;}
                              QToolButton:pressed {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #DCEBFA, stop:1 #E6F3FF);
                                      border: 1px solid #357AE8;padding: 9px 9px 7px 9px;}
                              QToolButton:checked {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                              stop:0 rgba(74, 144, 226, 96),
                              stop:1 rgba(58, 126, 203, 96));
                                      border: 1px solid #2C5F9E;color: white;}
                              QToolButton:checked:hover {background: qlineargradient(x1:0, y1:0, x2:0, y2:1,stop:0 #5A9EE3, stop:1 #4A8FD2);}
                                  QGroupBox {
                                      border: none;  /* 核心：去除所有边线 */

                                  }
                              Line {
                                border: none;
                              }
                              /* 显式设置 ToolTip 样式（确保可见） */
                              QToolTip {
                                  background-color: white;  /* 背景色 */
                                  color: black;             /* 文字色 */
                                  border: 1px solid #CCCCCC;/* 边框 */
                                  padding: 4px;             /* 内边距 */
                                  font-size: 12px;          /* 字体大小 */
                              }
                                  )");

}


void DrawControlPanel::on_button_line_clicked()
{
    emit toolSelected(ToolType::Line);
    emit brushColorChanged(m_color);
}



void DrawControlPanel::on_button_pencil_clicked()
{
    emit toolSelected(ToolType::Pencil);
    emit brushColorChanged(m_color);
}


void DrawControlPanel::on_button_rubber_clicked()
{
    emit toolSelected(ToolType::Pencil);
    emit brushColorChanged(Qt::white);
}


void DrawControlPanel::on_button_rect_clicked()
{
    emit toolSelected(ToolType::Rect);
    emit brushColorChanged(m_color);
}


void DrawControlPanel::on_button_ellipse_clicked()
{
    emit toolSelected(ToolType::Ellipse);
    emit brushColorChanged(m_color);
}

void DrawControlPanel::on_button_select_clicked()
{
    emit toolSelected(ToolType::Select);
    emit brushColorChanged(m_color);
    emit resetView();
}

void DrawControlPanel::on_button_pasteFrom_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(
                this,                          // 父窗口
                tr("选择图片文件"),             // 对话框标题
                QDir::currentPath(),           // 默认打开路径（当前路径）
                tr("图片文件 (*.jpg *.png *.bmp);;所有文件 (*.*)") // 过滤格式
                );

    // 若用户取消选择，直接返回
    if (filePath.isEmpty()) {
        qDebug() << "用户取消选择图片";
        return;
    }
    //  QPixmap 加载选择的图片
    QPixmap importedPixmap;
    // 加载图片
    bool loadSuccess = importedPixmap.load(filePath);
    if (!loadSuccess) {
        qDebug() << "图片加载失败！路径：" << filePath;
        return;
    }

    // 缩放图片
    const int MAX_CANVAS_WIDTH = 800;  // 画布最大宽度（与你初始化的画布尺寸一致）
    const int MAX_CANVAS_HEIGHT = 600; // 画布最大高度
    QPixmap scaledPixmap = importedPixmap.scaled(
                MAX_CANVAS_WIDTH,
                MAX_CANVAS_HEIGHT,
                Qt::KeepAspectRatio,            // 保持宽高比（不拉伸变形）
                Qt::SmoothTransformation        // 平滑缩放（画质更好）
                );

    // 加载的图片传递给画布
    emit senderImage(importedPixmap);
    qDebug() << "图片加载成功！尺寸：" << scaledPixmap.size() << "路径：" << filePath;
}

void DrawControlPanel::on_button_rotate_clicked()
{
    emit rotateShape(90);
}

void DrawControlPanel::on_button_resetView_clicked()
{
    emit resetView();
}

void DrawControlPanel::on_button_color_clicked()
{
    QColor selectedColor = QColorDialog::getColor(
           m_color,
           this,                        // 父窗口（确保对话框居中）
           tr("选择绘图颜色"),           // 对话框标题
           QColorDialog::ShowAlphaChannel // 可选：显示透明度调节（如需半透明颜色）
       );

       if (!selectedColor.isValid()) {
           qDebug() << "用户取消了颜色选择";
           return;
       }

       m_color = selectedColor;
       // 设置按钮图标
       ui->button_color->setStyleSheet(
           QString("background-color: %1").arg(m_color.name(QColor::HexRgb))
       );
       emit brushColorChanged(m_color);
}

void DrawControlPanel::on_button_black_clicked()
{
    m_color = Qt::black;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: black;");
}

void DrawControlPanel::on_button_red_clicked()
{
    m_color = Qt::red;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: red;");
}

void DrawControlPanel::on_button_orange_clicked()
{
    m_color = QColor(170, 85, 0);
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: rgb(170, 85, 0);");
}
void DrawControlPanel::on_pushButton_47_clicked()
{
    emit toolSelected(ToolType::Pencil);
    emit brushColorChanged(m_color);
}

void DrawControlPanel::on_button_yellow_clicked()
{
    m_color = Qt::yellow;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: yellow;");
}

void DrawControlPanel::on_button_green_clicked()
{
    m_color = Qt::green;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: green;");
}

void DrawControlPanel::on_button_white_clicked()
{
    m_color = Qt::white;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: white;");
}

void DrawControlPanel::on_button_grey_clicked()
{
    m_color = Qt::gray;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: gray;");
}

void DrawControlPanel::on_button_brown_clicked()
{
    m_color = QColor(165, 42, 42);
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: rgb(165, 42, 42);");
}

void DrawControlPanel::on_button_purple_clicked()
{
    m_color = QColor(128, 0, 128);
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: rgb(128, 0, 128);");
}

void DrawControlPanel::on_button_blue_clicked()
{
    m_color = Qt::blue;
    emit brushColorChanged(m_color);
    ui->button_color->setStyleSheet("background-color: blue;");
}

void DrawControlPanel::on_button_picker_clicked()
{
    emit toolSelected(ToolType::Picker);
}

void DrawControlPanel::on_button_fill_clicked()
{
    emit toolSelected(ToolType::Bucket);
}

void DrawControlPanel::on_button_glass_clicked()
{
    emit toolSelected(ToolType::Glass);
}

void DrawControlPanel::on_button_brush_clicked()
{
    emit toolSelected(ToolType::Pencil);
    emit brushColorChanged(m_color);
    emit lineWidthChanged(MEDIUM_LINE_WIDTH);
}

void DrawControlPanel::on_action_save_triggered()
{
    // 获取当前画布
    QPixmap canvasPix = m_canvas->getCurrentCanvas();
    // 弹出文件保存对话框
    QString savePath = QFileDialog::getSaveFileName(
        this,
        "保存画布",
        QString(),
        "Image Files (*.png *.jpg *.bmp)" // 支持的图片格式
    );
    // 保存图片
    if (!savePath.isEmpty() && !canvasPix.isNull())
    {
        canvasPix.save(savePath);
        qDebug() << "画布保存成功：" << savePath;
    }
}


void DrawControlPanel::on_button_copy_clicked()
{
    emit copyShape();
    ui->button_paste->setEnabled(true);
}

void DrawControlPanel::on_button_cut_clicked()
{
    emit cutShape();
    ui->button_paste->setEnabled(true);
}

void DrawControlPanel::on_button_paste_clicked()
{
    emit resetView();
    emit pasteShape();
}

void DrawControlPanel::on_button_text_clicked()
{
    emit toolSelected(ToolType::Text);
}

void DrawControlPanel::on_button_clickShape_clicked()
{
    emit toolSelected(ToolType::ClickShape);
}

void DrawControlPanel::on_button_toRegularPolygon_clicked()
{
    emit toRegularPolygon();
}

void DrawControlPanel::on_action_close_triggered()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this,
                                  tr("保存提示"),
                                  tr("当前有未保存的内容，是否保存？"),
                                  QMessageBox::Save | QMessageBox::No | QMessageBox::Cancel);

    // 根据用户选择执行相应操作
    if (reply == QMessageBox::Save)
    {
        on_action_save_triggered();
    } else if (reply == QMessageBox::Cancel)
    {
        return;
    }

    this->close();
}

void DrawControlPanel::onSwitchTableWidget()
{
    if(ui->widget->isHidden())
    {
        ui->widget->show();
    } else
    {
        ui->widget->hide();
    }
}

void DrawControlPanel::on_action_new_triggered()
{

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this,
                                  tr("保存提示"),
                                  tr("当前有未保存的内容，是否保存？"),
                                  QMessageBox::Save | QMessageBox::No | QMessageBox::Cancel);

    // 根据用户选择执行相应操作
    if (reply == QMessageBox::Save)
    {
        on_action_save_triggered();
    } else if (reply == QMessageBox::Cancel)
    {
        return;
    }
    //初始化按钮状态
    on_button_pencil_clicked();
    ui->button_paste->setEnabled(false);
    ui->button_pencil->setChecked(true);
    emit clearCanvas();

}


void DrawControlPanel::on_button_pasteFrom_triggered(QAction *arg1)
{

}
