# VisionStudio

基于原始 Opencv- 项目持续改造的机器视觉软件平台。

## 开发环境
- Visual Studio 2019 / MSVC v142 / x64
- Qt 5.15.2（MSVC 2019）
- OpenCV 4.10（vc16）

## 当前版本：VisionStudio Foundation
- 新增 VisionStudio 主窗口
- 左侧视觉工具箱、右侧工具信息面板、底部运行日志
- 中央流程画布，支持基础节点拖动
- 原图与处理结果双视图
- 图像打开、保存、恢复
- 灰度、高斯/中值/双边滤波、阈值、反向阈值、Canny、膨胀、腐蚀、开闭运算、轮廓检测
- 修复 CameraWorker 定时器初始化和图像转换辅助函数

## 构建
1. 使用 Visual Studio 2019 打开 `cv1.vcxproj`。
2. 选择 x64、Debug 或 Release。
3. 确认 Qt VS Tools 中的 Qt 版本指向 Qt 5.15.2 MSVC2019。
4. 检查 OpenCV 路径：
   - Include: `D:\cv\opencv\build\include`
   - Library: `D:\cv\opencv\build\x64\vc16\lib`
   - Debug: `opencv_world4100d.lib`
   - Release: `opencv_world4100.lib`
5. 确保运行时能找到对应的 `opencv_world4100[d].dll`。

## 操作
- 双击左侧工具箱中的工具：添加一个流程节点，并立即对当前处理图像执行该工具。
- 单击工具：在右侧显示当前工具信息。
- 拖动流程节点：调整节点在画布上的位置。
- 通过顶部工具栏打开、保存或恢复图像。

## 后续计划
- 节点输入/输出端口与连线
- 节点参数编辑
- 按连线拓扑顺序执行完整流程
- 流程 JSON 保存与加载
- 相机采集与实时处理集成
- 模板匹配、定位和测量工具

此版本是可扩展的基础框架，并非功能完整的 VisionMaster 替代品。
