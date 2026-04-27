#pragma once
#include <string>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

class OCRAgent {
public:
    OCRAgent();
    ~OCRAgent();
    
    // Возвращает текст из файла или текст ошибки
    std::string extractText(const std::string& imagePath, const std::string& lang = "rus+eng");

private:
    tesseract::TessBaseAPI* m_api;
};