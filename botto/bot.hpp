#pragma once

#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/poll.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <errno.h>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <fstream>

#define	BUFFSIZE 1024

typedef struct
{
	std::string	servIp;
	std::string	servPort;
	std::string	servPass;
}	ConnData;

class	IRCBotClient
{
	public:
		IRCBotClient();
		IRCBotClient(int socket, std::string name, ConnData data);
		~IRCBotClient();

		int			GetBotFd() const;
		bool		GetAuthStatus() const;
		std::string const & GetBotName() const;
		std::string	const & GetBotBufferIn() const;
		std::string	const & GetBotBufferOut() const;
		char		*GetBotIpAddr() const;
		ConnData const	&GetServData() const;
		struct pollfd	&GetPfd();
		std::vector<std::string> const	&GetDatabase() const;

		void	SetAuthStatus(bool status);
		void	SetPfdEvents(short events);
		void	SetBotBufferIn(std::string rdata);
		void	SetBotBufferOut(std::string rdata);

	private:
		int				botFd_;
		std::string		botName_;
		std::string		botBufferIn_;
		std::string		botBufferOut_;
		bool			authStatus_;
		char			*botIpAddr_;
		ConnData		servData_;
		struct pollfd	pfd_;
		std::vector<std::string>	database_;
};

IRCBotClient	*CreateIRCBot(std::string botName, ConnData &servData);
int				RunIRCBot(IRCBotClient *IRCBot);