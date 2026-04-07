#include "database/Database.h"
#include "repositories/UserRepository.h"
#include "repositories/PostRepository.h"
#include "services/PostService.h"
#include "handlers/PostHandler.h"
#include "router/Router.h"
#include "server/HttpServer.h"

int main() {
    Database db("dbname=social_backend user=postgres password=Jojo1308%! host=localhost");
    db.connect();

    UserRepository userRepo(db);
    PostRepository postRepo(db);
    PostService service(postRepo, userRepo);
    PostHandler handler(service);
    Router router(handler);

    HttpServer server(router, 8080);
    server.start();

    return 0;
}