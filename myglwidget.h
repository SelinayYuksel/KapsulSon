#ifndef MYGLWIDGET_H
#define MYGLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMatrix4x4>
#include <QVector3D>
#include <QString>
#include <vector>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class MyGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit MyGLWidget(QWidget *parent = nullptr);

    bool loadModel(const QString &filePath);
    void setRotation(float yawDeg, float pitchDeg, float rollDeg);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    struct VertexData
    {
        QVector3D pos;
        QVector3D normal;
    };

    struct Triangle
    {
        VertexData v1;
        VertexData v2;
        VertexData v3;
    };

    std::vector<Triangle> triangles;
    QMatrix4x4 projection;

    float yaw = 0.0f;
    float pitch = 0.0f;
    float roll = 0.0f;

    QVector3D modelCenter = QVector3D(0, 0, 0);
    float modelScale = 1.0f;

    void drawBackground();
    void drawFloor();
    void drawLoadedModel();
    void computeBoundsAndScale();
};

#endif
