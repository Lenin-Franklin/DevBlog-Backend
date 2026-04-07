#pragma once

#include <string>

struct ParsedPost {

	std::string title;

	std::string content;

	int user_id;
};

ParsedPost parsePost(const std::string& body);