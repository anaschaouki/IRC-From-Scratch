#pragma once

#include <sys/socket.h>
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
#include <algorithm>
#include <deque>

#include "./classes/clientClass/client.hpp"
#include "./classes/channelClass/Channel.hpp"
#include "./classes/serverClass/server.hpp"

#define TRUE 1
#define FALSE 0
#define MOD 1
#define MEMBER 0 

#define SPACE	'\x20'
#define TAB		'\t'
#define COL		':'
#define CR		'\x0D'			// Carriage return
#define LF		'\x0A'			// Line feed
#define CRLF 	"\x0D\x0A"		// Carriage return + Line feed (\r\n)
#define BEL 	'\x07'			// ASCII 7

#define RPL_WELCOME(nick, hostname) ":" + hostname + " 001 " + nick + " :Welcome " + nick + " to the OnlyFans network !\r\n"
#define RPL_YOURHOST(nick, hostname) ":" + hostname + " 002 " + nick + " :Your host is " + hostname + " running version 1.0 !\r\n"
#define RPL_CREATED(nick, hostname) ":" + hostname + " 003 " + nick + " :This server was created 2024-7-15 !\r\n"
#define RPL_MYINFO(nick, hostname) ":" + hostname + " 004 " + nick + " :Host: " + hostname + ", Version: 1.0, User mode: none, Channel modes: o, t, k, i !\r\n"

#define ERR_PASSWDMISMATCH(nick, hostname) ":" + hostname + " 464 " + nick + " :Password incorrect !\r\n"
#define ERR_ALREADYREGISTERED(nick, hostname) ":" + hostname + " 462 " + nick + " :You may not reregister !\r\n"
#define ERR_NOTREGISTERED(nick, hostname) ":" + hostname + " 451 " + nick + " :You have not registered !\r\n"

#define ERR_ERRONEUSNICKNAME(nick, hostname) ":" + hostname + " 432 " + nick + " :Erroneus nickname !\r\n"
#define ERR_NONICKNAMEGIVEN(nick, hostname) ":" + hostname + " 431 " + nick + " :No nickname given !\r\n"
#define ERR_NICKNAMEINUSE(nick, hostname) ":" + hostname + " 433 " + nick + " :Nickname is already in use !\r\n"
#define RPL_NICKCHANGE(oldNick, nick, hostname) ":" + oldNick + " NICK " + nick + "\r\n"

#define ERR_ALREADYREGISTERED(nick, hostname) ":" + hostname + " 462 " + nick + " :You may not reregister !\r\n"
#define ERR_NEEDMOREPARAMS(nick, hostname) ":" + hostname + " 461 " + nick + " :Not enough parameters !\r\n"

#define ERR_BADCHANNELNAME(nick, hostname, channelname) ":" + hostname + " 476 " + nick + " " + channelname + " :Invalid channel name." + "\r\n"
#define ERR_CHANNELISFULL(nick, channelName) ":" + nick + " 471 " + channelName + " :Cannot join channel (+l)\r\n"
#define ERR_BADCHANNELKEY(nick, hostname, channelName) ":" + hostname + " 475 " + nick + " " + channelName + " :Cannot join channel (+K) - bad key\r\n"
#define ERR_INVITEONLY(nick, channelName) ":" + nick + " 473 " + channelName + " :Cannot join channel (+i)\r\n"

#define RPL_JOIN(nick, username, channelname, ipaddress) ":" + nick + "!~" + username + "@" + ipaddress + " JOIN " + channelname + "\r\n"
#define RPL_TOPICDISPLAY(hostname, nick, channel, topic) ":" + hostname + " 332 " + nick + " " + channel + " :" + topic + "\r\n"
#define RPL_TOPIC(hostname, setter, channel, topic) ":" + setter + hostname + " TOPIC " + channel + " " + topic + "\r\n"

#define RPL_TOPICWHOTIME(topicsetter, time, nick, hostname, channelName) ":" + hostname + " 333 " + nick + " " + channelName + " " + topicsetter + "!~" + topicsetter + "@" + hostname + " " + time + "\r\n"
#define RPL_NAMREPLY(hostname, clients, channelname, nick) ":" + hostname + " 353 " + nick + " = " + channelname + " :" + clients + "\r\n"
#define RPL_ENDOFNAMES(hostname, nick, channelname) ":" + hostname + " 366 " + nick + " " + channelname + " :END of /NAMES list\r\n"

#define RPL_MODEIS(channel, hostname, mode) ":" + hostname + " MODE " + channel + " " + mode + "\r\n"
#define RPL_MODEISLIMIT(channel, hostname, mode, newlimit) ":" + hostname + " MODE " + channel + " " + mode + " " + newlimit + "\r\n"
#define RPL_MODEISOP(channel, hostname, mode, target) ":" + hostname + " MODE " + channel + " " + mode + " " + target + "\r\n"
#define ERR_INVALIDMODEPARAM(channel, hostname, flag) ":" + hostname + " 696 " + channel + " " + flag + " * you must specifiy a parameter for the op mode\r\n"
#define ERR_USERNOTINCHANNEL(hostname, channel) ":" + hostname + " 441 " + channel + " " + ":they aren't on that channel\r\n"
#define ERR_CHANOPRIVSNEEDED(hostname, channel) ":" + hostname + " 482 " + channel + " " + ":You're not a channel operator\r\n"

#define RPL_CREATIONTIME(hostname, channelName, nick, time) ":" + hostname + " 329 " + nick + " " + channelName + " " + time + "\r\n"
#define RPL_CHANNELMODES(hostname, channelName, nick, channelmode) ":" + hostname + " 324 " + nick + " " + channelName + " " + channelmode + "\r\n"

#define RPL_INVITING(hostname, inviting, invited, channel) ":" + hostname + " 341 " + inviting + " " + invited + " " + channel + " :Inviting " + invited + " to " + channel + "\r\n"
#define RPL_INVITE(nick, username, clienthostname, invited, channel) ":" + nick + "!" + username + "@" + clienthostname + " INVITE " + invited + " :" + channel + "\r\n"
#define ERR_NOTONCHANNEL(hostname, channel) ":" + hostname + " 442 " + channel + " " + ":You're not on that channel\r\n"
#define ERR_NOSUCHCHANNEL(hostname, nick, channel) ":" + hostname + " 403 " + nick + " " + channel + " :No such channel\r\n"
#define ERR_NOSUCHNICK(hostname, nickname, channel) ":" + hostname + " 401 " + nickname + " " + channel + " :No such nick/channel\r\n"
#define ERR_USERONCHANNEL(hostname, channel, nick) ":" + hostname + " 443 " + nick + " " + channel + " :is already on channel\r\n"

#define ERR_INPUTTOOLONG(nick, hostname) ":" + hostname + " 417 " + nick + " :Input line was too long !\r\n"

#define RPL_VIEWTOPIC(hostname, nick, channel, topic) ":" + hostname + " 332 " + nick + " " + channel + " :" + topic + "\r\n"
#define RPL_VIEWTIME(hostname, nick, channel, time) ":" + hostname + " 333 " + nick + " " + channel + " " + nick + " " + time + "\r\n"
#define RPL_SETTOPIC(nick, hostname, channel, topic) ":" + nick + "!" + nick + "@" + hostname + " TOPIC " + channel + " :" + topic + "\r\n"
#define ERR_NOTEXTTOSEND(hostname, nickname) ":" + hostname + " 412 " + nickname + " :No text to send" + "\r\n" 
#define ERR_NOTOPIC(hostname, nickname, channel) ":" + hostname + " 331 " + nickname + " " + channel + " :No topic is set\r\n"
// #define RPL_BOT(hostname, nick, message) ":" + hostname + " 001 " + nick + " Dad joke: " + message + "\r\n"
// #define ERR_BOT(hostname, nick) ":" + hostname + " 450 " + nick + "enter [BOT generate] to generate a joke" + "\r\n"
#define RPL_UMODEIS(hostname, channelname) ":" + hostname + " MODE " + channelname + " +nt\r\n"

#define ERR_UNKNOWNMODE(nick, hostname, channel, character) ":" + hostname + " 472 " + nick + " " + channel + " " + character + " :is unknown mode char to me\r\n"
#define RPL_YOUREOPER(hostname, nick) ":" + hostname + " 381 " + nick + ":You are now an IRC operator\r\n"
// #define RPL_KICK(kicker, username, host, channel, targetuser, reason) ":" + kicker + "!" + username + "@" + host + " KICK " + channel + " " + targetuser + " :" + reason + "\r\n"
#define RPL_KICK(hostname, sender, toBeKicked, message) ":" + sender + "!~@" + hostname + " KICK " + toBeKicked + " :" + message + "\r\n"
#define RPL_QUIT(hostname, client) ":" + client + "!~@" + hostname + " QUIT " + ": Gone to have lunch" + "\r\n"
// #define PRIVMSG_FORMAT(senderNick, senderUsername, senderHostname, receiver, message) ":" + senderNick + "!~" + senderUsername + "@" + senderHostname + " PRIVMSG " + receiver + " :" + message + "\r\n"
#define RPL_SENDMSG(hostname, sender, receiver, message) ":" + sender + "!~@" + hostname + " PRIVMSG " + receiver + " " + ":" + message + "\r\n"   // instead of PRIVMSG_FORMAT
#define ERR_UNKNOWNCOMMAND(nick, hostname, command) ":" + hostname + " 421 " + nick + " " + command + " :Unknown command\r\n"
#define ERR_NORECIPIENT(hostname, nickname,  command) ":" + hostname + " 411 " + nickname + ":No recipient given " + "(" + command + ")\r\n"
#define ERR_CANNOTSENDTOCHAN(hostname, nickname, channel) ":" + hostname + " 404 " + nickname + " " + channel + " :Cannot send to channel\r\n" // may need revising 

class Server;
class Client;
class Channel;

int CreateTcpSocket();
sockaddr_in *CreateServerAddress(int port);
int SendError(Client &client, std::string errorMessage);

// server functions
int launch_server(char **av);
int AddClient(Server &server, std::deque<Client> &clients);
int RemoveClient(Server &server, std::deque<Client> &client, std::vector<Channel> &channels, int index);

int TryAuthCommands(std::deque<Client> &client_cred, int index, std::string cmd, Server &server_info);
int TryCommands(std::vector<Channel> &channel_list, std::deque<Client> &clients, Client &client, std::string command);

int nick(std::deque<Client> &client_cred, std::string nickname, size_t index);
int user(Client &client, std::string data);
int pass(std::deque<Client> &client_cred, std::string nickname, size_t index, Server &server_info);

// commands
int Privmsg(std::deque<Client> &clients, Client &client, std::vector<Channel> &channels, std::string command);
int Topic(std::vector<Channel> &channels, Client &client, std::string command);
int Kick(std::string command, std::vector<Channel> &channels, Client &client);


int  Invite(Client &client, std::deque<Client> &clients, std::vector<Channel> &channels, std::string &cmd);

int	RemoveUnwantedChars(std::string &cmd);
int	BroadcastReply(Channel &channel, std::string reply);
int SendReply(Client &client, std::string errorMessage);

int	Join(Client *client, std::vector<Channel> &channels, std::string &cmdLine);
int	Part(Client *client, std::vector<Channel> &channels, std::string &cmdLine);
int	Mode(Client *client, std::vector<Channel> &channels, std::string &cmdLine);

// Helper functions
void			SkipSpaces(std::stringstream &stream, std::string &chunk, char sep);
void			GetFields(std::vector<std::string> &args, std::string &chunk);
std::string		CapitalizeString(const std::string &str);
int				CheckValidChannelName(std::string &channelName);
size_t			CheckChannelExistance(std::string &channelName, std::vector<Channel> &channels);
int				SearchForClient(Channel &channel, std::string  target, size_t &index, int flag);
int 			GetInputAfterColon(std::stringstream &buffer, std::string &result);
int				CheckIfClientExist(std::deque<Client> &clients, std::string nickName);
int				ReturnClientIndex(std::deque<Client> &clients, std::string nickName);