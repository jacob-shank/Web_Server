#pragma once

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

const int MAXHOSTNAME = 256;
//const int DEFAULT_PORT = 43500;
const std::string DEFAULT_HOST = "thomas.butler.edu";

class Socket
{
  private:
	std::string host_;
	int port_;
	int socket_;
	struct addrinfo address_info;
	struct addrinfo hints_, *servinfo_, *p_;

	void constructorHelp();

  public:
	Socket();
	Socket(std::string host, int port);
	Socket(int socket);
	Socket(Socket *);
	~Socket();
	void connect(void);
	void listen(void);
	int accept(void);
	ssize_t send(const unsigned char *message, int message_length);
	ssize_t recv(char buf[], int buf_size);
	void close();
	std::string get_host();
	std::string get_remote();

	// ssize_t sendto(char* message, int message_length);
	// ssize_t recvfrom(void);

};
