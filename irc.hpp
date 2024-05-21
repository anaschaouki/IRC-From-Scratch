#pragma once 

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/unistd.h>
#include <unistd.h>

int check_credentials(char **av);
int	CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);

class ServerInfo
{
	public:
		int ListenSocket;
		struct sockaddr_in *ServerIp;
		char	Buffer[1024];
		size_t	sizerecieved;
		ServerInfo();
		~ServerInfo();
};

class	ClientInfo
{
	public:
		int 	ClientSocket;
		struct	sockadrr_in *ClientIp;
		size_t	ClientIp_Size;
		ClientInfo(int serverinfo);
		~ClientInfo();
};

