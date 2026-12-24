#ifndef DRAWCONTROLPANEL_H
#define DRAWCONTROLPANEL_H

#include <QMainWindow>
#include "canvas/drawcanvas.h"
#include "tool/drawtoolmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class DrawControlPanel; }
QT_END_NAMESPACE

class DrawControlPanel : public QMainWindow
{
    Q_OBJECT

public:
    DrawControlPanel(QWidget *parent = nullptr);
    ~DrawControlPanel();

signals:
    // 发送“工具选中”信号（给画布）
    void toolSelected(ToolType tool);
    // 发送“线宽变化”信号（给画布）
    void lineWidthChanged(int width);
    //发送“颜色变化”信号（给画布）
    void brushColorChanged(QColor color);
    //发送图片
    void senderImage(QPixmap pixmap);
    //重置画布缩放
    void resetView();
    //顺时针旋转90°
    void rotateShape(int angle);
    //复制信号
    void copyShape();
    //剪贴信号
    void cutShape();
    //粘贴信号
    void pasteShape();
    //转换成正多边形
    void toRegularPolygon();
    //清空画布
    void clearCanvas();
private slots:
    void on_button_line_clicked();

    void on_button_pencil_clicked();

    void on_button_rubber_clicked();

    void on_button_rect_clicked();

    void on_button_ellipse_clicked();

    void on_button_select_clicked();

    void on_button_pasteFrom_clicked();

    void on_button_rotate_clicked();

    void on_button_resetView_clicked();

    void on_button_color_clicked();

    void on_button_black_clicked();

    void on_button_red_clicked();

    void on_button_orange_clicked();

    void on_button_yellow_clicked();

    void on_button_green_clicked();

    void on_button_white_clicked();

    void on_button_grey_clicked();

    void on_button_brown_clicked();

    void on_button_purple_clicked();

    void on_button_blue_clicked();

    void on_button_picker_clicked();

    void on_button_fill_clicked();

    void on_button_glass_clicked();

    void on_button_brush_clicked();

    void on_action_save_triggered();

    void on_button_copy_clicked();

    void on_button_cut_clicked();

    void on_button_paste_clicked();

    void on_button_text_clicked();

    void on_button_clickShape_clicked();

    void on_button_toRegularPolygon_clicked();

    void on_action_close_triggered();
    //隐藏/显示工具栏
    void onSwitchTableWidget();
    void on_action_new_triggered();

    void on_pushButton_47_clicked();

    void on_button_pasteFrom_triggered(QAction *arg1);

private:
    Ui::DrawControlPanel *ui;
    QColor m_color;             //当前颜色
    DrawCanvas *m_canvas;
private:
    void _init();
    void _initButton();
    void _initStyleSheet();
};
#endif // DRAWCONTROLPANEL_H
