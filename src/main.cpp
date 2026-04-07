#include <iostream>
#include "models/Post.h"
#include  "models/User.h"

int main() {

	User u{ 1,"Alice","alice@test.com","2025-01-01"};

	Post p{ 1,"Title","Content",1,"2025 - 03 - 01"};

	return 0;
}