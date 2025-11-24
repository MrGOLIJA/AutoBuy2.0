#pragma once

struct Deal {
	int balance;
	int price;
	int count;
};

struct BuyUser {
	std::string name;
	int64_t chatID;
	Deal deal;
	BuyUser() : name(""), chatID(0), deal({ 0,0,0 }) {};
};