#include "DataBase.h"
#include "BuyBot.h"
#include <qsqlerror.h>

DataBase::DataBase(std::string nameDB){
	db = QSqlDatabase::addDatabase("QSQLITE");
	db.setDatabaseName(QString::fromStdString(nameDB));
	if (db.open()) {
		query = QSqlQuery(db);
		CreateTable();
	}
}
DataBase::~DataBase() {
	db.close();
}

void DataBase::CreateTable() {
	query.exec(R"(CREATE TABLE IF NOT EXISTS users(
			id INTEGER PRIMARY KEY AUTOINCREMENT,
			name TEXT,
			chatID INTEGER,
			balance INTEGER,
			price INTEGER,
			count INTEGER);)");
}

QSqlDatabase DataBase::GetDB() {
	return db;
}

void DataBase::appendUser(BuyUser* user) {
	prepareDB(R"(INSERT INTO users (name,chatID,balance,price,count) VALUES (?,?,?,?,?))",
		user->name, user->chatID, user->deal.balance, user->deal.price, user->deal.count);
}

