#pragma once
#include "tgbot/tgbot.h"
#include "DataBase.h"


using namespace TgBot;

class MessageManager
{
public:
	MessageManager(Bot* bot,DataBase* db,BuyUser* user);
private:
	Bot* bot;
	DataBase* cDB;
	BuyUser* user;
	int64_t messageID;
	int64_t chatID;
	std::shared_ptr<InlineKeyboardMarkup> keyboard;
	std::shared_ptr<InlineKeyboardButton> buttonBack;
	void setupCommand();
	void helpCommand(Message::Ptr message);
	void avgCommand(Message::Ptr message);
	void countBuyCommand(Message::Ptr message);
	void startCommand(Message::Ptr message);

	void callbackData(CallbackQuery::Ptr query);
};

