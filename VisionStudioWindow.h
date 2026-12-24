#pragma once

#include <QMainWindow>
#include <opencv2/opencv.hpp>

class QListWidget;
class QTreeWidget;
class QPlainTextEdit;
class QLabel;
class QGraphicsView;
class QGraphicsScene;
class QSplitter;

class VisionStudioWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit VisionStudioWindow(QWidget *parent = nullptr);
    ~VisionStudioWindow() override = default;

private slots:
    void openImage();
    void saveImage();
    void restoreImage();
    void addSelectedTool();
    void runSelectedTool();
    void onToolSelected();
    void updateImageViews();
    void appendLog(const QString &message);

private:
    void buildMenus();
    void buildToolBox();
    void buildPropertyPanel();
    void buildLogPanel();
    void buildWorkspace();
    void addWorkflowNode(const QString &name);
    bool ensureImage() const;
    QImage matToQImage(const cv::Mat &mat) const;
    void executeTool(const QString &name);

    QListWidget *toolList_;
    QTreeWidget *propertyTree_;
    QPlainTextEdit *logText_;
    QLabel *originalView_;
    QLabel *processedView_;
    QGraphicsView *workflowView_;
    QGraphicsScene *workflowScene_;

    cv::Mat originalImage_;
    cv::Mat currentImage_;
    QString currentImagePath_;
    int nodeCounter_;
};
