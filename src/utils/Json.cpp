#include "Json.h"

ParsedPost parsePost(const std::string& body) {

	ParsedPost p;

	size_t t1 = body.find("\"title\"");

	size_t t2 = body.find(":", t1);

	size_t t3 = body.find(",", t2);

	p.title = body.substr(t2 + 3, t3 - t2 - 4);

	size_t c1 = body.find("\"content\"");

	size_t c2 = body.find(":", c1);

	size_t c3 = body.find(",", c2);

	p.content = body.substr(c2 + 3, c3 - c2 - 4);

	size_t u1 = body.find("\"user_id\"");

	size_t u2 = body.find(":", u1);

	size_t u3 = body.find("}", u2);

	std::string userIdStr = body.substr(u2 + 1, u3 - u2 - 1);

	userIdStr.erase(remove_if(userIdStr.begin(), userIdStr.end(), ::isspace), userIdStr.end())
		;
	return p;
}