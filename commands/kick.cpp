#include "../irc.hpp"

int	ExecuteCommand(Channel &channel, Client &client, Client *target, std::string &reason)
{
	std::string	kickReply;
	ssize_t		replySize;

	kickReply = RPL_KICK(client.GetHostname(), client.getNickName(), target->getNickName(), reason);
	replySize = kickReply.size();
	for (size_t d = 0; d < channel.GetChannelMembers().size(); d++)
	{
		if (send(channel.GetChannelMembers()[d]->getFd(), kickReply.c_str(), replySize, 0) != replySize) // fix reply
			std::cerr << "Error: cannot send kick reason" << std::endl;
	}
	for (size_t d = 0; d < channel.GetChannelModerators().size(); d++)
	{
		if (send(channel.GetChannelModerators()[d]->getFd(), kickReply.c_str(), replySize, 0) != replySize)
			std::cerr << "Error: cannot send kick reason" << std::endl;
	}
	channel.PartChannel(target);
	return 0;
}

int CheckForErrors(Client &client, std::vector<Channel> &channels, std::string &channelName, std::string &targetName, std::string &reason)
{
	Client	*targetClass = NULL;
	Channel	*channelClass = NULL;
	int		channelExist = FALSE;
	int		clientIn = FALSE;
	int		isMod = FALSE;

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channelName == channels[i].GetChannelName())
		{
			channelExist = TRUE;
			channelClass = &channels[i];
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)  // checking the channel members
			{
				if (channels[i].GetChannelMembers()[d]->getNickName() == targetName)
				{
					clientIn = TRUE;
					targetClass = channels[i].GetChannelMembers()[d];
				}
			}
			for (size_t d = 0; d < channels[i].GetChannelModerators().size(); d++)  // checking the channels mods
			{
				if (channels[i].GetChannelModerators()[d]->getNickName() == targetName)
				{
					clientIn = TRUE;
					isMod = TRUE;
					targetClass = channels[i].GetChannelModerators()[d];
				}
			}
		}
		if (channelExist == FALSE)
			return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channelName)));
		else if (clientIn == FALSE)
			return (SendError(client, ERR_USERNOTINCHANNEL(client.GetHostname(), channelName))); // add message in error handler
		else if (isMod == FALSE)
			return (SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channelName)));
		else
			ExecuteCommand(*channelClass, client, targetClass , reason);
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
	std::cout << channel << std::endl;
	std::cout << user << std::endl;
	std::cout << reason << std::endl;
	return 0;
}

// fixed the bug of multiple spaces make sure to patch it in other commands as well
// dont     
int Kick(std::string command, std::vector<Channel> &channels, Client &client)
{
	std::string channel;
	std::string users;
	std::vector<std::string> usersVec;
	std::string reason;

	ParseCommand(command, channel, users, reason);
	ParseUsers(users, usersVec);
	if (channel.empty() || usersVec.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size();i++)
		std::cout << channels[i].GetChannelName() << std::endl;
	for (size_t i = 0; i < usersVec.size();i++)
		CheckForErrors(client, channels, channel, usersVec[i], reason);
	return 0;
}
// fix reply for authentication
//  optimize privmsg
