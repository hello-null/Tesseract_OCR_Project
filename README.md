# Tesseract OCR Project

基于 Tesseract 和 OpenCV 实现的光学字符识别小项目，记录学习过程中的问题和解决方法，支持中英文混合识别，提供图像文件识别和摄像头实时识别两种模式。

---

## 🌟 功能特性

- ✅ **图像文件识别** - 支持读取本地图像文件进行OCR识别
- ✅ **摄像头实时识别** - 支持调用摄像头进行实时文字识别
- ✅ **中英文混合识别** - 支持英文和简体中文的混合文本识别
- ✅ **置信度过滤** - 可设置最小置信度阈值过滤低质量识别结果
- ✅ **可视化结果** - 自动绘制识别框和识别文本到图像上

---

## 📋 环境要求

### 系统依赖
| 依赖项 | 版本要求 | 说明 |
| :--- | :--- | :--- |
| **Tesseract** | ≥ 5.5 | OCR 引擎核心库 |
| **OpenCV** | ≥ 4.10.0 | 图像处理库 |
| **CMake** | ≥ 3.10 | 项目构建工具 |
| **Visual Studio** | ≥ 2022 | Windows 平台编译器 |

### 语言数据
- `eng.traineddata` - 英文语言包
- `chi_sim.traineddata` - 简体中文语言包

---

## 📁 项目结构

```
Tesseract_OCR_Project/
├── main.cpp          # 主函数入口
├── OcrEngine.h       # OCR引擎封装类
├── CMakeLists.txt    # CMake配置文件
├── build/            # 编译输出目录
├── tessdata/         # Tesseract语言数据目录
├── test_imgs/        # 测试图像目录
└── run_result/       # 运行结果输出目录
```

---


## 🔧 编译步骤

### 1. 配置环境变量

确保以下路径已配置或在 CMakeLists.txt 中正确设置：

```cmake
# OpenCV 路径（示例）
set(OPENCV_ROOT "D:/OpenCV4.10.0/opencv/build")

# Tesseract 路径（通过 vcpkg 安装）
set(TE_ROOT "F:/SoftWare/vcpkg/vcpkg/installed/x64-windows")
```

### 2. 使用 CMake 生成项目

```bash
# 创建构建目录
mkdir build

# 生成 Visual Studio 项目
cmake -S ./ -B ./build
```

### 3. 手动编译（Visual Studio）

1. 打开生成的 `build/OCRDemo.sln`
2. 选择 Release 配置
3. 点击"生成"菜单 -> "生成解决方案"

---

## 🚀 使用方法

### 1. 图像文件识别

注：OpenCV 4.10.0版本putText函数不支持打印中文。
在 `main.cpp` 中取消注释以下代码：

```cpp
inference_img("../test_imgs/img1.jpg");
```

运行程序后会读取指定图像文件，识别其中的文字并显示结果。

### 2. 摄像头实时识别

在 `main.cpp` 中取消注释以下代码：

```cpp
inference_cap();
```

运行程序后会打开摄像头，实时识别画面中的文字。

### 3. 识别参数说明

| 参数 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `min_conf` | float | 0.75 | 最小置信度阈值，低于此值的结果会被过滤 |
| `lang` | string | "eng+chi_sim" | 识别语言，支持多语言组合 |

---

## 📝 代码说明

### OcrEngine 类

封装了 Tesseract OCR 引擎，提供以下核心方法：

```cpp
// 构造函数：初始化 OCR 引擎
OcrEngine(const std::string& tessdata, const std::string& lang);

// 检测图像中的文字区域
std::vector<TextRegion> detect(
    const cv::Mat& gray_image,      // 输入灰度图像
    float min_conf = 0.7f,          // 最小置信度
    tesseract::PageIteratorLevel lvl = RIL_TEXTLINE  // 识别级别
);
```

### TextRegion 结构体

```cpp
struct TextRegion {
    std::string text;    // 识别到的文字
    int x, y;            // 区域左上角坐标
    int width, height;   // 区域宽高
    float confidence;    // 置信度（0-1）
};
```

### draw_regions 函数

将识别结果绘制到图像上：

```cpp
cv::Mat draw_regions(
    const cv::Mat& image,        // 原始BGR图像
    const std::vector<TextRegion>& regions,  // 识别区域
    const cv::Scalar& box_color = {0,255,0}, // 框颜色（绿色）
    const cv::Scalar& text_color = {0,0,255} // 文字颜色（红色）
);
```

---

## 📊 识别效果

### 测试结果展示

以下是使用本项目进行 OCR 识别的实际效果示例：

| 序号 | 原始图像 | 识别结果 |
| :---: | :---: | :---: |
| 1 | <img src="test_imgs/img1.jpg" width="400" alt="img1"> | <img src="run_result/result1.jpg" width="400" alt="result1"> |
| 2 | <img src="test_imgs/img2.jpg" width="400" alt="img2"> | <img src="run_result/result2.jpg" width="400" alt="result2"> |
| 3 | <img src="test_imgs/img3.jpg" width="400" alt="img3"> | <img src="run_result/result3.jpg" width="400" alt="result3"> |
| 4 | <img src="test_imgs/img4.jpg" width="400" alt="img4"> | <img src="run_result/result4.jpg" width="400" alt="result4"> |
| 5 | <img src="test_imgs/img5.jpg" width="400" alt="img5"> | <img src="run_result/result5.jpg" width="400" alt="result5"> |

### 结果标注说明

识别结果图像中包含以下标注(run_result/目录下的图像并没有标注)：

- 🟢 **绿色框** - 识别到的文字区域边界
- 🔴 **红色文字** - 识别出的文本内容（位于框上方或下方）

> **注意**：由于 `cv::putText` 不支持中文字体，中文识别结果仅在控制台输出，图像上仅显示英文识别结果。

---

## 💡 优化建议

1. **图像预处理**：可以添加二值化、降噪等预处理步骤提高识别准确率
2. **多线程处理**：对于大量图像可以使用多线程加速
3. **GPU加速**：使用 OpenCV 的 GPU 模块加速图像处理
4. **批量处理**：支持批量处理多个图像文件

---

## 📚 参考资料

- [Tesseract OCR GitHub](https://github.com/tesseract-ocr/tesseract)
- [Tesseract 官方文档 - 提高识别质量](https://tesseract-ocr.github.io/tessdoc/ImproveQuality.html#rescaling)
- [Tesseract 官方文档 - 图像处理](https://tesseract-ocr.github.io/tessdoc/ImproveQuality.html#image-processing)
---

## 📄 许可证

本项目仅供学习和研究使用。

---

## 📧 联系方式

如有问题或建议，欢迎提交 Issue 或 PR。

---

*项目基于 Tesseract OCR 和 OpenCV 构建*
