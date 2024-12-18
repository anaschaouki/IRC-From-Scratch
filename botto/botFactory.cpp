#include "bot.hpp"

IRCBotClient	*CreateIRCBot(std::string botName, ConnData &servData)
{
	IRCBotClient		*IRCBot = NULL;
	struct sockaddr_in	serv_addr;
	int					sock;

	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock == -1)
	{
		perror("Bot socket");
		return (NULL);
	}

	if (fcntl(sock, F_SETFL, O_NONBLOCK) < 0)
	{
		perror("Bot fcntl");
		close(sock);
		return (NULL);
	}

	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(atoi(servData.servPort.c_str()));
	serv_addr.sin_addr.s_addr = inet_addr(servData.servIp.c_str());
	if (serv_addr.sin_addr.s_addr == INADDR_NONE)
	{
		std::cerr << "Invalid IP address : " << servData.servIp << std::endl;
		close(sock);
		return (NULL);
	}

	if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
	{
		if (errno != EINPROGRESS)
		{
			perror("Bot connect");
			close(sock);
			return (NULL);
		}
	}

	try
	{
		IRCBot = new IRCBotClient(sock, botName, servData);
	}
	catch(const std::bad_alloc& e)
	{
		std::cerr << e.what() << '\n';
		close(sock);
		return (NULL);
	}
	std::cout << "Cinephile is connected to your OnlyFans server successfully!\n ";
	std::cout << "The server's IP is: " << servData.servIp << " running on port: " << servData.servPort << std::endl;

	return IRCBot;
}

std::string	GenerateBotResponse()
{}

std::string	GetNickFromRequest(std::string request)
{
	std::stringstream	stream(request);
	std::string			buffer;

	stream >> buffer;
	while (!buffer.empty() && buffer != "PRIVMSG")
	{
		stream >> buffer;
	}
	stream >> buffer;
	return buffer;
}

void	HandleRequest(std::string request)
{
	std::string	response("PRIVMSG ");
	std::string	nick = GetNickFromRequest(request);

	response += nick;
}

void	ProcessInData(IRCBotClient *IRCBot)
{
	size_t	pos = IRCBot->GetBotBufferIn().find("001");
	if (pos != std::string::npos)
	{
		std::cout << "Cinephile authenticated to server successfully!\n";
		IRCBot->SetAuthStatus(true);
		return ;
	}
	pos = IRCBot->GetBotBufferIn().find("PRIVMSG");
	if (pos != std::string::npos)
	{
		HandleRequest(IRCBot->GetBotBufferIn());
	}
}

int	ReceiveData(IRCBotClient *IRCbot)
{
	char		buffer[BUFFSIZE];
	ssize_t		bytesReceived;
	std::string	inData;

	bytesReceived = recv(IRCbot->GetBotFd(), buffer, BUFFSIZE - 1, 0);
	if (bytesReceived < 0)
	{
		perror("Bot recv");
		return -1;
	}
	else if (bytesReceived == 0)
	{
		std::cerr << "Connection closed by peer.\n";
		return -1;
	}
	buffer[bytesReceived] = '\0';
	inData = buffer;
	IRCbot->SetBotBufferIn(buffer);
	ProcessInData(IRCbot);
	return 0;
}

// PASS password
// USER bot bot bot bot
// NICK cinephile
bool	SetAuthRequest(IRCBotClient *IRCBot)
{
	std::string	authMessage;

	authMessage = "PASS " + IRCBot->GetServData().servPass + '\n' + "USER bot bot bot bot\n" + "NICK cinephile\n";
	IRCBot->SetBotBufferOut(authMessage);
}

int	SendData(IRCBotClient *IRCBot)
{
	const char	*data = NULL;
	int			sendRet;

	if (IRCBot->GetAuthStatus() == false)
	{
		SetAuthRequest(IRCBot);
	}
	data = IRCBot->GetBotBufferOut().c_str();
	sendRet = send(IRCBot->GetBotFd(), data, strlen(data), 0);
	if (sendRet == -1)
	{
		perror("Bot send");
		return -1;
	}
	return 0;
}

// Send auth request, change authStatus_ to appropriate state.
// recv data --> store it in the internal buffer --> generate appropriate response --> send response. 
int	RunIRCBot(IRCBotClient *IRCBot)
{
	int			pollRet;

	while (true)
	{
		pollRet = poll(&(IRCBot->GetPfd()), 1, -1);
		if (pollRet == -1)
		{
			perror("Bot poll");
			return -1;
		}

		if (IRCBot->GetPfd().revents & POLLOUT)
		{
			if (SendData(IRCBot) == -1)
				return -1;
			continue ;
		}

		if (IRCBot->GetPfd().revents & POLLIN)
		{
			if (ReceiveData(IRCBot) == -1)
				return -1;
		}

		if (IRCBot->GetPfd().revents & (POLLERR | POLLHUP | POLLNVAL))
		{
			std::cerr << "Connection closed or error occured\n";
			return -1;
		}
	}
	return 0;
}
