#include "../irc.hpp"

void	kickUser(Channel &channel, std::string &targetName)
{
	size_t index = 0;
	if (SearchForClient(channel, targetName, index) == TRUE)
	{
		channel.UnsetChannelMember(index);
	   	return;
	}
	else if (SearchForMod(channel, targetName, index) == TRUE)
	{
		channel.UnsetChannelModerator(index);
	   	return;
	}
}

int	ExecuteCommand(Channel &channel, Client &client, std::string &targetName, std::string &reason)
{
	std::string	kickReply;
	kickReply = RPL_KICK(client.GetHostname(), client.getNickName(), targetName, reason);
	BroadcastReply(channel, kickReply);
	kickUser(channel, targetName);	
	return 0;
}

int CheckForErrors(Client &client, std::vector<Channel> &channels, std::string &channelName, std::string &targetName, std::string &reason)
{
	int		channelExist = FALSE;
	int		clientIn = FALSE;
	int		targetIn = FALSE;
	int		isMod = FALSE;
	size_t	channelIndex = 0;
	size_t	clientIndex = 0;

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channelName == channels[i].GetChannelName())
		{
			channelExist = TRUE;
			channelIndex = i;
			if (SearchForClient(channels[i], targetName, clientIndex) == TRUE)
				targetIn = TRUE;
			if (SearchForMod(channels[i], targetName, clientIndex) == TRUE)
				targetIn = TRUE;
			if (SearchForClient(channels[i], client.getNickName(), clientIndex) == TRUE)
				clientIn = TRUE;
			if (SearchForMod(channels[i], client.getNickName(), clientIndex) == TRUE)
			{
				clientIn = TRUE;
				isMod = TRUE;
			}
		}
		if (channelExist == FALSE)
			return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channelName)));
		else if (clientIn == FALSE)
			return (SendError(client, ERR_NOTONCHANNEL(client.GetHostname(), channelName))); // add message in error handler
		else if (targetIn == FALSE)
			return (SendError(client, ERR_USERNOTINCHANNEL(client.GetHostname(), channelName))); // add message in error handler
		else if (isMod == FALSE)
			return (SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channelName)));
		else
			ExecuteCommand(channels[channelIndex], client, targetName, reason);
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

int GetInputAfterColon(std::stringstream &buffer, std::string &result)
{
	std::string placeholder;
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
			result = placeholder;
		placeholder.clear();
		while (getline(buffer, placeholder, ' '))
		{
			result += " " + placeholder; //space is added because of getline returns empty when space is detected
			placeholder.clear();
		}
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


void ParseCommand(std::string &command, std::string &channel, std::string &user, std::string &reason)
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
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			channel = placeholder;
			return;
		}
		if (!placeholder.empty() && placeholder[0] != '\n')
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
			GetInputAfterColon(buffer, placeholder);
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
	if (!users.empty())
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
