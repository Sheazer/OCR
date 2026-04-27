#include "OCRAgent.hpp"

OCRAgent::OCRAgent() : m_api(new tesseract::TessBaseAPI()) {}

OCRAgent::~OCRAgent() {
    m_api->End();
    delete m_api;
}

std::string OCRAgent::extractText(const std::string& imagePath, const std::string& lang) {
    if (m_api->Init(NULL, lang.c_str())) {
        return "Error: Could not initialize Tesseract.";
    }

    Pix* image = pixRead(imagePath.c_str());
    if (!image) return "Error: Could not open image file.";

    m_api->SetImage(image);
    char* outText = m_api->GetUTF8Text();
    std::string result(outText);

    delete[] outText;
    pixDestroy(&image);
    return result;
}