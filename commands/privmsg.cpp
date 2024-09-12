
#include "../irc.hpp"

int getTargets(std::string &temp, std::vector<std::string> &targets)
{
	(void)temp;
	(void)targets;
	return 0;
}

int getData(std::string &command, std::vector<std::string> &targets, std::string &message)
{
	std::string cmd;
	std::string target;

	std::stringstream buffer(command);

	while (cmd.empty())
		getline(buffer, cmd, ' ');
	while (target.empty())
		getline(buffer, target, ' ');
	if (!target.empty())
		getTargets(target, targets);
	while (message.empty())
		getline(buffer, message, ' ');
	std::cout << ">" << cmd << "<" << std::endl;
	std::cout << ">" << target << "<" << std::endl;
	std::cout << ">" << message << "<" << std::endl;
	// if message is missing error here
	return 0;
}

int privmsg(std::vector<client_credentials> &clients, client_credentials &client, std::string command)
{
	std::vector<std::string> targets;
	std::string message;
	getData(command, targets, message);
	(void)clients;
	(void)client;
	return 0;
}