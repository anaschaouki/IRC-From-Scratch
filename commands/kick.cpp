
#include "../irc.hpp"

int parseCommand(std::string &command, std::string &channel, std::string &user, std::string &reason)
{
	std::stringstream buffer(command);
	std::string placeholder;
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != '\0' && placeholder[0] != ' ' && placeholder[0] != '\n'))
			break;
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != '\0' && placeholder[0] != ' ' && placeholder[0] != '\n'))
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != '\0' && placeholder[0] != ' ' && placeholder[0] != '\n'))
		{
			user = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty())
		{
			reason += placeholder;
			placeholder.clear();
			while (getline(buffer, placeholder, ' '))
			{
				reason += " " + placeholder;
				placeholder.clear();
			}
		}
	}
	std::cout << "channel = " << channel << std::endl;
	std::cout << "user = " << user << std::endl;
	std::cout << "reason = " << reason << std::endl;
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
int kick(std::string command, std::vector<Channel> &channels, std::vector<client_credentials> &clients, client_credentials client)
{
	std::string channel;
	std::string user;
	std::string reason;

	parseCommand(command, channel, user, reason);
	(void)clients;
	(void)client;
	(void)channels;
	return 0;
}