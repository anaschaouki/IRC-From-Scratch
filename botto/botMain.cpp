#include "bot.hpp"

bool	CheckRange(std::string port)
{
	const char		*str = port.c_str();
	char			*end = NULL;
	errno = 0;
	unsigned long	i;
	i = strtoul(str, &end, 10);
	if (errno == ERANGE || i > 65535 || i == 0)
	{
		std::cerr << "Error: invalid port number !" << std::endl;
		return false;
	}
	return true;
}
// "    Hello World    " => "Hello World"
std::string	TrimWhites(const std::string &str)
{
	std::string	trimmed;
	size_t	start = str.find_first_not_of(" \t\n\r");
	size_t	end = str.find_last_not_of(" \t\n\r");

	if (start != std::string::npos)
		trimmed = str.substr(start, end - start + 1);
	return trimmed;
}

bool	IsNotIpCharset(char c)
{
	if (!std::isdigit(c) && c != '.')
		return true;
	return false;
}

bool	IsNotPortCharset(char c)
{
	if (!std::isdigit(c))
		return true;
	return false;
}

bool	CheckIp(char *arg, ConnData &data)
{
	std::string	ip(arg);

	ip = TrimWhites(ip);
	if (!ip.empty())
	{
		std::string::iterator	it = std::find_if(ip.begin(), ip.end(), IsNotIpCharset);
		if (it == ip.end())
		{
			data.servIp = ip;
			return true;
		}
	}
	return false;
}

bool	CheckPort(char *arg, ConnData &data)
{
	std::string	port(arg);

	port = TrimWhites(port);
	if (!port.empty())
	{
		std::string::iterator	it = std::find_if(port.begin(), port.end(), IsNotPortCharset);
		if (it == port.end() && CheckRange(port))
		{
			data.servPort = port;
			return true;
		}
	}
	return false;
}

bool	CheckPass(char *arg, ConnData &data)
{
	std::string	pass(arg);

	data.servPass = pass;
	return true;
}

bool	GetData(char **args, ConnData &data)
{
	if (!CheckIp(args[0], data) || !CheckPort(args[1], data) || !CheckPass(args[2], data))
		return false;
	return true;
}

int	main(int ac, char *av[])
{
	IRCBotClient	*bot = NULL;
	ConnData		data;

	if (ac != 4 || !GetData(av + 1, data))
	{
		std::cout << "Invalid Arguments\n";
		std::cout << "Usage : [ ./bot ip port password ]\n";
		return EXIT_FAILURE;
	}
	bot = CreateIRCBot("cinephile", data);
	if (bot)
		RunIRCBot(bot);
	delete bot;
	return EXIT_SUCCESS;
}