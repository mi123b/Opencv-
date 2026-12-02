# Qt + OpenCV 图像处理系统

一个基于 **Qt Widgets 和 OpenCV** 开发的 C++ 图像处理桌面应用，使用 Qt 构建图形界面，使用 OpenCV 实现图像读取、图像处理与分析。

项目目前主要实现了常见的数字图像处理功能，并在此基础上探索摄像头实时图像采集，为后续接入 YOLO 实时目标检测做准备。

## 项目介绍

本项目使用 C++ 开发，采用 Qt 和 OpenCV 相结合的方式实现图像处理功能。

- **Qt**：负责桌面应用界面、菜单、控件交互和图像显示。
- **OpenCV**：负责图像读取、颜色空间转换、滤波、边缘检测和形态学处理。
- **Qt 信号与槽**：负责界面操作与功能函数之间的通信。

项目主要用于学习 C++、Qt 桌面应用开发以及 OpenCV 图像处理。

## 已实现功能

### 1. 图像文件操作

- 打开本地图片。
- 导入图片文件夹。
- 通过图片列表选择和切换图片。
- 保存处理后的图像。
- 恢复原始图像。

### 2. 基础图像处理

- 灰度化。
- 二值化。
- 反向二值化。
- 滑动条动态调整二值化阈值。

### 3. 图像滤波

- 高斯滤波（Gaussian Blur）。
- 中值滤波（Median Blur）。
- 双边滤波（Bilateral Filter）。

### 4. 边缘检测

- Canny 边缘检测。
- 通过滑动条动态调整 Canny 高低阈值。

### 5. 形态学处理与图像分析

- 膨胀（Dilation）。
- 腐蚀（Erosion）。
- 开运算（Opening）。
- 闭运算（Closing）。
- 轮廓检测（Contours）。

### 6. 摄像头功能（开发中）

项目包含摄像头采集模块，已实现：

- 实现摄像头实时画面采集。
- 原始图像与处理后图像的显示。
- 基于 Qt 多线程的图像采集与界面通信。

但摄像头模块仍在完善中，具体运行状态以当前代码版本为准。

## 开发环境

| 项目 | 配置 |
|---|---|
| 编程语言 | C++ |
| IDE | Visual Studio 2019 |
| Qt | Qt MSVC2019 |
| OpenCV | OpenCV 4.10 |
| 编译平台 | Windows x64 |
| 项目类型 | Qt Widgets Application |

## 项目结构

```text
Opencv-/
│
├── main.cpp
│
├── cv1.h
├── cv1.cpp
├── cv1.ui
│
├── CameraWorker.h
├── CameraWorker.cpp
│
├── cv1.vcxproj
└── README.md
```

### 文件说明

| 文件 | 作用 |
|---|---|
| `main.cpp` | 程序入口，创建 QApplication 和主窗口 |
| `cv1.h` | 主窗口类声明，定义界面功能和成员变量 |
| `cv1.cpp` | 主窗口功能实现，负责菜单交互和图像处理 |
| `cv1.ui` | Qt Designer 设计的图形界面 |
| `CameraWorker.h` | 摄像头工作类声明 |
| `CameraWorker.cpp` | 摄像头采集和图像处理实现 |
| `cv1.vcxproj` | Visual Studio 项目配置文件 |

## 界面功能

主界面主要由以下部分组成：

- 图片列表：显示导入文件夹中的图片。
- 原始图像区域：显示输入图像。
- 处理结果区域：显示图像处理后的结果。
- 菜单栏：提供图片操作和图像处理功能。
- 滑动条：动态调整二值化和 Canny 检测参数。

## 编译与运行

### 1. 安装开发环境

准备以下开发工具：

- Visual Studio 2019。
- Qt MSVC2019 对应版本。
- OpenCV 4.10。

注意：Qt 编译器套件需要与 Visual Studio 的 MSVC 编译工具链匹配。

### 2. 配置 OpenCV

当前项目的 Visual Studio 配置中使用了 OpenCV 4.10 的本地路径。

需要根据自己的安装位置检查并修改：

**头文件目录：**

```text
D:\cv\opencv\build\include
```

**库文件目录：**

```text
D:\cv\opencv\build\x64\vc16\lib
```

Debug 模式使用：

```text
opencv_world4100d.lib
```

Release 模式使用：

```text
opencv_world4100.lib
```

如果 OpenCV 安装目录与上述路径不同，需要在 Visual Studio 项目属性中修改对应路径。

### 3. 打开项目

1. 克隆项目：

```bash
git clone https://github.com/mi123b/Opencv-.git
```

2. 使用 Visual Studio 2019 打开 `cv1.vcxproj`。
3. 检查 Qt MSVC2019 配置。
4. 检查 OpenCV 的头文件目录和库文件目录。
5. 选择 `x64` 平台。
6. 选择 Debug 或 Release 模式。
7. 生成并运行项目。

## 技术要点

本项目涉及以下 C++、Qt 和 OpenCV 知识：

- C++ 类与对象。
- 头文件与源文件的组织方式。
- Qt Widgets 图形界面开发。
- Qt 信号与槽机制。
- Qt 定时器 QTimer。
- Qt 多线程 QThread。
- OpenCV 图像容器 `cv::Mat`。
- OpenCV 与 Qt 图像格式转换。
- 图像滤波、边缘检测与形态学操作。

## 后续开发计划

项目计划继续向实时目标检测方向扩展：

- [x] 基础图像读取与显示。
- [x] 常见图像处理功能。
- [x] Canny 边缘检测及参数调整。
- [x] 形态学处理与轮廓检测。
- [x] 完善摄像头实时采集。
- [x] 完善摄像头线程的启动、停止与资源释放。
- [ ] 接入 YOLO ONNX 模型。
- [ ] 实现实时目标检测。
- [ ] 绘制目标检测框、类别和置信度。
- [ ] 优化实时检测性能。

## 项目目标

通过持续开发和完善本项目，逐步掌握 C++、Qt 和 OpenCV 的实际应用，最终实现一个具有实时图像采集、图像处理和目标检测能力的桌面视觉应用。

## License

目前项目尚未明确指定开源许可证。如需允许他人使用、修改或分发代码，建议后续添加合适的 LICENSE 文件。
