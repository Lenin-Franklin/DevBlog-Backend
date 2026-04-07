#pragma once
#include <string>
#include <vector>
#include <libpq-fe.h>

class Database {

public:

	Database(const std::string& connStr);

	~Database();

	bool connect();

	std::vector<std::vector<std::string>> executeQuery(const std::string& query);

	bool executeNonQuery(const std::string& query);

private:

	std::string connectionString;

	PGconn* conn;
};