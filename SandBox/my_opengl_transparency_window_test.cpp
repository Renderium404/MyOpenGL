#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QTimer>
#include <QVBoxLayout>
#include <QVector3D>
#include <QVector4D>
#include <QWidget>

#include <vector>

#include "MyOpenGL/Item/RenderItem.h"
#include "MyOpenGL/Item/RenderPart.h"
#include "MyOpenGL/Material/Material.h"
#include "MyOpenGL/Resource/BufferGeometry.h"
#include "MyOpenGL/Viewer/Modeling/PrimitiveMeshBuilder.h"
#include "MyOpenGL/Viewer/OpenGLViewerWidget.h"

namespace
{

BufferGeometry* createUnitBoxGeometry()
{
    PrimitiveMeshBuilder builder;
    if (!builder.appendBox(QVector3D(0.0f, 0.0f, 0.0f),
                           QVector3D(2.0f, 2.0f, 2.0f),
                           QVector3D(1.0f, 1.0f, 1.0f)))
    {
        return 0;
    }

    BufferGeometry* geometry = new BufferGeometry("TransparencyUnitBox", BufferUsage::Static, RenderType::Triangles);

    std::vector<GeometryVertexAttribute> attributes;

    GeometryVertexAttribute position;
    position.location = GeometryAttribute::Position;
    position.componentCount = 3;
    position.valueOffset = PrimitiveMeshBuilder::PositionOffset;
    attributes.push_back(position);

    GeometryVertexAttribute normal;
    normal.location = GeometryAttribute::Normal;
    normal.componentCount = 3;
    normal.valueOffset = PrimitiveMeshBuilder::NormalOffset;
    attributes.push_back(normal);

    GeometryVertexAttribute color;
    color.location = GeometryAttribute::Color;
    color.componentCount = 3;
    color.valueOffset = PrimitiveMeshBuilder::ColorOffset;
    attributes.push_back(color);

    geometry->setVertexLayout(PrimitiveMeshBuilder::VertexStride, attributes);
    geometry->setVertexData(builder.vertexData());
    geometry->setIndexData(builder.indexData());

    return geometry;
}

Material* createMaterial(OpenGLViewerWidget& viewer,
                         const QString& name,
                         const QVector4D& color,
                         BlendMode blendMode)
{
    Material* material = viewer.materialManager().createMaterial(name);
    if (material == 0) return 0;

    if (!material->setSurfaceMode(SurfaceMode::Color) ||
        !material->setColor(color) ||
        !material->setBlendMode(blendMode))
    {
        viewer.materialManager().remove(material->id());
        return 0;
    }

    // 本测试只验证透明混合、深度和排序，不引入灯光差异。
    material->setLightingEnabled(false);
    return material;
}

RenderItem* createBoxItem(OpenGLViewerWidget& viewer,
                          const QString& name,
                          const BufferGeometry* geometry,
                          const Material* material,
                          const QVector3D& position,
                          const QVector3D& scale)
{
    if (geometry == 0 || material == 0) return 0;

    RenderItem* item = viewer.itemManager().createItem(name);
    if (item == 0) return 0;

    RenderPart* part = viewer.itemManager().createPart();
    if (part == 0)
    {
        viewer.itemManager().remove(item->id());
        return 0;
    }

    part->setGeometry(geometry);
    part->setMaterial(material);
    part->setLocalBounds(AxisAlignedBoundingBox(QVector3D(-1.0f, -1.0f, -1.0f),
                                                QVector3D(1.0f, 1.0f, 1.0f)));
    item->addPart(part);
    item->transform().setPosition(position);
    item->transform().setScale(scale);

    return item;
}

void setAlpha(Material* material, float alpha)
{
    if (material == 0) return;

    QVector4D color = material->color();
    color.setW(alpha);
    material->setColor(color);
}

QString statusText(bool alphaBlend, bool swapped, int alphaPercent)
{
    return QString("Blend: %1    Near/Far: %2    Alpha: %3%")
        .arg(alphaBlend ? "Alpha" : "Opaque")
        .arg(swapped ? "Swapped" : "Initial")
        .arg(alphaPercent);
}

}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);

    QWidget window;
    window.setWindowTitle("MyOpenGL Transparency Test");
    window.resize(1100, 820);

    QVBoxLayout* mainLayout = new QVBoxLayout(&window);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(6);

    QLabel* title = new QLabel("MyOpenGL Transparency - Blend / Depth / Sort", &window);
    title->setAlignment(Qt::AlignCenter);

    OpenGLViewerWidget* viewer = new OpenGLViewerWidget(&window);
    viewer->setMinimumSize(800, 620);

    QHBoxLayout* controlLayout = new QHBoxLayout;

    QPushButton* blendButton = new QPushButton("Alpha <-> Opaque", &window);
    QPushButton* swapButton = new QPushButton("Swap Near/Far", &window);
    QPushButton* fitButton = new QPushButton("Fit", &window);
    QPushButton* resetButton = new QPushButton("Reset", &window);

    QLabel* alphaLabel = new QLabel("Alpha", &window);
    QSlider* alphaSlider = new QSlider(Qt::Horizontal, &window);
    alphaSlider->setRange(10, 90);
    alphaSlider->setValue(45);
    alphaSlider->setMinimumWidth(180);

    controlLayout->addWidget(blendButton);
    controlLayout->addWidget(swapButton);
    controlLayout->addWidget(alphaLabel);
    controlLayout->addWidget(alphaSlider, 1);
    controlLayout->addWidget(fitButton);
    controlLayout->addWidget(resetButton);

    QLabel* statusLabel = new QLabel(&window);
    statusLabel->setAlignment(Qt::AlignCenter);

    QLabel* hintLabel = new QLabel(
        "Gray = opaque reference. Red / Green / Blue = transparent. "
        "Rotate the view with the mouse and verify transparent layers remain visually ordered.",
        &window);
    hintLabel->setAlignment(Qt::AlignCenter);
    hintLabel->setWordWrap(true);

    mainLayout->addWidget(title);
    mainLayout->addWidget(viewer, 1);
    mainLayout->addLayout(controlLayout);
    mainLayout->addWidget(statusLabel);
    mainLayout->addWidget(hintLabel);

    BufferGeometry* geometry = createUnitBoxGeometry();
    if (geometry == 0) return 1;

    const ResourceId geometryId = viewer->resourceManager().adopt(geometry);
    if (geometryId == InvalidResourceId)
    {
        delete geometry;
        return 1;
    }

    Material* opaqueMaterial =
        createMaterial(*viewer, "OpaqueGray", QVector4D(0.28f, 0.30f, 0.34f, 1.0f), BlendMode::Opaque);

    Material* redMaterial =
        createMaterial(*viewer, "TransparentRed", QVector4D(0.95f, 0.12f, 0.12f, 0.45f), BlendMode::Alpha);

    Material* greenMaterial =
        createMaterial(*viewer, "TransparentGreen", QVector4D(0.12f, 0.85f, 0.25f, 0.45f), BlendMode::Alpha);

    Material* blueMaterial =
        createMaterial(*viewer, "TransparentBlue", QVector4D(0.15f, 0.35f, 0.95f, 0.45f), BlendMode::Alpha);

    if (opaqueMaterial == 0 || redMaterial == 0 || greenMaterial == 0 || blueMaterial == 0) return 1;

    // 后方不透明参考板。
    RenderItem* opaqueItem = createBoxItem(*viewer,
                                           "OpaqueReference",
                                           geometry,
                                           opaqueMaterial,
                                           QVector3D(0.0f, 0.0f, -3.0f),
                                           QVector3D(3.2f, 2.4f, 0.12f));

    // 三层透明薄板。XY 相互重叠，Z 方向前后分离。
    RenderItem* redItem = createBoxItem(*viewer,
                                        "TransparentRed",
                                        geometry,
                                        redMaterial,
                                        QVector3D(-0.65f, 0.30f, -1.2f),
                                        QVector3D(1.75f, 1.55f, 0.10f));

    RenderItem* greenItem = createBoxItem(*viewer,
                                          "TransparentGreen",
                                          geometry,
                                          greenMaterial,
                                          QVector3D(0.0f, -0.15f, 0.0f),
                                          QVector3D(1.75f, 1.55f, 0.10f));

    RenderItem* blueItem = createBoxItem(*viewer,
                                         "TransparentBlue",
                                         geometry,
                                         blueMaterial,
                                         QVector3D(0.65f, 0.30f, 1.2f),
                                         QVector3D(1.75f, 1.55f, 0.10f));

    if (opaqueItem == 0 || redItem == 0 || greenItem == 0 || blueItem == 0) return 1;

    std::vector<Material*> transparentMaterials;
    transparentMaterials.push_back(redMaterial);
    transparentMaterials.push_back(greenMaterial);
    transparentMaterials.push_back(blueMaterial);

    bool alphaBlend = true;
    bool swapped = false;

    statusLabel->setText(statusText(alphaBlend, swapped, alphaSlider->value()));

    QObject::connect(blendButton, &QPushButton::clicked, [&]()
    {
        alphaBlend = !alphaBlend;

        const BlendMode mode = alphaBlend ? BlendMode::Alpha : BlendMode::Opaque;

        for (std::size_t index = 0; index < transparentMaterials.size(); ++index)
            transparentMaterials[index]->setBlendMode(mode);

        statusLabel->setText(statusText(alphaBlend, swapped, alphaSlider->value()));
        viewer->update();
    });

    QObject::connect(swapButton, &QPushButton::clicked, [&]()
    {
        swapped = !swapped;

        if (swapped)
        {
            redItem->transform().setPosition(QVector3D(-0.65f, 0.30f, 1.2f));
            blueItem->transform().setPosition(QVector3D(0.65f, 0.30f, -1.2f));
        }
        else
        {
            redItem->transform().setPosition(QVector3D(-0.65f, 0.30f, -1.2f));
            blueItem->transform().setPosition(QVector3D(0.65f, 0.30f, 1.2f));
        }

        statusLabel->setText(statusText(alphaBlend, swapped, alphaSlider->value()));
        viewer->update();
    });

    QObject::connect(alphaSlider, &QSlider::valueChanged, [&](int value)
    {
        const float alpha = static_cast<float>(value) / 100.0f;

        for (std::size_t index = 0; index < transparentMaterials.size(); ++index)
            setAlpha(transparentMaterials[index], alpha);

        statusLabel->setText(statusText(alphaBlend, swapped, value));
        viewer->update();
    });

    QObject::connect(fitButton, &QPushButton::clicked, [&]()
    {
        viewer->fitItemsToView();
    });

    QObject::connect(resetButton, &QPushButton::clicked, [&]()
    {
        alphaBlend = true;
        swapped = false;

        alphaSlider->setValue(45);

        redMaterial->setBlendMode(BlendMode::Alpha);
        greenMaterial->setBlendMode(BlendMode::Alpha);
        blueMaterial->setBlendMode(BlendMode::Alpha);

        redItem->transform().setPosition(QVector3D(-0.65f, 0.30f, -1.2f));
        greenItem->transform().setPosition(QVector3D(0.0f, -0.15f, 0.0f));
        blueItem->transform().setPosition(QVector3D(0.65f, 0.30f, 1.2f));

        statusLabel->setText(statusText(alphaBlend, swapped, alphaSlider->value()));
        viewer->fitItemsToView();
        viewer->update();
    });

    window.show();

    QTimer::singleShot(0, [&]()
    {
        viewer->fitItemsToView();
    });

    return application.exec();
}