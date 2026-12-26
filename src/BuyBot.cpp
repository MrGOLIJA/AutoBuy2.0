#include "BuyBot.h"
#include "DataBase.h"
#include <cstdlib>
#include <stdexcept>

BuyBot::BuyBot(BuyUser* user,DataBase* db) {
	this->cDB = db;
	this->user = user;
	const char* token = std::getenv("TELEGRAM_BOT_TOKEN");
	if (!token || !*token) {
		throw std::runtime_error("Не задана переменная окружения TELEGRAM_BOT_TOKEN");
	}
	bot = new Bot(token);
	manager = new MessageManager(bot,db,user);
}

BuyBot::~BuyBot() {
	stopBot();
	delete bot;
}

void BuyBot::startBot() {
	if (!bot) return;
	stopFlag = false;
	if (cDB->existValueDB(R"(SELECT name FROM users WHERE name = ?)", QString::fromStdString(user->name))) {
		auto temp = cDB->getDataDB(R"(SELECT chatID FROM users WHERE name = ?)", QString::fromStdString(user->name));
		if (temp.isEmpty())return;
		this->ChatID = temp.first().toInt();
		user->chatID = this->ChatID;
	}
	bot->getEvents().onAnyMessage([this](Message::Ptr message) {	
		if (message->chat && message->chat->id != 0 && user->chatID == 0) {
			this->ChatID = message->chat->id;
			user->chatID = this->ChatID;
			cDB->addDataDB(R"(INSERT INTO users(chatID,name) VALUES (?,?))", user->chatID, QString::fromStdString(user->name));
		}
	});
	botThread = std::thread([this]() {
		TgLongPoll longPoll(*bot);
		while (!stopFlag) {
			longPoll.start();
		}
	});
}



void BuyBot::stopBot() {
	stopFlag = true;
	if (botThread.joinable()) {
		botThread.join();
	}                                           
}

void BuyBot::onSendMessage(const std::string& message) {
	if (ChatID == 0) return;
	bot->getApi().sendMessage(this->ChatID,message);
}
