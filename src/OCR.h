#pragma once
#include <windows.h>
#include <qstring.h>
#include <regex>
#include <iostream>
#include <fstream>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <tesseract/capi.h>


enum class Type { Price, Count };

class OCR {
private:
	TessBaseAPI *pTessBaseApi;
public:
	OCR();
	int readScreen(RECT rect,Type type);
};

