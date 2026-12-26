#include "MessageManager.h"
#include "BuyUser.h"

MessageManager::MessageManager(Bot* bot,DataBase* db,BuyUser* user ) {
	this->user = user;
	this->cDB = db;
	this->bot = bot;
	setupCommand();
}

void MessageManager::setupCommand() {
	this->keyboard = std::make_shared<InlineKeyboardMarkup>();
	this->buttonBack = std::make_shared<InlineKeyboardButton>();
	buttonBack->text = "Назад";
	buttonBack->callbackData = "Back";
	std::vector<TgBot::InlineKeyboardButton::Ptr> row;
	row.push_back(buttonBack);
	keyboard->inlineKeyboard.push_back(row);

	bot->getEvents().onCommand("start", [this](Message::Ptr message) {
		this->chatID = message->chat->id;
		this->startCommand(message);
		});
	bot->getEvents().onCommand("help", [this](Message::Ptr message) {
		this->chatID = message->chat->id;
		this->helpCommand(message);
		});
	bot->getEvents().onCommand("avg", [this](Message::Ptr message) {
		this->chatID = message->chat->id;
		this->avgCommand(message);
		});
	bot->getEvents().onCommand("count", [this](Message::Ptr message) {
		this->chatID = message->chat->id;
		this->countBuyCommand(message);
		});
	bot->getEvents().onCallbackQuery([this](CallbackQuery::Ptr query) {
		this->callbackData(query);
		});
}

void MessageManager::startCommand(Message::Ptr message) {
	auto mes = bot->getApi().sendMessage(this->chatID, "Доступны команды\n/help\n/avg\n/count\n", false, 0, nullptr);
	this->messageID = mes->messageId;
}

void MessageManager::helpCommand(Message::Ptr message) {
	if (this->messageID != 0) {
		bot->getApi().deleteMessage(this->chatID, this->messageID);
		bot->getApi().deleteMessage(this->chatID, message->messageId);
	}

	auto mes = bot->getApi().sendMessage(this->chatID, "Помощь\n", false, 0, this->keyboard);
	this->messageID = mes->messageId;
}

void MessageManager::avgCommand(Message::Ptr message) {
	if (this->messageID != 0) {
		bot->getApi().deleteMessage(this->chatID, this->messageID);
		bot->getApi().deleteMessage(this->chatID, message->messageId);
	}
	auto data = cDB->getDataDB("SELECT ROUND(AVG(price),2) FROM users WHERE name = ?", this->user->name);
	auto avg = data.first().toFloat();
	auto mes = bot->getApi().sendMessage(this->chatID, QString::number(avg).toStdString(), false, 0, this->keyboard);
	this->messageID = mes->messageId;
}

void MessageManager::countBuyCommand(Message::Ptr message) {
	if (this->messageID != 0) {
		bot->getApi().deleteMessage(this->chatID, this->messageID);
		bot->getApi().deleteMessage(this->chatID, message->messageId);
	}
	auto data = cDB->getDataDB("SELECT COUNT(count) FROM users WHERE name = ?", this->user->name);
	auto count = data.first().toInt();
	auto mes = bot->getApi().sendMessage(this->chatID, QString::number(count).toStdString(), false, 0, this->keyboard);
	this->messageID = mes->messageId;
}

void MessageManager::callbackData(CallbackQuery::Ptr query) {
	if (query->data == "Back") {
		bot->getApi().deleteMessage(this->chatID, this->messageID);
		startCommand(query->message);
	}
	bot->getApi().answerCallbackQuery(query->id);
}