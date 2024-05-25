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

class client_credentials
{
	public:
		std::string nick_name;
		std::string	password;
		client_credentials(){};
};

class ServerInfo
{
	public:
		int							ListenSocket; //master socket
		std::string					server_pass;
		int 						activity;  // return value of select 
		struct sockaddr_in 			*ServerIp; // struct for server address
		char						Buffer[1024]; // buffer to store the recieved data
		size_t						sizerecieved; // size of buffer
		int 						fd;
		int							new_client;
		std::vector<struct pollfd>	fd_list;
		ServerInfo();
		~ServerInfo();
};

/*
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

*/
