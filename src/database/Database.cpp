#include "Database.h"
#include <iostream>

Database::Database(const std::string& connStr) : connectionString(connStr), conn(nullptr) {}

Database::~Database() {

	if (conn) {

		PQfinish(conn);
	}
}

bool Database::connect() {

	conn = PQconnectdb(connectionString.c_str());

	if (PQstatus(conn) != CONNECTION_OK)
	{

		std::cerr << "Connection to database failed: " << PQerrorMessage(conn) << std::endl;

		return false;
	}

	std::cout << "Connectio to database succeeded" << std::endl;

	return true;
}

std::vector<std::vector<std::string>> Database::executeQuery(const std::string& query) {

	std::vector<std::vector<std::string>> results;

	PGresult* res = PQexec(conn, query.c_str());

	if(PQresultStatus(res)!=PGRES_TUPLES_OK)
	{

		std::cerr << "Query failed: " << PQerrorMessage(conn) << std::endl;

		PQclear(res);

		return results;
	}

	int rows = PQntuples(res);

	int cols = PQnfields(res);

	for (int i = 0; i < rows; ++i) {

		std::vector<std::string> row;

		for(int j=0;j<cols;++j){

			row.push_back(PQgetvalue(res, i, j));
		}

		results.push_back(row);
	}

	PQclear(res);

	return results;
}

bool Database::executeNonQuery(const std::string& query) {

	PGresult* res = PQexec(conn, query.c_str());

	if (PQresultStatus(res) != PGRES_COMMAND_OK) {

		std::cerr << "Execution failed: "<<PQerrorMessage(conn) << std::endl;

		PQclear(res);

		return false;
	}

	PQclear(res);

	return true;
}