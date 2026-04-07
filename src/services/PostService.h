#pragma once

#include "../repositories/PostRepository.h"
#include "../repositories/UserRepository.h"

class PostService {

public:

	PostService(PostRepository& postrepo, UserRepository& userrepo);

	bool createPost(const Post& post);

	std::vector<PostWithUser> getAllPosts();

	std::vector<Post> getPostsByUser(int userId);

private:

	PostRepository& postRepo;

	UserRepository& userRepo;
};