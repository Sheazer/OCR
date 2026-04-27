#pragma once
#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <memory>
#include "OCRAgent.hpp"
#include <QLabel>
#include <QScrollArea>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QClipboard>
#include <QProgressBar>

class MainWindow : public QMainWindow {
    Q_OBJECT

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void handleLoadButton();

private:
    void setupUi();
    void processImage(const QString& path);

    QLabel* m_imageDisplay; // Новое поле для картинки
    QTextEdit* m_textDisplay;
    QProgressBar* m_progressBar;
    QPushButton* m_loadBtn;
    QPushButton* m_copyBtn;
    std::unique_ptr<OCRAgent> m_ocr; // Используем умный указатель
};