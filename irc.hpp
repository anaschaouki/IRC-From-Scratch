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
#include <map>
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
	int fd;
	int user_auth;
	int pass_valid;
	std::string nick_name;
	std::string user_name;
	std::string real_name;
	;
	client_credentials() { pass_valid = 0; };
	client_credentials(int socket)
	{
		fd = socket;
	};
};

class ServerInfo
{
public:
	int ListenSocket;			   // master socket
	std::string server_pass;	   // server password
	const char *greetings_message; // the only fans greetings message
	int activity;				   // return value of select
	struct sockaddr_in *ServerIp;  // struct for server address
	char Buffer[1024];			   // buffer to store the recieved data
	size_t sizerecieved;		   // size of buffer
	int fd;
	int new_client;
	std::vector<struct pollfd> fd_list;
	ServerInfo();
	ServerInfo(std::string password, char *port);
	~ServerInfo();
};

class Channel
{
public:
	std::string name;
	std::string password;
	std::string topic;
	size_t usr_limit;
	std::vector<std::string> clients;	 // nickname on irc server cant be changed thus knowing chkon li mjoini
	std::vector<std::string> moderators; // mods settings anzidhom f class dyal client hadi atholdi gha nickname (for now)
};

int nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index);
int user(std::vector<client_credentials> &client_cred, std::string data, size_t index);
int pass(std::vector<client_credentials> &client_cred, std::string nickname, size_t index, ServerInfo &server_info);
int error_handler(client_credentials &client_cred, size_t num);
int CreateTcpSocket();
int launch_server_loop(ServerInfo &server_info, std::vector<client_credentials> &client_cred);
int try_auth_commands(std::vector<client_credentials> &client_cred, int index, std::string cmd, ServerInfo &server_info);
int launch_server(char **av);
int remove_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int index);
int add_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int listen_socket);
sockaddr_in *CreateServerAddress(int port);

// commands
int join_cmd(std::string channel_info, std::vector<Channel> &channel_vec, client_credentials &client);
int try_commands(std::vector<Channel> &channel_list, client_credentials &client, std::string command);
