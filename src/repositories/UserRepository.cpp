#include "UserRepository.h"

UserRepository::UserRepository(Database& db) : db(db){}

std::optional<User> UserRepository::getUserById(int id) {

	std::string query = "SELECT id, name, email, created_at FROM users where id = " + std::to_string(id) + ";";

	auto rows = db.executeQuery(query);

	if (rows.empty()) {

		return std::nullopt;
	}

	const auto& row = rows[0];

	User user;

	user.id = std::stoi(row[0]);

	user.name = row[1];

	user.email = row[2];

	user.created_at = row[3];

	return user;
}