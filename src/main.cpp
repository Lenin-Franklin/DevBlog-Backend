#include <iostream>
#include "database/Database.h"
#include "repositories/PostRepository.h"
#include "repositories/UserRepository.h"
#include "services/PostService.h"
#include "handlers/PostHandler.h"
#include "router/Router.h"

int main() {

	Database db("dbname=social_backend user=postgres password=Jojo1308%! host=localhost port=5432");

	db.connect();

	UserRepository userRepo(db);
	PostRepository postRepo(db);
	PostService service(postRepo, userRepo);

	// Create post
	Post p{ 0, "Service Test", "Content", 1, "" };

	bool ok = service.createPost(p);
	std::cout << "Created: " << ok << std::endl;

	// Fetch posts
	auto posts = service.getAllPosts();

	for (auto& post : posts) {
		std::cout << post.title << " by " << post.username << std::endl;
	}

	PostHandler handler(service);

	std::string res = handler.getAllPosts();

	std::cout << res << std::endl;

	
	Router router(handler);

	// Simulate requests
	std::cout << router.route("GET", "/posts", "") << std::endl;

	std::cout << router.route("POST", "/posts", "{}") << std::endl;

	std::cout << router.route("GET", "/users/1/posts", "") << std::endl;
}