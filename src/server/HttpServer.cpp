#include "HttpServer.h"
#include <iostream>
#include <string>


#ifdef  _WIN32
#include <winsock2.h>
#pragma comment(lib,"ws2_32.lib")
#endif //  _WIN32

HttpServer::HttpServer(Router& router, int port) :router(router), port(port) {}

void HttpServer::start() {

#ifdef _WIN32

	WSADATA wsaData;

	WSAStartup(MAKEWORD(2, 2), &wsaData);

#endif // _WIN32

	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	sockaddr_in addr;

	addr.sin_family = AF_INET;

	addr.sin_port = htons(port);

	addr.sin_addr.s_addr = INADDR_ANY;

	bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));

	listen(server_fd, 5);

	std::cout << "Server running on port " << port << std::endl;

	while (true) {

		int addrlen = sizeof(addr);

		int new_socket = accept(server_fd, (struct sockaddr*)&addr, &addrlen);

		char buffer[30000] = { 0 };

		recv(new_socket, buffer, 30000,0);

		std::string request(buffer);

		std::string method = request.substr(0, request.find(" "));

		std::string path = request.substr(
			request.find(" ") + 1,
			request.find(" ", request.find(" ") + 1) - request.find(" ") - 1
		);

		std::string body = "";

		size_t bodyPos = request.find("\r\n\r\n");

		if (bodyPos != std::string::npos) {

			body = request.substr(bodyPos + 4);
		}

		std::string responseBody = router.route(method, path, body);

		std::string response = "HTTP/1.1 200 OK\nContent-Type: application/json\n\n" + responseBody;

		send(new_socket, response.c_str(), response.length(), 0);

#ifdef _WIN32
		
		closesocket(new_socket);

#else

		close(new_socket);
#endif
	}
}