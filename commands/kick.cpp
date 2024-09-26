
#include "../irc.hpp"

int getParsedReason(std::stringstream &buffer, std::string &reason)
{
	std::string placeholder;
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			if (placeholder.length() > 1)
				placeholder.erase(0, 1);
			else
			{
				placeholder.clear();
				while (getline(buffer, placeholder, ' '))
				{
					if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
						break;
				}
			}
			if (!placeholder.empty())
				reason = placeholder;
			placeholder.clear();
			while (getline(buffer, placeholder, ' '))
			{
				reason += " " + placeholder;
				placeholder.clear();
			}
			break;
		}
		else if (!placeholder.empty())
		{
			reason = placeholder;
			break;
		}
	}
	return 0;
}
int parseCommand(std::string &command, std::string &channel, std::string &user, std::string &reason)
{
	std::stringstream buffer(command);
	std::string placeholder;
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
			break;
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
		{
			user = placeholder;
			break;
		}
	}
	placeholder.clear();
	getParsedReason(buffer, reason);
	std::cout << "channel = " << channel << std::endl;
	std::cout << "user = " << user << std::endl;
	reason[reason.length() - 1] = 0;
	std::cout << "reason = " << reason << "|" << std::endl;
	return 0;
}

int checkForErrors(client_credentials &client, std::vector<Channel> &channels, std::string &channel, std::string &user)
{
	int channel_exist = FALSE;
	int client_in = FALSE;

	if (channel.empty() || user.empty())
		return (error_handler(client, 461));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].name)
		{
			channel_exist = TRUE;
			for (size_t d = 0; d < channels[i].clients.size(); d++)
			{
				if (channels[i].clients[d] == user) // ps remove newline
				{
					client_in = TRUE;
					break;
				}
			}
			break;
		}
		if (channel_exist == FALSE)
			return (error_handler(client, 403));
		else if (client_in == FALSE)
			return (error_handler(client, 441)); // add message in error handler
	}
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
int kick(std::string command, std::vector<Channel> &channels, std::vector<client_credentials> &clients, client_credentials client)
{
	std::string channel;
	std::string user;
	std::string reason;

	parseCommand(command, channel, user, reason);
	checkForErrors(client, channels, channel, user);
	(void)clients;
	(void)client;
	(void)channels;
	return 0;
}
// fix reply for authentication
//  optimize privmsg