#pragma once

#include "../handlers/PostHandler.h"
#include <string>

class Router {

public:

	Router(PostHandler& postHandler);

	std::string route(const std::string& method, const std::string& path, const std::string& body);

private:

	PostHandler& postHandler;
};