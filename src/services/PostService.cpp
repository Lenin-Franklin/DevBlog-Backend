#include "PostService.h"

PostService::PostService(PostRepository& postRepo, UserRepository& userRepo) : postRepo(postRepo), userRepo(userRepo) {}

bool PostService::createPost(const Post& post) {

	auto user = userRepo.getUserById(post.user_id);

	if (!user.has_value()) {

		return false;
	}

	if (post.title.empty() || post.content.empty()) {

		return false;
	}

	return postRepo.createPost(post);
}

std::vector<PostWithUser> PostService::getAllPosts() {

	return postRepo.getAllPostsWithUsers();
}

std::vector<Post> PostService::getPostsByUser(int userId) {

	auto user = userRepo.getUserById(userId);

	if (!user.has_value()) {
		
		return {};
	}

	return postRepo.getPostsByUserId(userId);
}