#pragma once

#include <sys/socket.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/unistd.h>
#include <unistd.h>
#include <sys/select.h>
#include <errno.h>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <sys/poll.h>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <climits>
#include <netinet/tcp.h>
#include <algorithm>
#include <deque>
#include <arpa/inet.h>
#include <time.h>

#include "./classes/clientClass/client.hpp"
#include "./classes/channelClass/Channel.hpp"
#include "./classes/serverClass/server.hpp"
#include "./numericReplies.hpp"

#define TRUE 1
#define FALSE 0
#define MOD 1
#define MEMBER 0
#define BACKLOG 128
#define CHANNELLEN 50
#define CHANLIMIT 100

#define SPACE	'\x20'
#define TAB		'\t'
#define COL		':'
#define CR		'\x0D'			// Carriage return
#define LF		'\x0A'			// Line feed
#define CRLF 	"\x0D\x0A"		// Carriage return + Line feed (\r\n)
#define BEL 	'\x07'			// ASCII 7

class Server;
class Client;
class Channel;

int CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);
int SendError(Client *client, std::string errorMessage);
bool	IsEmptyChannel(Channel const &channel);

// server functions
int launch_server(char **av);
int AddClient(Server &server, std::deque<Client*> &clients);
int RemoveClient(Server &server, std::deque<Client*> &client, std::deque<Channel> &channels, int index);

int TryAuthCommands(std::deque<Client*> &client, std::deque<Channel> channels, int index, std::string cmd, Server &server);
int TryCommands(std::deque<Channel> &channel_list, std::deque<Client*> &clients, Client *client, std::string command);
 // so far so good ---------------------------
int Nick(std::deque<Client*> &client, std::deque<Channel> &channels, std::string nickname, size_t index);
int User(Client *client, std::string data);
int Pass(std::deque<Client*> &client_cred, std::string nickname, size_t index, Server &server_info);

// commands
int Privmsg(std::deque<Client*> &clients, Client *client, std::deque<Channel> &channels, std::string command);
int Topic(std::deque<Channel> &channels, Client *client, std::string command);
int Kick(std::string command, std::deque<Channel> &channels, Client *client);


int  Invite(Client *client, std::deque<Client*> &clients, std::deque<Channel> &channels, std::string &cmd);

int	RemoveUnwantedChars(std::string &cmd);
int	BroadcastReply(Channel &channel, Client *client,  std::string reply);
int SendReply(Client *client, std::string errorMessage);

int	Join(Client *client, std::deque<Channel> &channels, std::string &cmdLine);
int	Part(Client *client, std::deque<Channel> &channels, std::string &cmdLine);
int	Mode(Client *client, std::deque<Channel> &channels, std::string &cmdLine);

// Helper functions
void			SkipSpaces(std::stringstream &stream, std::string &chunk, char sep);
void			GetFields(std::stringstream &ostream, std::deque<std::string> &args, std::string &chunk);
std::string		CapitalizeString(const std::string &str);
int				CheckValidChannelName(std::string &channelName);
size_t			CheckChannelExistance(std::string &channelName, std::deque<Channel> &channels);
int				SearchForClient(Channel &channel, std::string  target, size_t &index, int flag);
int 			GetInputAfterColon(std::stringstream &buffer, std::string &result);
int				CheckIfClientExist(std::deque<Client*> &clients, std::string nickName);
int				ReturnClientIndex(std::deque<Client*> &clients, std::string nickName);
int				BroadcastReplyForAll(Client *client, std::deque<Channel> &channels, std::string reply);
int				ReturnClientIndex(std::deque<Client*> &clients, std::string nickName);
int				BroadcastReplyForAll(Client *client, std::deque<Channel> &channels, std::string reply);
int				BroadcastReplyMembers(Channel &channel, std::string reply);
int				UserAlreadyInChannel(Client *client, Channel &channel);
