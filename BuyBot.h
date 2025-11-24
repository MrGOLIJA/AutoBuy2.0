#pragma once
#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS
#include <tgbot/tgbot.h>
#include "DataBase.h"
#include "BuyUser.h"
#include "MessageManager.h"

using namespace TgBot;

class BuyBot
{
private:
	int64_t ChatID;
	Bot* bot;
	DataBase* cDB;
	BuyUser* user;
	MessageManager* manager;
	std::thread botThread;
	std::atomic<bool> stopFlag{ false };
	
public:
	BuyBot(BuyUser* user, DataBase* db);
	~BuyBot();
	void startBot();
	void stopBot();
	bool isInint() { return ChatID != 0; };
	void onSendMessage(const std::string& message);
};

