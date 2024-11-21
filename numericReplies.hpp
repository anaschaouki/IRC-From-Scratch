#pragma once

/*
-- General ABNF Syntax for IRC Replies :
	reply       = [ ":" prefix SPACE ] command [ params ] crlf
	prefix      = servername / ( nickname [ "!" user ] [ "@" host ] )
	command     = 1*letter / 3digit
	params      = *( SPACE middle ) [ SPACE ":" trailing ]
	crlf        = "\r\n"

-- The numeric replies defined in this file are the following :
	PART : 461, 403, 442
	JOIN : 461, 403, 405, 475, 471, 473, 476, 332, 333, 353, 366
	MODE : 401, 502, 221, 501, 403, 324, 329, 482

-- To fix :
	JOIN :  405, 475, 471, 473, 476
    MODE : 502, 221, 501, 324, 329

353, 366 : will be implemented internally
*/

#define SPACE	'\x20'
#define COL		':'
#define CRLF 	"\x0D\x0A"

#define ERR_USERNOTINCHANNEL(hostname, channel) ":" + hostname + " 441 " + channel + " " + ":they aren't on that channel\r\n"

#define RPL_INVITING(hostname, inviting, invited, channel) ":" + hostname + " 341 " + inviting + " " + invited + " " + channel + " :Inviting " + invited + " to " + channel + "\r\n"
#define ERR_NOTONCHANNEL(hostname, channel) ":" + hostname + " 442 " + channel + " " + ":You're not on that channel\r\n"
#define ERR_USERONCHANNEL(hostname, channel, nick) ":" + hostname + " 443 " + nick + " " + channel + " :is already on channel\r\n"


//fix
#define RPL_VIEWTIME(hostname, nick, channel, time) ":" + hostname + " 333 " + nick + " " + channel + " " + nick + " " + time + "\r\n"
#define ERR_INPUTTOOLONG(nick, hostname) ":" + hostname + " 417 " + nick + " :Input line was too long !\r\n" // if above 512 chars
#define RPL_TOPICBROADCAST(hostName, nickName, userName, channel, topic) ":" + nickName + "!~" + userName + "@" + hostName + " TOPIC " + channel + " " + topic + "\r\n"

#define RPL_INVITE(nickName, username, ipAddr, invited, channel) ":" + nickName + "!~" + username + "@" + ipAddr + " INVITE " + invited + " :" + channel + "\r\n"
#define RPL_KICK(nickName, userName, ipAddr, toBeKicked, message) ":" + nickName + "!~" + userName + "@" + ipAddr + " KICK " + toBeKicked + " :" + message + "\r\n"
#define RPL_QUIT(nickName, userName, ipAddr) ":" + nickName + "!~" + userName + "@" + ipAddr + " QUIT " + ": Gone to have lunch" + "\r\n"

// Done replies

//Welcome replies
#define RPL_WELCOME(nick, hostname) ":" + hostname + " 001 " + nick + " :Welcome " + nick + " to the OnlyFans network !\r\n"
#define RPL_YOURHOST(nick, hostname) ":" + hostname + " 002 " + nick + " :Your host is " + hostname + " running version 1.0 !\r\n"
#define RPL_CREATED(nick, hostname) ":" + hostname + " 003 " + nick + " :This server was created 2024-7-15 !\r\n"
#define RPL_MYINFO(nick, hostname) ":" + hostname + " 004 " + nick + " :Host: " + hostname + ", Version: 1.0, User mode: none, Channel modes: o, t, k, i !\r\n"

//pass replies
#define ERR_PASSWDMISMATCH(nick, hostname) ":" + hostname + " 464 " + nick + " :Password incorrect !\r\n"

// nick replies
#define RPL_NICK(nickName, userName, clientHostName, newNickName) ":" + nickName + "!~" + userName + "@" + clientHostName + " NICK :" + newNickName + "\r\n"
#define ERR_ERRONEUSNICKNAME(nick, hostname) ":" + hostname + " 432 " + nick + " :Erroneus nickname\r\n"
#define ERR_NONICKNAMEGIVEN(nick, hostname) ":" + hostname + " 431 " + nick + " :No nickname given\r\n"
#define ERR_NICKNAMEINUSE(nick, hostname) ":" + hostname + " 433 " + nick + " :Nickname is already in use\r\n"

//Channel ERROR replies
#define ERR_CHANOPRIVSNEEDED(hostname, channel) ":" + hostname + " 482 " + channel + " " + ":You're not a channel operator\r\n"
#define ERR_CANNOTSENDTOCHAN(hostname, nickname, channel) ":" + hostname + " 404 " + nickname + " " + channel + " :Cannot send to channel\r\n" // may need revising 
#define ERR_NOSUCHCHANNEL(hostname, nick, channel) ":" + hostname + " 403 " + nick + " " + channel + " :No such channel\r\n"

// topic replies
#define RPL_NOTOPIC(hostname, nickname, channel) ":" + hostname + " 331 " + nickname + " " + channel + " :No topic is set\r\n"
#define RPL_TOPIC(hostName, nickName, channel, topic) ":" + hostName + " 332 " + nickName + " " + channel + " :" + topic + "\r\n"
#define RPL_TOPICWHOTIME(hostName, nickName, userName, ipAddr, timeStamp, channelName) ":" + hostName + " 333 " + nickName + " " + channelName + " " + nickName + "!~" + userName + "@" + ipAddr + " " + timeStamp + "\r\n"
#define RPL_SETTOPIC(nickName, hostName, userName, channel, topic) ":" + nickName + "!~" + userName + "@" + hostname + " TOPIC " + channel + " :" + topic + "\r\n"

//privmsg
#define RPL_SENDMSG(nickName, userName, clientHostName, target, message) ":" + nickName + "!~" + userName + "@" + clientHostName + " PRIVMSG " + target + " :"+ message + "\r\n"
#define ERR_NORECIPIENT(hostname, nickname,  command) ":" + hostname + " 411 " + nickname + " :No recipient given " + "(" + command + ")\r\n"
#define ERR_NOTEXTTOSEND(hostname, nickname) ":" + hostname + " 412 " + nickname + " :No text to send" + "\r\n" 

// universal replies
#define ERR_UNKNOWNCOMMAND(nick, hostname, command) ":" + hostname + " 421 " + nick + " " + command + " :Unknown command\r\n"
#define ERR_NOSUCHNICK(hostname, nickname, channel) ":" + hostname + " 401 " + nickname + " " + channel + " :No such nick/channel\r\n"
#define ERR_NEEDMOREPARAMS(nick, hostname, command) ":" + hostname + " 461 " + nick + " " + command + " :Not enough parameters\r\n"
#define ERR_ALREADYREGISTERED(nick, hostname) ":" + hostname + " 462 " + nick + " :Unauthorized command (already registered)\r\n"
#define ERR_NOTREGISTERED(nick, hostname) ":" + hostname + " 451 " + nick + " :You have not registered\r\n"
#define ERR_USERINVALID(hostName, nickName) ":" + hostName + " NOTICE " + nickName + " : Your username is invalid. Please make sure that your username contains only alphanumeric characters." + "\r\n"
#define ERR_REALNAMEINVALID(hostName, nickName) ":" + hostName + " NOTICE " + nickName + " : Your realname is invalid. Please make sure that your realname contains only alphanumeric characters." + "\r\n"

#define ERR_TOOMANYCHANNELS(hostname, nickname, channel) COL + hostname + " 405 " + nickname + SPACE + channel + SPACE + COL + "You have joined too many channels" + CRLF
#define ERR_BADCHANNELKEY(hostname, nickname, channel) COL + hostname + " 475 " + nickname + SPACE + channel + SPACE + COL + "Cannot join channel (+k)" + CRLF
#define ERR_CHANNELISFULL(hostname, nickname, channel) COL + hostname + " 471 " + nickname + SPACE + channel + SPACE + COL + "Cannot join channel (+l)" + CRLF
#define ERR_INVITEONLYCHAN(hostname, nickname, channel) COL + hostname + " 473 " + nickname + SPACE + channel + SPACE + COL + "Cannot join channel (+i)" + CRLF
#define ERR_BADCHANMASK(hostname, channel) COL + hostname + " 476 " + channel + SPACE + COL + "Bad Channel Mask" + CRLF
#define ERR_UMODEUNKNOWNFLAG(hostname, nickname) COL + hostname + " 501 " + nickname + SPACE + COL + "Unknown MODE flag" + CRLF
#define ERR_USERSDONTMATCH(hostname, nickname) COL + hostname + " 502 " + nickname + SPACE + COL + "Cant change mode for other users" + CRLF
#define RPL_UMODEIS(hostname, nickname, modes) COL + hostname + " 221 " + nickname + SPACE + modes + CRLF
#define RPL_CHANNELMODEIS(hostname, nickname, channel, modestring, modeparams) COL + hostname + " 324 " + nickname + SPACE + channel + SPACE + modestring + SPACE + modeparams + CRLF
#define RPL_CREATIONTIME(hostname, nickname, channel, creationtime) COL + hostname + " 329 " + nickname + SPACE + channel + SPACE + creationtime + CRLF