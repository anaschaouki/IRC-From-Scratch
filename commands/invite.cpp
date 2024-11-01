#include "../irc.hpp"

int	ErrorHandler(std::string &nickName, std::string &channel, Client &client, std::vector<Channel> channels)
{
	std::vector<Client*> clientsInChannel;
	std::vector<Client*> modsInChannel;
	int	ifChannelExist = FALSE;
	int	ifUserOnChannel = FALSE;
	int	ifUserAlreadyIn = FALSE;
	int	ifUserIsMod = FALSE;
	int	channelIndex;

	if (nickName.empty() || channel.empty())
		return(SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size();i++)
	{
		if (channel == channels[i].GetChannelName())
		{
			clientsInChannel = channels[i].GetChannelMembers();
			modsInChannel = channels[i].GetChannelModerators();
			ifChannelExist = TRUE;
			channelIndex = i;
			for(size_t d = 0; d < clientsInChannel.size(); d++)
			{
				if (client.getNickName() == clientsInChannel[d]->getNickName())
					ifUserOnChannel = TRUE;
				if (nickName == clientsInChannel[d]->getNickName())
					ifUserAlreadyIn = TRUE;
			}
			for(size_t d = 0; d < modsInChannel.size(); d++)
			{
				if (client.getNickName() == modsInChannel[d]->getNickName())
				{
					ifUserOnChannel = TRUE;
					ifUserIsMod = TRUE;
				}
				if (nickName == modsInChannel[d]->getNickName())
					ifUserAlreadyIn = TRUE;
			}
			break;
		}
	}
	if (ifChannelExist == FALSE)
		return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channel)));
	else if (ifUserOnChannel == FALSE)
		return(SendError(client, ERR_NOTONCHANNEL(client.GetHostname(), channel)));
	else if (ifUserAlreadyIn == TRUE)
		return (SendError(client, ERR_USERONCHANNEL(client.GetHostname(), channel, client.getNickName())));
	else if (ifUserIsMod == FALSE)
	{
		if (channels[channelIndex].GetChannelActiveModes()[INVITE] == FALSE)	
			return(SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channels[channelIndex].GetChannelName())));
	}
	return channelIndex;
}

//get command with /r and /n removed
int GetData(std::string &cmd, std::string &nickName, std::string &channel)
{
    std::stringstream   buffer(cmd);
    std::string			temp;
    while (getline(buffer, temp, ' '))
	{
		if (!temp.empty())
			break;
	}
    while (getline(buffer, temp, ' '))
	{
		if (!temp.empty())
		{
			nickName = temp;
			break;
		}
	}
    while (getline(buffer, temp, ' '))
	{
		if (!temp.empty())
		{
			channel = temp;
			break;
		}
	}
	return 0;
}

// if a user is a mod will he be both in clients list and mods list ? 
int    Invite(Client &client, std::vector<Channel> &channels, std::string &cmd)
{
    std::string nickName;
    std::string channel;
	int			channelIndex;

	RemoveUnwantedChars(cmd);
    GetData(cmd, nickName, channel);
	channelIndex = ErrorHandler(nickName, channel, client, channels);
	if (channelIndex == -1)
		return -1;
	//change function name to send Reply or make a new one will see tommorow
	BroadcastReply(channels[channelIndex], RPL_INVITING(client.GetHostname(), client.getNickName(), nickName, channel));
	//broadcast the message to all other users on channel here
	// give access to the channel since the invite has been successful 
	return 0;
}
