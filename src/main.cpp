#include <iostream>
#include "database/Database.h"

int main() {

	Database db("dbname=social_backend user=postgres password=Jojo1308%! host=localhost port=5432");

	if (!db.connect()) {

		return 1;
	}

	auto rows = db.executeQuery("SELECT * FROM users");

	for (const auto& row : rows) {

		for(const auto& col:row){

			std::cout << col << " | ";

		}

		std::cout << std::endl;
	}

	return 0;
}