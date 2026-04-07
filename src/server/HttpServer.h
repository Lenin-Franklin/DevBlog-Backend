#pragma once
#include "../router/Router.h"

class HttpServer {

public:

	HttpServer(Router& router, int port);

	void start();

private:

	Router& router;

	int port;
};