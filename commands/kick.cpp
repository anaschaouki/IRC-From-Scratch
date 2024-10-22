
#include "../irc.hpp"

//check priv when 
int	executeCommand(std::string channel, std::vector<Channel> channels, std::string user, std::string reason, client_credentials &client)
{
	std::string	kickReply;
	ssize_t		reasonSize;

	kickReply = RPL_KICK(client.GetHostname(), client.getNickName(), user, reason);
	reasonSize = reason.size();
	(void)user;
	(void)client;
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].getChannelName())
		{
			for (size_t d = 0; d < channels[i].getChannelMembers().size(); d++)
			{
				if (send(channels[i].getChannelMembers()[d]->getFd(), reason.c_str(), reasonSize, 0) != reasonSize) // fix reply
					std::cerr << "Error: cannot send kick reason" << std::endl;
			}
			for (size_t d = 0; d < channels[i].getChannelModerators().size(); d++)
			{
				if (send(channels[i].getChannelModerators()[d]->getFd(), reason.c_str(), reasonSize, 0) != reasonSize)
					std::cerr << "Error: cannot send kick reason" << std::endl;
			}
		}
		

	}
	return 0;
}

int checkForErrors(client_credentials &client, std::vector<Channel> &channels, std::string &channel, std::string &user)
{
	int channel_exist = FALSE;
	int client_in = FALSE;

	if (channel.empty() || user.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].getChannelName())
		{
			channel_exist = TRUE;
			for (size_t d = 0; d < channels[i].getChannelMembers().size(); d++)  // checking the channel members
			{
				if (channels[i].getChannelMembers()[d]->getNickName() == user) // ps remove newline
				{
					client_in = TRUE;
					break;
				}
			}
			for (size_t d = 0; d < channels[i].getChannelModerators().size() && client_in != TRUE; d++)  // checking the channels mods
			{
				if (channels[i].getChannelModerators()[d]->getNickName() == user) // ps remove newline
				{
					client_in = TRUE;
					break;
				}
			}
			break;
		}
		if (channel_exist == FALSE)
			return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channel)));
		else if (client_in == FALSE)
			return (SendError(client, ERR_USERNOTINCHANNEL(client.GetHostname(), channel))); // add message in error handler
	}
	return 0;
}

int	parseUsers(std::string &user, std::vector<std::string> &users)
{
	std::stringstream	buffer(user);
	std::string			temp;

	while (getline(buffer, temp, ','))
	{
		if (!temp.empty() && (temp[0] != ' ' && temp[0] != '\n'))
			users.push_back(temp);
	}
	return 0;
}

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
				reason += " " + placeholder; //space is added because of getline returns empty when space is detected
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
	if (reason.empty())
		reason = "for no reason at all";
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
	std::cout << "channel =" << channel << "<" << std::endl;
	std::cout << "user =" << user << "<" << std::endl;
	std::cout << "reason =" << reason << "<" << std::endl;
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
// dont     
int kick(std::string command, std::vector<Channel> &channels, std::vector<client_credentials> &clients, client_credentials client)
{
	std::string channel;
	std::string user;
	std::vector<std::string> users;
	std::string reason;

	parseCommand(command, channel, user, reason);
	parseUsers(user, users);
	for (size_t i = 0; i < users.size();i++)
	{
		if (checkForErrors(client, channels, channel, user) == 0)
			executeCommand(channel, channels, user, reason, client);
	}
	(void)clients;
	(void)client;
	(void)channels;
	return 0;
}
// fix reply for authentication
//  optimize privmsg