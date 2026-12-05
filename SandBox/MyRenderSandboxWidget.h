#ifndef MYRENDER_SANDBOX_WIDGET_H
#define MYRENDER_SANDBOX_WIDGET_H

#include <QWidget>
#include <QString>

class RenderWidget;
class QListWidget;

class MyRenderSandboxWidget : public QWidget
{
public:
    explicit MyRenderSandboxWidget(const QString& shaderDirectory,
                                   QWidget* parent = nullptr);

private:
    void initializeUI();
    void attachShader(const QString& path);
    void attachBuiltinShader(const QString& name);
    void attachExternalShader();
    void detachSelectedShader();
    void reloadShaders();

    QString m_shaderDirectory;
    RenderWidget* m_renderWidget = nullptr;
    QListWidget* m_shaderList = nullptr;
};

#endif // MYRENDER_SANDBOX_WIDGET_H
