#include "bot.hpp"

IRCBotClient::IRCBotClient()
{}

std::vector<std::string> GenerateDatabase()
{
	std::vector<std::string>	database;
	std::ifstream				file("botto/Data/data.txt");
	std::string					buffer;

	while (getline(file, buffer))
	{
		if (!buffer.empty())
			database.push_back(buffer);
	}
	
	file.close();
	return database;
}

IRCBotClient::IRCBotClient(int fd, std::string name, ConnData data) :	botFd_(fd),
																		botName_(name),
																		botBufferOut_("PLACEBO"),
																		authStatus_(false),
																		botIpAddr_(NULL),
																		servData_(data)
{
	this->pfd_.fd = fd;
	this->pfd_.events = POLLOUT | POLLIN;
	srand(time(NULL));
	this->database_ = GenerateDatabase();
}

IRCBotClient::~IRCBotClient()
{
	close(this->botFd_);
}

int	IRCBotClient::GetBotFd() const
{
	return this->botFd_;
}

bool	IRCBotClient::GetAuthStatus() const
{
	return this->authStatus_;
}

std::string const	&IRCBotClient::GetBotName() const
{
	return this->botName_;
}

std::string const	&IRCBotClient::GetBotBufferIn() const
{
	return this->botBufferIn_;
}

std::string const	&IRCBotClient::GetBotBufferOut() const
{
	return this->botBufferOut_;
}

char	*IRCBotClient::GetBotIpAddr() const
{
	return this->botIpAddr_;
}

ConnData const	&IRCBotClient::GetServData() const
{
	return this->servData_;
}

struct pollfd &IRCBotClient::GetPfd()
{
	return this->pfd_;
}

std::vector<std::string> const	&IRCBotClient::GetDatabase() const
{
	return this->database_;
}

void	IRCBotClient::SetAuthStatus(bool status)
{
	this->authStatus_ = status;
}

void	IRCBotClient::SetPfdEvents(short events)
{
	this->pfd_.events = events;
}

void	IRCBotClient::SetBotBufferIn(std::string rdataIn)
{
	this->botBufferIn_ = rdataIn;
}

void	IRCBotClient::SetBotBufferOut(std::string rdataOut)
{
	this->botBufferOut_ = rdataOut;
}
