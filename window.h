#pragma once
#include <atomic>
#include <thread>
#include <qwidget.h>
#include <qapplication.h>
#include <qclipboard.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qgridlayout.h>
#include <ClickedLineEdit.h>
#include "BuyBot.h"
#include "DataBase.h"

class AutoBuy;

class Window : public QWidget
{
	Q_OBJECT
private:
	std::thread thread;
	DataBase* cDB;
	BuyBot* bot;
	BuyUser* user;
	AutoBuy* autoBuy;
	QGridLayout layout;
	QPushButton* buttonstart;
	QPushButton* buttonInitBot;
	QLabel* imagePrice;
	QLabel* balance;
	QLabel* currentPrice;
	ClickedLineEdit* editBalance;
	ClickedLineEdit* editNick;
protected:
	void keyPressEvent(QKeyEvent* event) override;
public:
	void finish();
	Window(QWidget* parent = nullptr);
	void SetCurrentPrice(const QString& text);
	BuyBot* GetBot();
	DataBase* GetDB();
	BuyUser* GetUser();
	QLabel* GetCurrLabel();
public slots:
	void clickedBotButton();
	void clickedOnButton();
	void updateLabels(int currPrice);
};

