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
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>

#define TRUE 1
#define FALSE 0

class client_credentials
{
	public:
		int 		fd;
		int			user_auth;
		int			pass_valid;
		std::string	nick_name;
		std::string	user_name;
		std::string	real_name;;
		client_credentials(){pass_valid = 0;};
		client_credentials(int socket){
		fd = socket;};

};

class ServerInfo
{
	public:
		int							ListenSocket; //master socket
		std::string					server_pass; //server password
		int 						activity;  // return value of select 
		struct sockaddr_in 			*ServerIp; // struct for server address
		char						Buffer[1024]; // buffer to store the recieved data
		size_t						sizerecieved; // size of buffer
		int 						fd;
		int							new_client;
		std::vector<struct pollfd>	fd_list;
		ServerInfo();
		ServerInfo(std::string password, char * port);
		~ServerInfo();
};

int	nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index);
int	user(std::vector<client_credentials> &client_cred, std::string data, size_t index);
int	pass(std::vector<client_credentials> &client_cred, std::string nickname, size_t index, ServerInfo &server_info);
int	error_handler(client_credentials &client_cred, size_t num);
int check_credentials(char **av);
int	CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);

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
