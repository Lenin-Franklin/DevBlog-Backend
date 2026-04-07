#pragma once
#include "../services/PostService.h"
#include <string>

class PostHandler {

public:

	PostHandler(PostService& service);

	std::string createPost(const std::string& requestBody);

	std::string getAllPosts();

	std::string getPostsByUser(int userId);

private:

	PostService& service;
};