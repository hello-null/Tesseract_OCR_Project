#include <tesseract/baseapi.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <filesystem>
#include <Windows.h>
#include "./OcrEngine.h"



void inference_img(const std::string& path = "../test_imgs/img1.jpg")
{
    // 1. 使用OpenCV读取图像
    cv::Mat image = cv::imread(path);
    if (image.empty())
    {
        std::cout << "Error reading image" << std::endl;
        return ;
    }

    OcrEngine ocr("../tessdata", "eng+chi_sim");

    // 2. 图像预处理：转为灰度图
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    std::vector<TextRegion> regions = ocr.detect(gray, 0.75f, tesseract::PageIteratorLevel::RIL_TEXTLINE);

    cv::Mat show = draw_regions(image, regions);

    cv::imshow("IMG", show);
    cv::waitKey(0);
}


void inference_cap()
{
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) return;

    OcrEngine ocr("../tessdata", "eng");

    cv::Mat frame, gray, show;
    std::vector<TextRegion> regions;

    while (true)
    {
        cap >> frame;
        if (frame.empty()) continue;

        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        regions = ocr.detect(gray, 0.3f);
        show = draw_regions(frame, regions);

        cv::imshow("result", show);

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
}




int main() 
{
    system("chcp 65001");
    std::filesystem::path currentPath = std::filesystem::current_path();
    std::cout << "current path: " << currentPath << std::endl;

    //inference_cap();
    
    //inference_img("../test_imgs/img1.jpg");


    return 0;
}