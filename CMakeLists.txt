cmake_minimum_required(VERSION 3.10)
project(DevBlogBackend)

set(CMAKE_CXX_STANDARD 17)

include_directories(src)

# 🔥 ADD THIS (PostgreSQL include)
include_directories("C:/Program Files/PostgreSQL/18/include")

# 🔥 ADD THIS (PostgreSQL lib)
link_directories("C:/Program Files/PostgreSQL/18/lib")

file(GLOB_RECURSE SOURCES
    src/*.cpp
)

add_executable(DevBlogBackend ${SOURCES} "src/database/Database.cpp" "src/repositories/UserRepository.h" "src/repositories/UserRepository.cpp" "src/repositories/PostRepository.h" "src/repositories/PostRepository.cpp" "src/services/PostService.h" "src/services/PostService.cpp" "src/handlers/PostHandler.h" "src/handlers/PostHandler.cpp" "src/router/Router.h" "src/router/Router.cpp" "src/server/HttpServer.h" "src/server/HttpServer.cpp" "src/utils/Json.h" "src/utils/Json.cpp")

# 🔥 LINK LIBPQ
target_link_libraries(DevBlogBackend libpq)