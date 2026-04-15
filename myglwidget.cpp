#include "myglwidget.h"

#include <QDebug>
#include <limits>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif

MyGLWidget::MyGLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
}

bool MyGLWidget::loadModel(const QString &filePath)
{
    triangles.clear();

    Assimp::Importer importer;

    const aiScene *scene = importer.ReadFile(
        filePath.toStdString(),
        aiProcess_Triangulate |
            aiProcess_JoinIdenticalVertices |
            aiProcess_GenSmoothNormals |
            aiProcess_PreTransformVertices
        );

    if (!scene || !scene->HasMeshes()) {
        qDebug() << "Model yüklenemedi:" << filePath;
        qDebug() << "Assimp hata:" << importer.GetErrorString();
        return false;
    }

    for (unsigned int m = 0; m < scene->mNumMeshes; ++m) {
        aiMesh *mesh = scene->mMeshes[m];
        if (!mesh || !mesh->HasFaces() || !mesh->HasPositions())
            continue;

        for (unsigned int f = 0; f < mesh->mNumFaces; ++f) {
            const aiFace &face = mesh->mFaces[f];
            if (face.mNumIndices != 3)
                continue;

            Triangle t;

            for (int i = 0; i < 3; ++i) {
                unsigned int idx = face.mIndices[i];
                aiVector3D p = mesh->mVertices[idx];
                aiVector3D n = mesh->HasNormals()
                                   ? mesh->mNormals[idx]
                                   : aiVector3D(0.0f, 1.0f, 0.0f);

                VertexData vd;
                vd.pos = QVector3D(p.x, p.y, p.z);
                vd.normal = QVector3D(n.x, n.y, n.z);

                if (i == 0) t.v1 = vd;
                if (i == 1) t.v2 = vd;
                if (i == 2) t.v3 = vd;
            }

            triangles.push_back(t);
        }
    }

    computeBoundsAndScale();

    qDebug() << "Model yüklendi. Üçgen sayısı:" << triangles.size();
    qDebug() << "Model center:" << modelCenter << " scale:" << modelScale;

    update();
    return !triangles.empty();
}

void MyGLWidget::computeBoundsAndScale()
{
    if (triangles.empty()) {
        modelCenter = QVector3D(0, 0, 0);
        modelScale = 1.0f;
        return;
    }

    QVector3D minV(
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max(),
        std::numeric_limits<float>::max()
        );

    QVector3D maxV(
        -std::numeric_limits<float>::max(),
        -std::numeric_limits<float>::max(),
        -std::numeric_limits<float>::max()
        );

    auto updateBounds = [&](const QVector3D &v) {
        minV.setX(std::min(minV.x(), v.x()));
        minV.setY(std::min(minV.y(), v.y()));
        minV.setZ(std::min(minV.z(), v.z()));

        maxV.setX(std::max(maxV.x(), v.x()));
        maxV.setY(std::max(maxV.y(), v.y()));
        maxV.setZ(std::max(maxV.z(), v.z()));
    };

    for (const Triangle &t : triangles) {
        updateBounds(t.v1.pos);
        updateBounds(t.v2.pos);
        updateBounds(t.v3.pos);
    }

    modelCenter = (minV + maxV) * 0.5f;

    QVector3D size = maxV - minV;
    float maxDim = std::max(size.x(), std::max(size.y(), size.z()));

    if (maxDim < 0.0001f)
        modelScale = 1.0f;
    else
        modelScale = 4.0f / maxDim; // modeli sahneye sığdır
}

void MyGLWidget::setRotation(float yawDeg, float pitchDeg, float rollDeg)
{
    yaw = yawDeg;
    pitch = pitchDeg;
    roll = rollDeg;
    update();
}

void MyGLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    // Ana ışık
    const GLfloat light0Pos[]     = { 8.0f, 10.0f, 12.0f, 1.0f };
    const GLfloat light0Ambient[] = { 0.16f, 0.16f, 0.18f, 1.0f };
    const GLfloat light0Diffuse[] = { 0.95f, 0.90f, 0.88f, 1.0f };
    const GLfloat light0Spec[]    = { 0.55f, 0.50f, 0.45f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, light0Pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  light0Ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  light0Diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0Spec);

    // Dolgu ışığı
    const GLfloat light1Pos[]     = { -6.0f, 4.0f, -8.0f, 1.0f };
    const GLfloat light1Ambient[] = { 0.05f, 0.05f, 0.06f, 1.0f };
    const GLfloat light1Diffuse[] = { 0.25f, 0.28f, 0.32f, 1.0f };
    const GLfloat light1Spec[]    = { 0.10f, 0.10f, 0.12f, 1.0f };

    glLightfv(GL_LIGHT1, GL_POSITION, light1Pos);
    glLightfv(GL_LIGHT1, GL_AMBIENT,  light1Ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  light1Diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1Spec);

    const GLfloat matSpec[] = { 0.30f, 0.30f, 0.30f, 1.0f };
    const GLfloat shininess[] = { 28.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, shininess);

    glClearColor(0.12f, 0.13f, 0.15f, 1.0f);
}

void MyGLWidget::resizeGL(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    projection.setToIdentity();
    projection.perspective(38.0f, float(w) / float(h), 0.1f, 500.0f);
}

void MyGLWidget::drawBackground()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glBegin(GL_QUADS);

    // üst taraf
    glColor3f(0.36f, 0.40f, 0.44f);
    glVertex2f(-1.0f,  1.0f);
    glVertex2f( 1.0f,  1.0f);

    // alt taraf
    glColor3f(0.12f, 0.13f, 0.15f);
    glVertex2f( 1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);

    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void MyGLWidget::drawFloor()
{
    glDisable(GL_LIGHTING);

    glColor4f(0.25f, 0.27f, 0.30f, 1.0f);

    glBegin(GL_QUADS);
    glVertex3f(-8.0f, -2.2f, -8.0f);
    glVertex3f( 8.0f, -2.2f, -8.0f);
    glVertex3f( 8.0f, -2.2f,  8.0f);
    glVertex3f(-8.0f, -2.2f,  8.0f);
    glEnd();

    // hafif grid çizgileri
    glColor3f(0.35f, 0.38f, 0.42f);
    glBegin(GL_LINES);
    for (float i = -8.0f; i <= 8.0f; i += 1.0f) {
        glVertex3f(i, -2.19f, -8.0f);
        glVertex3f(i, -2.19f,  8.0f);

        glVertex3f(-8.0f, -2.19f, i);
        glVertex3f( 8.0f, -2.19f, i);
    }
    glEnd();

    glEnable(GL_LIGHTING);
}

void MyGLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    drawBackground();

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(projection.constData());

    QMatrix4x4 modelView;
    modelView.translate(0.0f, -0.6f, -12.0f);

    drawFloor();

    // sahne açısı
    modelView.rotate(-18.0f, 1.0f, 0.0f, 0.0f);
    modelView.rotate(32.0f,  0.0f, 1.0f, 0.0f);

    // IMU hareketi
    modelView.rotate(yaw,   0.0f, 1.0f, 0.0f);
    modelView.rotate(pitch, 1.0f, 0.0f, 0.0f);
    modelView.rotate(roll,  0.0f, 0.0f, 1.0f);

    modelView.scale(modelScale);
    modelView.translate(-modelCenter);

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(modelView.constData());

    drawLoadedModel();
}

void MyGLWidget::drawLoadedModel()
{
    glColor3f(0.62f, 0.64f, 0.68f);

    glBegin(GL_TRIANGLES);
    for (const Triangle &t : triangles) {
        glNormal3f(t.v1.normal.x(), t.v1.normal.y(), t.v1.normal.z());
        glVertex3f(t.v1.pos.x(), t.v1.pos.y(), t.v1.pos.z());

        glNormal3f(t.v2.normal.x(), t.v2.normal.y(), t.v2.normal.z());
        glVertex3f(t.v2.pos.x(), t.v2.pos.y(), t.v2.pos.z());

        glNormal3f(t.v3.normal.x(), t.v3.normal.y(), t.v3.normal.z());
        glVertex3f(t.v3.pos.x(), t.v3.pos.y(), t.v3.pos.z());
    }
    glEnd();
}
