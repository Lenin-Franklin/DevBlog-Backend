#include "PostHandler.h"
#include <sstream>

PostHandler::PostHandler(PostService& service) :service(service) {}

std::string PostHandler::createPost(const std::string& requestBody) {

	Post post{ 0,"Parsed Title","Parsed Content",1,"" };

	bool success = service.createPost(post);
	
	if (success) {

		return "{\"status\": \"success\" }";
	}
	else {

		return "{\"status\": \"error\" }";
	}
}

std::string PostHandler::getAllPosts() {

	auto posts = service.getAllPosts();
		
	std::stringstream response;

	response << "[";

	for (size_t i = 0; i < posts.size(); ++i) {

		response << "{\"title\": \"" << posts[i].title << "\", \"author\": \"" << posts[i].username << "\" }";

		if (i < posts.size() - 1) {

			response << ",";
		}
	}

	response << "]";

	return response.str();
}

std::string PostHandler::getPostsByUser(int userId) {

	auto posts = service.getPostsByUser(userId);

	std::stringstream response;

	response << "[";

	for (size_t i = 0; i < posts.size(); ++i) {

		response << "{\"title\": \"" << posts[i].title << "\" }";

		if (i < posts.size() - 1) {

			response << ",";
		}
	}

	response << "]";

	return response.str();
}