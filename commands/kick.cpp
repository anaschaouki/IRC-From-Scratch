
#include "../irc.hpp"

//check priv when 
int	ExecuteCommand(std::string channel, std::vector<Channel> &channels, std::string user, std::string reason, Client &client)
{
	std::string	kickReply;
	ssize_t		replySize;

	kickReply = RPL_KICK(client.GetHostname(), client.getNickName(), user, reason);
	replySize = kickReply.size();
	(void)user;
	(void)client;
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].GetChannelName())
		{
			// erase the user here prob make a function
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				if (send(channels[i].GetChannelMembers()[d]->getFd(), kickReply.c_str(), replySize, 0) != replySize) // fix reply
					std::cerr << "Error: cannot send kick reason" << std::endl;
			}
			for (size_t d = 0; d < channels[i].GetChannelModerators().size(); d++)
			{
				if (send(channels[i].GetChannelModerators()[d]->getFd(), kickReply.c_str(), replySize, 0) != replySize)
					std::cerr << "Error: cannot send kick reason" << std::endl;
			}
			// channels[i].RemoveClientFromChannel(user);
		}
	}
	return 0;
}

int CheckForErrors(Client &client, std::vector<Channel> &channels, std::string &channel, std::string &user)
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
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)  // checking the channel members
			{
				if (channels[i].GetChannelMembers()[d]->getNickName() == user) // ps remove newline
				{
					client_in = TRUE;
					break;
				}
			}
			for (size_t d = 0; d < channels[i].GetChannelModerators().size() && client_in != TRUE; d++)  // checking the channels mods
			{
				if (channels[i].GetChannelModerators()[d]->getNickName() == user) // ps remove newline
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

int	ParseUsers(std::string &user, std::vector<std::string> &users)
{
	std::stringstream	buffer(user);
	std::string			temp;

	while (getline(buffer, temp, ','))
	{
		if (!temp.empty() && temp[0] != '\n')
			users.push_back(temp);
	}
	return 0;
}

int GetParsedReason(std::stringstream &buffer, std::string &reason)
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
					if (!placeholder.empty() && placeholder[0] != '\n')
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

int ParseCommand(std::string &command, std::string &channel, std::string &user, std::string &reason)
{
	std::stringstream buffer(command);
	std::string placeholder;
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] != '\n')
			break;
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] != '\n')
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() &&  placeholder[0] != '\n')
		{
			user = placeholder;
			break;
		}
	}
	placeholder.clear();
	GetParsedReason(buffer, reason);
	std::cout << "channel =" << channel << "<" << std::endl;
	std::cout << "user =" << user << "<" << std::endl;
	std::cout << "reason =" << reason << "<" << std::endl;
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
// dont     
int Kick(std::string command, std::vector<Channel> &channels, std::vector<Client> &clients, Client client)
{
	std::string channel;
	std::string user;
	std::vector<std::string> users;
	std::string reason;

	ParseCommand(command, channel, user, reason);
	ParseUsers(user, users);
	for (size_t i = 0; i < users.size();i++)
	{
		if (CheckForErrors(client, channels, channel, users[i]) == 0)
			ExecuteCommand(channel, channels, users[i], reason, client);
	}
	(void)clients;
	(void)client;
	(void)channels;
	return 0;
}
// fix reply for authentication
//  optimize privmsg