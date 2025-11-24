#pragma once
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <windows.h>
#include <conio.h>
#include <QObject.h>
#include "OCR.h"
#include "BuyBot.h"

class Window;

class AutoBuy : public QObject{
	Q_OBJECT
private:
	std::atomic<bool> endFlag = false;
	OCR ocr;
	int balance;
	int averagePrice;
	void moveAndClick(POINT pointToMove);
	void pasteCount(int count);
	void updateList();
	void buyItem(int price, int count);
	void pasteText(const QString& text);
public:
	AutoBuy(QObject* parent = nullptr) : QObject(parent) {}
	void start(Window* window);
	void stop();
	void SetBalance(int balance);
	int GetAveragePrice();
	void SetAvaragePrice(int price);
signals:
	void Update(int currPrice);
};
