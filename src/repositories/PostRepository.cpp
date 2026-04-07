#include "PostRepository.h"

PostRepository::PostRepository(Database& db) :db(db) {}

bool PostRepository::createPost(const Post& post) {

	std::string query = "INSERT INTO posts (title,content,user_id) VALUES ('" +
		post.title + "', '" +
		post.content + "', '" +
		std::to_string(post.user_id) + ");";

	return db.executeNonQuery(query);
}

std::vector<PostWithUser> PostRepository::getAllPostsWithUsers() {

	std::vector<PostWithUser> result;

	std::string query = "SELECT posts.id, posts.title, posts.content, users.name "
		"FROM posts "
		"JOIN users ON posts.user_id = users.id;";

	auto rows = db.executeQuery(query);

	for (const auto& row : rows) {

		PostWithUser post;

		post.id = std::stoi(row[0]);

		post.title = row[1];

		post.content = row[2];

		post.username = row[3];

		result.push_back(post);
	}

	return result;
}

std::vector<Post> PostRepository::getPostsByUserId(int id) {

	std::vector<Post> result;

	std::string query = "SELECT id, title, content, user_id, created_at "
		"FROM posts WHERE user_id = " + std::to_string(id) + ";";

	auto rows = db.executeQuery(query);

	for (const auto& row : rows) {

		Post post;

		post.id = std::stoi(row[0]);

		post.title = row[1];

		post.content = row[2];

		post.user_id = std::stoi(row[3]);

		post.created_at = row[4];

		result.push_back(post);
	}

	return result;
}