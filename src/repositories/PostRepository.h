#pragma once

#include "../database/Database.h"
#include "../models/Post.h"
#include "../models/PostWithUser.h"

class PostRepository {

public:

	PostRepository(Database& db);

	bool createPost(const Post& post);

	std::vector<PostWithUser> getAllPostsWithUsers();

	std::vector<Post> getPostsByUserId(int id);

private:

	Database& db;
};