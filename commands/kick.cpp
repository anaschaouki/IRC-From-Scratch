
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


// might need to check the modlist as well
int checkForErrors(client_credentials &client, std::vector<Channel> &channels, std::string &channel, std::string &user)
{
	int channel_exist = FALSE;
	int client_in = FALSE;

	if (channel.empty() || user.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].GetChannelName())
		{
			channel_exist = TRUE;
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				if (channels[i].GetChannelMembers()[d]->getNickName() == user) // ps remove newline
				{
					client_in = TRUE;
					break;
				}
			}
			break;
		}
		if (channel_exist == FALSE)
			return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), channel, client.getNickName())));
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

int	executeCommand(std::string channel, std::vector<Channel> channels, std::string user, std::string reason, client_credentials &client)
{

	std::string	message;
	// size_t		message_size;
	(void)user;
	(void)reason;
	(void)client;

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].GetChannelName())
		{
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				// send message to clients on that channel
				//probably including the 
			}
		}
	}
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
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