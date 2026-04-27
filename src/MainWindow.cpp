#include "MainWindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMimeData>
#include <QApplication> 
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_ocr(std::make_unique<OCRAgent>()) {
    setupUi();
}

void MainWindow::setupUi() {
    setAcceptDrops(true); // РАЗРЕШАЕМ DRAG & DROP ДЛЯ ОКНА

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(centralWidget);

    // Левая панель
    auto *leftPanel = new QWidget(this);
    auto *leftLayout = new QVBoxLayout(leftPanel);
    m_loadBtn = new QPushButton("📸 Open or Drag Image", this);
    m_imageDisplay = new QLabel("Drop image here", this);
    m_imageDisplay->setAlignment(Qt::AlignCenter);
    m_imageDisplay->setStyleSheet("border: 2px dashed #555; background-color: #222; border-radius: 10px;");
    
    leftLayout->addWidget(m_loadBtn);
    leftLayout->addWidget(m_imageDisplay, 1);

    // Правая панель
    auto *rightPanel = new QWidget(this);
    auto *rightLayout = new QVBoxLayout(rightPanel);
    
    m_copyBtn = new QPushButton("📋 Copy Text", this);
    m_copyBtn->setEnabled(false); // Выключена, пока нет текста
    
    m_textDisplay = new QTextEdit(this);
    m_progressBar = new QProgressBar(this);
    m_progressBar->setVisible(false);
    m_progressBar->setTextVisible(false);
    m_progressBar->setMaximum(0); // Бесконечная анимация (spinner mode)

    rightLayout->addWidget(new QLabel("📄 Result:"));
    rightLayout->addWidget(m_textDisplay);
    rightLayout->addWidget(m_progressBar);
    rightLayout->addWidget(m_copyBtn);

    mainLayout->addWidget(leftPanel, 1);
    mainLayout->addWidget(rightPanel, 1);

    // Стиль (дополняем)
    this->setStyleSheet(R"(
        QMainWindow { background-color: #1e1e1e; }
        QLabel { color: #aaa; font-size: 13px; }
        QPushButton { background-color: #3e3e42; color: white; padding: 8px; border-radius: 4px; border: 1px solid #555; }
        QPushButton:hover { background-color: #505050; }
        QProgressBar { background-color: #2d2d2d; border: none; height: 4px; }
        QProgressBar::chunk { background-color: #0078d4; }
    )");

    setCentralWidget(centralWidget);
    resize(1000, 650);

    // Коннекты
    connect(m_loadBtn, &QPushButton::clicked, this, &MainWindow::handleLoadButton);
    connect(m_copyBtn, &QPushButton::clicked, [this](){
        QApplication::clipboard()->setText(m_textDisplay->toPlainText());
        m_copyBtn->setText("✅ Copied!");
    });
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent *event) {
    QString path = event->mimeData()->urls().first().toLocalFile();
    processImage(path);
}

void MainWindow::handleLoadButton() {
    QString path = QFileDialog::getOpenFileName(this, "Open Image", "", "Images (*.png *.jpg *.jpeg)");
    if (!path.isEmpty()) processImage(path);
}

void MainWindow::processImage(const QString& path) {
    // 1. Показываем картинку
    QPixmap pix(path);
    m_imageDisplay->setPixmap(pix.scaled(m_imageDisplay->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    // 2. Включаем индикатор загрузки
    m_progressBar->setVisible(true);
    m_textDisplay->setPlainText("🤖 OCR in progress...");
    m_copyBtn->setEnabled(false);
    m_copyBtn->setText("📋 Copy Text");

    // Даем Qt обновить UI перед тяжелой задачей
    QApplication::processEvents();

    // 3. Распознавание
    std::string result = m_ocr->extractText(path.toStdString());

    // 4. Завершение
    m_textDisplay->setPlainText(QString::fromUtf8(result.c_str()));
    m_progressBar->setVisible(false);
    m_copyBtn->setEnabled(!result.empty());
}