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

	std::cout << "Connecting cinephile to server ..." << std::endl;
	int	connRet = connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
	if (connRet < 0)
	{
		perror("Bot connect");
		close(sock);
		return (NULL);
	}
	std::cout << "Cinephile is connected to your OnlyFans server successfully!\n ";
	std::cout << "The server's IP is: " << servData.servIp << " running on port: " << servData.servPort << std::endl;

	if (fcntl(sock, F_SETFL, O_NONBLOCK) < 0)
	{
		perror("Bot fcntl");
		close(sock);
		return (NULL);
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

	return IRCBot;
}

std::string	GenerateBotResponse(IRCBotClient *IRCBot)
{
	size_t		randomIndex, dbSize = IRCBot->GetDatabase().size();
	std::string	response;

	if (dbSize)
	{
		randomIndex = rand() % dbSize;
		response = IRCBot->GetDatabase()[randomIndex];
	}
	else
		response = "Cinephile is tired, come back later.";
	return response;
}

std::string	GetNickFromRequest(std::string request)
{
	std::stringstream	stream(request);
	std::string			buffer;

	getline(stream, buffer, '!');
	if (!buffer.empty() && buffer[0] == ':')
	{
		buffer.erase(buffer.begin());
	}
	return buffer;
}

void	HandleRequest(IRCBotClient *IRCBot)
{
	std::string	response;
	std::string	nick = GetNickFromRequest(IRCBot->GetBotBufferIn());

	response = "PRIVMSG " + nick + " :" + GenerateBotResponse(IRCBot) + '\n';
	std::cout << response;
	IRCBot->SetBotBufferOut(response);
}

int	ProcessInData(IRCBotClient *IRCBot)
{
	size_t	pos = IRCBot->GetBotBufferIn().find("001");
	if (pos != std::string::npos)
	{
		std::cout << "Cinephile authenticated to server successfully!\n";
		IRCBot->SetAuthStatus(true);
		return 0;
	}
	pos = IRCBot->GetBotBufferIn().find("464");
	if (pos != std::string::npos)
	{
		std::cout << "Password Incorrect, Cinephile is unable to authenticate\n";
		return -1;
	}
	pos	= IRCBot->GetBotBufferIn().find("461");
	if (pos != std::string::npos)
	{
		std::cout << "Wrong arguments, Cinephile is unable to authenticate\n";
		return -1;
	}
	pos = IRCBot->GetBotBufferIn().find("PRIVMSG");
	if (pos != std::string::npos)
	{
		HandleRequest(IRCBot);
	}
	return 0;
}

int	ReceiveData(IRCBotClient *IRCbot)
{
	char		buffer[BUFFSIZE];
	ssize_t		bytesReceived;
	std::string	inData;

	bzero(buffer, BUFFSIZE);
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
	inData = buffer;
	std::cout << inData;
	IRCbot->SetBotBufferIn(buffer);
	if (ProcessInData(IRCbot) == -1)
		return -1;
	IRCbot->SetBotBufferIn("");
	return 0;
}

// PASS password
// USER bot bot bot bot
// NICK cinephile
void	SetAuthRequest(IRCBotClient *IRCBot)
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
	IRCBot->SetBotBufferOut("");
	return 0;
}

// Send auth request, change authStatus_ to appropriate state.
// recv data --> store it in the internal buffer --> generate appropriate response --> send response. 
int	RunIRCBot(IRCBotClient *IRCBot)
{
	int			pollRet;

	while (true)
	{
		pollRet = poll(&(IRCBot->GetPfd()), 1, 1000);
		if (pollRet == -1)
		{
			perror("Bot poll");
			return -1;
		}

		if (!(IRCBot->GetBotBufferOut().empty()) && IRCBot->GetPfd().revents & POLLOUT)
		{
			if (SendData(IRCBot) == -1)
				return -1;
			continue ;
		}

		if (IRCBot->GetPfd().revents & POLLIN)
		{
			if (ReceiveData(IRCBot) == -1)
				return -1;
			continue ;
		}

		if (IRCBot->GetPfd().revents & (POLLERR | POLLHUP | POLLNVAL))
		{
			std::cerr << "Connection closed or error occured\n";
			return -1;
		}
	}
	return 0;
}
