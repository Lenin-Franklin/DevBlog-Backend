#pragma once

#include <optional>

#include "../database/Database.h"
#include "../models/User.h"

class UserRepository {

public:

	UserRepository(Database& db);

	std::optional<User> getUserById(int id);

private:

	Database& db;
};