#pragma once 

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/unistd.h>
#include <unistd.h>
#include <sys/select.h>
#include <vector>
#include <sys/poll.h>

int check_credentials(char **av);
int	CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);

class ServerInfo
{
	public:
		int							ListenSocket; //master socket
		int 						activity;  // return value of select 
		struct sockaddr_in 			*ServerIp; // struct for server address
		char						Buffer[1024]; // buffer to store the recieved data
		size_t						sizerecieved; // size of buffer
		//fd_set	fd_list; // keeps the clients fds
		int							client_sockets[50]; // does the same thing lol
		int							max_clients; // hence the name
		int							max_fd; // biggest fd in the list
		int 						fd;
		int							new_client;
		std::vector<struct pollfd>	fd_list;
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
		int Fill(int ip);
		ClientInfo();
		~ClientInfo();
};

