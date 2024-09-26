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

#include "./classes/clientClass/clientCredentials.hpp"
#include "./classes/channelClass/channelInfo.hpp"
#include "./classes/serverClass/serverInfo.hpp"

#define TRUE 1
#define FALSE 0

#define RPL_NOTOPIC_331 " :No topic is set"
#define ERR_NOSUCHNICK_401 " :No such nick/channel\n"
#define ERR_NOSUCHCHANNEL_403 " :No such channel\n"
#define ERR_CANNOTSENDTOCHAN_404 " :Cannot send to channel\n"
#define ERR_NOTEXTTOSEND_412 " :No text to send\n"
#define ERR_CHANOPRIVSNEEDED_482 " :You're not channel operator\n"
#define ERR_USERNOTINCHANNEL_441 " :They aren't on that channel\n"

#define ERR_NOSUCHCHANNEL_403 " :No such channel\n"
#define ERR_UNKNOWNCOMMAND_421 " :Unknown command\n"
#define ERR_NOTONCHANNEL_442 " :You're not on that channel\n"
#define ERR_NOTREGISTERED_451 " :You have not registered\n"
#define ERR_NEEDMOREPARAMS_461 " :Not enough parameters\n"
#define ERR_ALREADYREGISTERED_462 " :You may not register\n"
// nick
#define ERR_NONICKNAMEGIVEN_431 " :No nickname given\n"
#define ERR_ERRONEUSNICKNAME_432 " :Invalid nickname only numbers and characters are available !\n"
#define ERR_NICKNAMEINUSE_433 " :This nickname is already in use. Please choose a different nickname.\n"

// pass
#define ERR_PASSWDMISMATCH_464 " :Password incorrect\n"

class ServerInfo;
class client_credentials;
class Channel;

int CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);
int error_handler(client_credentials &client_cred, size_t num);

// server functions
int launch_server(char **av);
int add_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int listen_socket);
int remove_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int index);

int try_auth_commands(std::vector<client_credentials> &client_cred, int index, std::string cmd, ServerInfo &server_info);
int try_commands(std::vector<Channel> &channel_list, std::vector<client_credentials> clients, client_credentials &client, std::string command);

int nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index);
int user(client_credentials &client, std::string data);
int pass(std::vector<client_credentials> &client_cred, std::string nickname, size_t index, ServerInfo &server_info);

// commands
int join_cmd(std::string channel_info, std::vector<Channel> &channel_vec, client_credentials &client);
int privmsg(std::vector<client_credentials> &clients, client_credentials &client, std::string command);
int topic(std::vector<Channel> channels, client_credentials &client, std::string command);
int kick(std::string command, std::vector<Channel> &channels, std::vector<client_credentials> &clients, client_credentials client);
