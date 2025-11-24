#include "OCR.h"
OCR::OCR() {
	pTessBaseApi = new TessBaseAPI();
	pTessBaseApi->Init("./tessdata", "eng");
}

int OCR::readScreen(RECT rect,Type type) {
	const char file[MAX_PATH] = "temp.bmp";
	HWND hWnd = GetDesktopWindow();
	HDC hdc = GetDC(hWnd);
    HDC hdcMem = CreateCompatibleDC(hdc);
	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	BITMAPFILEHEADER bmpFileHeader = { 0 };
	BITMAPINFOHEADER bmpInfoHeader = { 0 };

	int stride = (width * 3 + 3) & ~3;

	bmpFileHeader.bfType = 0x4d42;
    bmpFileHeader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + (stride * height);
	bmpFileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

	bmpInfoHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfoHeader.biWidth = width;
	bmpInfoHeader.biHeight = height;
	bmpInfoHeader.biPlanes = 1;
	bmpInfoHeader.biBitCount = 24;
	bmpInfoHeader.biCompression = BI_RGB;
	bmpInfoHeader.biSizeImage = stride*height;
	bmpInfoHeader.biXPelsPerMeter = 0;
	bmpInfoHeader.biYPelsPerMeter = 0;
	bmpInfoHeader.biClrUsed = 0;
	bmpInfoHeader.biClrImportant = 0;
	BYTE* pixels = new BYTE[stride * height];
    HBITMAP hBitmap = CreateCompatibleBitmap(hdc, width, height);
    SelectObject(hdcMem, hBitmap);
    BitBlt(hdcMem, 0, 0, width, height, hdc, rect.left, rect.top, SRCCOPY);
    BITMAPINFO bi = { 0 };
    bi.bmiHeader = bmpInfoHeader;
    GetDIBits(hdcMem, hBitmap, 0, height, pixels, &bi, DIB_RGB_COLORS);

    std::ofstream ofile(file, std::ios::binary);
    if (!ofile.is_open()) terminate();

    ofile.write((char*)&bmpFileHeader, sizeof(BITMAPFILEHEADER));
    ofile.write((char*)&bmpInfoHeader, sizeof(BITMAPINFOHEADER));
    ofile.write((char*)pixels, stride * height);
    ofile.close();

    delete[] pixels;
    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(hWnd, hdc);

    Pix* pix = pixRead(file);
    if (!pix) {
        printf("Failed to read image file\n");
        return -1;
    }

    pTessBaseApi->SetImage(pix);
    std::string text = pTessBaseApi->GetUTF8Text();
    printf("Text %s\n", text.c_str());
    if (type == Type::Price) {
        const std::regex reg(R"(\d{3,})");
        std::smatch match;
        if (std::regex_search(text, match, reg)) {
            pixDestroy(&pix);
            auto text = match[0].str();
            text.erase(std::remove(text.begin(), text.end(), ' '), text.end());
            if (text.length() > 3) text = text.substr(0, 3);
            int number = std::stoi(text);
            printf("Number %d\n", number);
            return number;
        }
    }
    else {
        const std::regex reg(R"(\d+)");
        std::smatch match;
        if (std::regex_search(text, match, reg)) {
            pixDestroy(&pix);
            auto text = match[0].str();
            text.erase(std::remove(text.begin(), text.end(), ' '), text.end());
            int number = std::stoi(text);
            printf("Number %d\n", number);
            return number;
        }
    }
    pixDestroy(&pix);
    return 0;
}