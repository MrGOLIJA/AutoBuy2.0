#pragma once
#include <sqlite3.h>
#include <string>
#include <qsqldatabase.h>
#include <qsqlquery.h>

extern struct BuyUser;

class DataBase
{
private:
	QSqlDatabase db;
	QSqlQuery query;
	void CreateTable();
	template<typename... T>
	void prepareDB(const std::string& req, T&&... t) {
		query.prepare(QString::fromStdString(req));
		auto addBind = [this](auto&& arg) {
			query.addBindValue(QVariant::fromValue(std::forward<decltype(arg)>(arg)));
			};
		(addBind(std::forward<T>(t)), ...);
		query.exec();
	}
public:
	QSqlDatabase GetDB();
	void appendUser(BuyUser* user);

	template<typename... T>
	bool existValueDB(const std::string& req, T&&... t) {
		prepareDB(req, std::forward<T>(t)...);
		bool next = query.next();
		return next;
	}

	template<typename... T>
	QVector<QVariant> getDataDB(const std::string& req, T&&... t) {
		QVector<QVariant> result;
		prepareDB(req, std::forward<T>(t)...);
		while (query.next()) {
			result.emplace_back(query.value(0));
		}
		return result;
	}

	template<typename... T>
	void addDataDB(const std::string& req, T&&... t) {
		prepareDB(req, std::forward<T>(t)...);
	}

	DataBase(std::string nameDB);
	~DataBase();
};


