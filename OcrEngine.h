#pragma once

#include <tesseract/baseapi.h>
#include <opencv2/opencv.hpp>
#include <string>

struct TextRegion
{
    std::string text;
    int x, y, width, height;
    float confidence;
};



std::string trim(std::string s) {
    auto start = s.begin();
    while (start != s.end() && std::isspace(*start))
        start++;

    auto end = s.end();
    do {
        end--;
    } while (std::distance(start, end) > 0 && std::isspace(*end));

    return std::string(start, end + 1);
}



class OcrEngine
{
public:
    OcrEngine(const std::string& tessdata, const std::string& lang)
    {
        if (tess_.Init(tessdata.c_str(), lang.c_str()) != 0)
        {
            throw std::runtime_error("Tesseract init failed");
        }
        tess_.SetPageSegMode(tesseract::PageSegMode::PSM_AUTO);
    }

    ~OcrEngine()
    {
        tess_.End();
    }

    // 禁止拷贝（TessBaseAPI 不可拷贝）
    OcrEngine(const OcrEngine&) = delete;
    OcrEngine& operator=(const OcrEngine&) = delete;

    std::vector<TextRegion> detect(const cv::Mat& gray_image, float min_conf = 0.7f, tesseract::PageIteratorLevel lvl = tesseract::PageIteratorLevel::RIL_TEXTLINE)
    {
        std::vector<TextRegion> regions;
        if (gray_image.empty() || gray_image.channels() != 1) return regions;

        cv::Mat img = gray_image.isContinuous() ? gray_image : gray_image.clone();

        // 复用同一个实例，只 SetImage，不重新 Init
        tess_.SetImage(img.data, img.cols, img.rows, 1, img.step);
        tess_.Recognize(nullptr);

        tesseract::ResultIterator* ri = tess_.GetIterator();
        if (!ri) return regions;

        do
        {
            const char* text = ri->GetUTF8Text(lvl);
            if (!text) continue;
            if (strlen(text) == 0) { delete[] text; continue; }

            float conf = ri->Confidence(lvl);
            if (conf < min_conf) { delete[] text; continue; }

            int x1, y1, x2, y2;
            if (!ri->BoundingBox(lvl, &x1, &y1, &x2, &y2))
            {
                delete[] text; continue;
            }
            std::string s_txt = trim(text);

            regions.push_back({ s_txt, x1, y1, x2 - x1, y2 - y1, conf });
            delete[] text;

        } while (ri->Next(lvl));

        delete ri;
        // 可选：tess_.Clear();  // 显式释放内部缓存（非必须）
        return regions;
    }

private:
    tesseract::TessBaseAPI tess_;  // 只初始化一次，长期复用
};






/**
 * @brief 将 TextRegion 绘制到原图上（Clone，不修改输入）。   注意：cv::putText不支持中文
 * @param image          原始 BGR 图像
 * @param regions        OCR 检测到的文字区域
 * @param box_color      框颜色，默认绿色
 * @param text_color     文字颜色，默认红色
 * @param box_thickness  框线宽
 * @param text_scale     文字缩放
 * @param text_thickness 文字线宽
 * @return cv::Mat       绘制后的新图像
 */
inline cv::Mat draw_regions(
    const cv::Mat& image,
    const std::vector<TextRegion>& regions,
    const cv::Scalar& box_color = cv::Scalar(0, 255, 0),
    const cv::Scalar& text_color = cv::Scalar(0, 0, 255),
    int box_thickness = 2,
    double text_scale = 0.5,
    int text_thickness = 1)
{
    // 1. 一次性 Clone，后续全部在 result 上原地绘制
    cv::Mat result = image.clone();
    if (regions.empty() || image.empty()) 
    {
        return result;
    }

    // 2. 预计算文字基线（减少 putText 内部重复计算）
    int baseline = 0;
    cv::Size text_size = cv::getTextSize("A", cv::FONT_HERSHEY_SIMPLEX, text_scale, text_thickness, &baseline);
    const int text_h = text_size.height + baseline;
    const int margin = 4;

    for (const auto& r : regions) 
    {
        // 3. 快速画框：直接计算对角点，避免构造 cv::Rect
        const int x2 = r.x + r.width;
        const int y2 = r.y + r.height;
        cv::rectangle(result, cv::Point(r.x, r.y), cv::Point(x2, y2), box_color, box_thickness);

        // 5. 边界保护：防止文字画到图像外面（顶部越界时画在框下方）
        int ty = r.y - margin;
        if (ty < text_h) 
        {
            ty = y2 + text_h + margin;  // 画在框下方
        }

        // 7. 绘制标签（背景色填充可提升可读性，但会牺牲一点速度，可选）
        std::cout << r.text << std::endl;
        cv::putText(result, r.text, cv::Point(r.x, ty),cv::FONT_HERSHEY_SIMPLEX, text_scale,text_color, text_thickness);
    }

    return result;
}




