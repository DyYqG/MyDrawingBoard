# MyDrawingBoard

一个用 **Qt 5（C++）+ CMake** 写的简易画板 / 绘图板桌面程序，Qt 学习练习项目。

## 功能

- **绘制工具**：直线、铅笔（自由绘制）、矩形、椭圆、文本、橡皮
- **辅助工具**：油漆桶填充、取色器（吸管）、放大镜、点选图形
- **选择框**：框选、移动、复制 / 剪切 / 粘贴、顺时针旋转 90°、转为正多边形
- **颜色与线宽**：10 个预设色块 + 自定义颜色对话框，可调线宽
- **画布**：滚轮缩放、重置视图、清空、新建
- **图片**：从本地导入 jpg / png / bmp 作为画布底图（最大 800×600）
- **保存**：把当前画布保存为 png / jpg / bmp

## 目录结构

```
MyDrawingBoard/
├── CMakeLists.txt          # 构建脚本（Qt5 Widgets）
├── main/main.cpp           # 程序入口
├── ui/                     # DrawControlPanel：主窗口、工具栏、按钮信号
├── canvas/                 # DrawCanvas：画布，鼠标/滚轮事件，绘制与缩放
├── tool/                   # DrawToolManager：工具状态、鼠标事件分发
├── shapes/                 # AbstractShape 及各类图形
│   ├── lineshape.*         #   直线
│   ├── pencil.*            #   铅笔
│   ├── rectshape.*         #   矩形
│   ├── ellipseshape.*      #   椭圆
│   ├── textshape.*         #   文本
│   ├── irregularshape.*    #   不规则图形
│   └── selectshape.*       #   选择框
├── images/                 # 界面图标
└── qrc.qrc                 # Qt 资源文件
```

## 构建

### 环境要求

- Qt 5.14.2（MinGW 64-bit 套件即可）
- CMake ≥ 3.5
- 支持 C++11 的编译器

### Qt Creator（推荐）

1. 用 Qt Creator 打开项目根目录的 `CMakeLists.txt`
2. 选择 Qt 5.14.2 的 Kit（如 `Desktop Qt 5.14.2 MinGW 64-bit`）
3. 配置项目后点击构建 / 运行

### 命令行

```bash
# 把 CMAKE_PREFIX_PATH 换成你本机 Qt 5.14.2 的 mingw73_64 目录
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="E:/qt/5.14.2/mingw73_64"
cmake --build . --config Release
```

### 发布到没有安装 Qt 的电脑

对生成的可执行文件运行 `windeployqt`，然后把整个输出目录一起拷走：

```bash
"E:/qt/5.14.2/mingw73_64/bin/windeployqt.exe" Release/MyDrawingBoard.exe
```

## 下载可执行版

在仓库的 [Releases](../../releases) 页面下载 `MyDrawingBoard-v1.0.0-win64.zip`，解压后双击 `MyDrawingBoard.exe` 即可运行（Windows 64 位）。也可以直接下载源码自行编译。

## 图标来源

`images/` 下的界面图标来自多个开源图标库（按文件名前缀对应）：

| 文件名前缀 | 图标库 |
|---|---|
| `Bi…` | Bootstrap Icons |
| `Fa6…` | Font Awesome 6 Free |
| `Fluent…` | Fluent UI System Icons |
| `IcTwotone…` | IconPark |
| `Jam…` | Jam Icons |
| `MaterialSymbols…` | Material Symbols（Google） |
| `Mdi…` | Material Design Icons |
| `Mingcute…` | MingCute Icon |
| `Noto…` | Noto Emoji |
| `Openmoji…` | OpenMoji |
| `Proicons…` | ProIcons |
| `Streamline…` | Streamline |
| `Teenyicons…` | TeenyIcons |

各图标库按各自的许可发布（常见为 MIT / Apache-2.0 / CC BY 4.0），再分发时请遵循对应许可、保留署名。

## 说明

个人 Qt 学习项目，代码仅作学习交流用。
