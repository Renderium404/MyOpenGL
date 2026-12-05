#include "MyRenderSandboxWidget.h"
#include "Widget/RenderWidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QListWidgetItem>
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QLabel>
#include <QDebug>
#include <QStringList>

MyRenderSandboxWidget::MyRenderSandboxWidget(
    const QString& shaderDirectory, QWidget* parent)
    : QWidget(parent)
    , m_shaderDirectory(shaderDirectory)
{
    initializeUI();
}

void MyRenderSandboxWidget::initializeUI()
{
    setWindowTitle("MyRender - Dynamic Shader Test");

    auto* layout = new QHBoxLayout(this);
    m_renderWidget = new RenderWidget(m_shaderDirectory, this);
    layout->addWidget(m_renderWidget, 1);

    auto* panel = new QWidget(this);
    panel->setFixedWidth(280);
    auto* controls = new QVBoxLayout(panel);
    layout->addWidget(panel);

    controls->addWidget(new QLabel("Requested modules (execution order)", panel));
    m_shaderList = new QListWidget(panel);
    controls->addWidget(m_shaderList, 1);

    const QStringList names = {"Grayscale", "Highlight", "Invert"};
    for (const QString& name : names)
    {
        auto* button = new QPushButton("Attach " + name, panel);
        controls->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, name]()
        {
            attachBuiltinShader(name);
        });
    }

    auto* externalButton = new QPushButton("Attach External GLSL...", panel);
    controls->addWidget(externalButton);
    connect(externalButton, &QPushButton::clicked,
            this, &MyRenderSandboxWidget::attachExternalShader);

    auto* detachButton = new QPushButton("Detach Selected", panel);
    controls->addWidget(detachButton);
    connect(detachButton, &QPushButton::clicked,
            this, &MyRenderSandboxWidget::detachSelectedShader);

    auto* reloadButton = new QPushButton("Reload Shaders", panel);
    controls->addWidget(reloadButton);
    connect(reloadButton, &QPushButton::clicked,
            this, &MyRenderSandboxWidget::reloadShaders);

    auto* hint = new QLabel("Shader build results: application debug output.", panel);
    hint->setWordWrap(true);
    controls->addWidget(hint);
}

void MyRenderSandboxWidget::attachShader(const QString& path)
{
    const QFileInfo info(path);
    const QString absolutePath = info.absoluteFilePath();

    if (!m_renderWidget->attachShader(absolutePath))
    {
        qWarning() << "Shader attach request rejected:" << absolutePath;
        return;
    }

    auto* item = new QListWidgetItem(info.completeBaseName(), m_shaderList);
    item->setData(Qt::UserRole, absolutePath);
    item->setToolTip(absolutePath);
    m_shaderList->setCurrentItem(item);
    qDebug() << "Shader attach requested:" << absolutePath;
}

void MyRenderSandboxWidget::attachBuiltinShader(const QString& name)
{
    attachShader(QDir(m_shaderDirectory).filePath("Modules/" + name + ".glsl"));
}

void MyRenderSandboxWidget::attachExternalShader()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Select Shader Module", m_shaderDirectory, "GLSL Files (*.glsl)");

    if (!path.isEmpty())
        attachShader(path);
}

void MyRenderSandboxWidget::detachSelectedShader()
{
    auto* item = m_shaderList->currentItem();
    if (!item)
    {
        qWarning() << "No shader module selected";
        return;
    }

    const QString path = item->data(Qt::UserRole).toString();
    if (!m_renderWidget->detachShader(path))
    {
        qWarning() << "Shader detach request rejected:" << path;
        return;
    }

    delete item;
    qDebug() << "Shader detach requested:" << path;
}

void MyRenderSandboxWidget::reloadShaders()
{
    m_renderWidget->reloadShaders();
    qDebug() << "Shader reload requested";
}
