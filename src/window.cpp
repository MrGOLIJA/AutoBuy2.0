#include "window.h"
#include "autoBuy.h"
#include <qlineedit.h>
#include <qevent.h>
#include <qregularexpression.h>
#include <qtimer.h>
#include <thread>


Window::Window(QWidget* parent) : QWidget(parent) {
	user = new BuyUser();
	cDB = new DataBase("autobuy.db");
	autoBuy = new AutoBuy(this);
	bot = new BuyBot(user,cDB);

	balance = new QLabel("0");
	currentPrice = new QLabel("0");
	imagePrice = new QLabel();

	buttonstart = new QPushButton("Начать автозакупку");
	buttonInitBot = new QPushButton("Включить тг бота");

	editBalance = new ClickedLineEdit();
	editNick = new ClickedLineEdit();

	editBalance->setText("Введите баланс");
	editNick->setText("Введите свой ник");

	balance->setFixedSize(200, 50);
	currentPrice->setFixedSize(200, 50);

	connect(buttonstart, &QPushButton::clicked, this, &Window::clickedOnButton);
	connect(buttonInitBot, &QPushButton::clicked, this, &Window::clickedBotButton);
	connect(autoBuy, &AutoBuy::Update, this, &Window::updateLabels);

	QGridLayout* gridLayout = new QGridLayout();
	gridLayout->addWidget(imagePrice, 0, 0);
	gridLayout->addWidget(balance,1,0);
	gridLayout->addWidget(currentPrice,2,0);
	gridLayout->addWidget(buttonstart,3,0);
	gridLayout->addWidget(editBalance,3,1);
	gridLayout->addWidget(editNick, 4, 1);
	gridLayout->addWidget(buttonInitBot, 4, 0);

	setLayout(gridLayout);
}

void Window::SetCurrentPrice(const QString& text) {
	this->currentPrice->setText(text);
}

void Window::clickedOnButton() {
	if (editBalance->text() == "Введите баланс") return;
	if (user->chatID == 0) {
		editNick->setText("Подключите бота");
	}
	else {
		cDB->appendUser(user);
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
		QRegularExpression regex("[0-9]");
		QRegularExpressionMatchIterator regIter = regex.globalMatch(editBalance->text());
		QString newBalance;
		bool hasNumber = false;
		while (regIter.hasNext()) {
			QRegularExpressionMatch regMatch = regIter.next();
			newBalance += regMatch.captured();
			hasNumber = true;
		}
		balance->setText(newBalance);
		autoBuy->SetBalance(newBalance.toInt());
		if (hasNumber) {
			this->thread = std::thread([this]() {
				this->autoBuy->start(this);
				});
			bot->onSendMessage("Бот подключен");
		}
		else {
			balance->setText("Введите число");
		}
	}
}

void Window::clickedBotButton() {
	if (editNick->text().isEmpty()) {
		editNick->setText("Введите ваш Ник");
		return;
	}
	if (user->name.empty()) {
		user->name = editNick->text().toStdString();
		bot->startBot();
	}
	else {
		editNick->setText("Уже зарегистрированы");
	}

}

void Window::updateLabels(int currPrice) {
	this->currentPrice->setText(QString::number(currPrice));
	OutputDebugStringA(QString::number(currPrice).toStdString().c_str());
	this->activateWindow();
}

BuyBot* Window::GetBot() {
	return this->bot;
}

DataBase* Window::GetDB() {
	return this->cDB;
}

BuyUser* Window::GetUser() {
	return this->user;
}

QLabel* Window::GetCurrLabel() {
	return this->currentPrice;
}

void Window::finish() {
	autoBuy->stop();
	this->activateWindow();
	if (thread.joinable()) thread.join();
}

void Window::keyPressEvent(QKeyEvent* event) {
	if (event->key() == Qt::Key_Escape) {
		this->finish();
	}
}
