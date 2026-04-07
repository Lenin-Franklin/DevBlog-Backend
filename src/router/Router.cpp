#include "Router.h"

Router::Router(PostHandler& postHandler) :postHandler(postHandler) {}

std::string Router::route(const std::string& method, const std::string& path, const std::string& body) {

	if (method == "GET" && path == "/posts") {

		return postHandler.getAllPosts();
	}

	if (method == "POST" && path == "/posts") {

		return postHandler.createPost(body);
	}

	if (method == "GET" && path.find("/users/") == 0 && path.find("/posts") != std::string::npos) {

		int userId = std::stoi(path.substr(7, path.find("/posts") - 7));

		return postHandler.getPostsByUser(userId);
	}
}