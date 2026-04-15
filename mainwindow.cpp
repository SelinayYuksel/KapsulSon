#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QGridLayout>
#include <QSizePolicy>
#include <QGraphicsDropShadowEffect>
#include "myglwidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setStyleSheet(R"(
/* =========================
   ANA ARKA PLAN
   ========================= */
QMainWindow {
    background-color: #2B2F33;
}

QWidget#centralwidget {
    background-color: #2F3439;
}

/* =========================
   ANA FRAME'LER
   ========================= */
QFrame#cameraFrame,
QFrame#glFrame,
QFrame#logFrame,
QFrame#dataFrame {
    background-color: #3A4046;
    border: 1px solid #F28C28;
    border-radius: 14px;
}

/* Hover'da hafif parlama hissi */
QFrame#cameraFrame:hover,
QFrame#glFrame:hover,
QFrame#logFrame:hover,
QFrame#dataFrame:hover {
    border: 1px solid #FF9A2F;
    background-color: #40474E;
}

/* =========================
   HEADER FRAME'LER
   ========================= */
QFrame#cameraHeaderFrame,
QFrame#glHeaderFrame,
QFrame#logHeaderFrame,
QFrame#dataHeaderFrame {
    background-color: #4A5158;
    border: 1px solid rgba(242, 140, 40, 0.55);
    border-radius: 10px;
}

/* =========================
   BAŞLIKLAR
   ========================= */
QLabel#cameraTitleLabel,
QLabel#glTitleLabel,
QLabel#logTitleLabel,
QLabel#dataTitleLabel {
    color: #F5F5F5;
    font-size: 18px;
    font-weight: 800;
    background: transparent;
    border: none;
    padding-left: 6px;
}

/* Genel label */
QLabel {
    color: #F1F1F1;
    background: transparent;
    border: none;
    font-size: 14px;
    font-weight: 600;
}

/* =========================
   İÇERİK ALANLARI
   ========================= */
QFrame#cameraContentFrame,
QFrame#dataContentFrame {
    background-color: #343A40;
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 10px;
}

QWidget#glPlaceholder {
    background-color: #23282D;
    border: 1px solid rgba(242, 140, 40, 0.45);
    border-radius: 10px;
}

/* Kamera alanı */
QLabel#cameraLabel {
    background-color: #2C3137;
    color: #DADADA;
    border: 1px solid rgba(255,255,255,0.08);
    border-radius: 10px;
    padding: 8px;
}

/* Log alanı */
QTextEdit#logTextEdit {
    background-color: #262B30;
    color: #F1F1F1;
    border: 1px solid rgba(242, 140, 40, 0.35);
    border-radius: 10px;
    padding: 8px;
    font-size: 13px;
    selection-background-color: #F28C28;
    selection-color: white;
}

/* Data içi kartlar */
QFrame#imuFrame,
QFrame#gpsFrame,
QFrame#colorFrame {
    background-color: #2E343A;
    border: 1px solid rgba(242, 140, 40, 0.30);
    border-radius: 10px;
}

QFrame#imuFrame:hover,
QFrame#gpsFrame:hover,
QFrame#colorFrame:hover {
    border: 1px solid rgba(255, 154, 47, 0.65);
    background-color: #343B42;
}

/* Kart başlıkları */
QLabel#imuTitleLabel,
QLabel#gpsTitleLabel,
QLabel#colorTitleLabel {
    color: #F3F3F3;
    font-size: 13px;
    font-weight: 700;
}

/* Kart değerleri */
QLabel#imuValueLabel,
QLabel#gpsValueLabel {
    color: #FFFFFF;
    font-size: 15px;
    font-weight: 700;
}

QLabel#colorValueLabel {
    color: #F28C28;
    font-size: 18px;
    font-weight: 900;
}

/* Butonlar */
QPushButton {
    background-color: #F28C28;
    color: white;
    border: 1px solid #FFB35C;
    border-radius: 10px;
    padding: 8px 14px;
    font-size: 14px;
    font-weight: 800;
}

QPushButton:hover {
    background-color: #FFA23A;
}

QPushButton:pressed {
    background-color: #D97717;
}

/* Scrollbar */
QScrollBar:vertical {
    background: #30363C;
    width: 12px;
    margin: 2px;
    border-radius: 6px;
}

QScrollBar::handle:vertical {
    background: #F28C28;
    min-height: 24px;
    border-radius: 6px;
}

QScrollBar::handle:vertical:hover {
    background: #FF9A2F;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0px;
    background: none;
    border: none;
}

QScrollBar::add-page:vertical,
QScrollBar::sub-page:vertical {
    background: none;
}
)");
    auto applyOrangeGlow = [](QWidget *w, int blur = 28, int spreadX = 0, int spreadY = 0, int alpha = 90) {
        auto *effect = new QGraphicsDropShadowEffect(w);
        effect->setBlurRadius(blur);
        effect->setOffset(spreadX, spreadY);
        effect->setColor(QColor(242, 140, 40, alpha));
        w->setGraphicsEffect(effect);
    };
    applyOrangeGlow(ui->cameraFrame, 24, 0, 0, 70);
    applyOrangeGlow(ui->glFrame, 24, 0, 0, 70);
    applyOrangeGlow(ui->logFrame, 24, 0, 0, 70);
    applyOrangeGlow(ui->dataFrame, 24, 0, 0, 70);
    applyOrangeGlow(ui->imuFrame, 18, 0, 0, 45);
    applyOrangeGlow(ui->gpsFrame, 18, 0, 0, 45);
    applyOrangeGlow(ui->colorFrame, 18, 0, 0, 55);


    // Ana widget gerçekten tüm alanı kaplasın
    ui->centralwidget->setContentsMargins(0, 0, 0, 0);

    // Eski layout varsa kaldır
    if (ui->centralwidget->layout()) {
        delete ui->centralwidget->layout();
    }

    // Dört ana panelin parent'ı centralwidget olsun
    ui->cameraFrame->setParent(ui->centralwidget);
    ui->glFrame->setParent(ui->centralwidget);
    ui->logFrame->setParent(ui->centralwidget);
    ui->dataFrame->setParent(ui->centralwidget);

    // Sabit boyut baskılarını temizle
    auto clearSizeLimits = [](QWidget *w) {
        w->setMinimumSize(0, 0);
        w->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    };

    clearSizeLimits(ui->cameraFrame);
    clearSizeLimits(ui->glFrame);
    clearSizeLimits(ui->logFrame);
    clearSizeLimits(ui->dataFrame);

    clearSizeLimits(ui->cameraContentFrame);
    clearSizeLimits(ui->glPlaceholder);
    clearSizeLimits(ui->logTextEdit);
    clearSizeLimits(ui->dataContentFrame);

    // Ana grid
    QGridLayout *mainLayout = new QGridLayout(ui->centralwidget);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setHorizontalSpacing(10);
    mainLayout->setVerticalSpacing(10);

    mainLayout->addWidget(ui->cameraFrame, 0, 0);
    mainLayout->addWidget(ui->glFrame,     0, 1);
    mainLayout->addWidget(ui->logFrame,    1, 0);
    mainLayout->addWidget(ui->dataFrame,   1, 1);

    // Kamera daha geniş olsun
    mainLayout->setColumnStretch(0, 5);
    mainLayout->setColumnStretch(1, 2);

    // Üst satır biraz daha büyük olsun
    mainLayout->setRowStretch(0, 3);
    mainLayout->setRowStretch(1, 2);

    glWidget = new MyGLWidget(this);

    auto *glLayout = new QGridLayout(ui->glPlaceholder);
    glLayout->setContentsMargins(0, 0, 0, 0);
    glLayout->addWidget(glWidget);

    glWidget->loadModel("/home/selinay/ProjeSon/models/turret.obj");
    glWidget->setRotation(0.0f, 0.0f, 0.0f);

    this->showMaximized();
}




MainWindow::~MainWindow()
{
    delete ui;
}
