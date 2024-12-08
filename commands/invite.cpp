#include "../irc.hpp"

void	giveAccessToCient(std::deque<Client*> &clients, Client *client, Channel &channel, std::string nickName)
{
	int clientIndex = ReturnClientIndex(clients, nickName);
	
	if (clientIndex != -1)
	{
		SendReply(clients[clientIndex], RPL_INVITING(client->GetHostname(), client->getNickName(), nickName, channel.GetChannelName()));
		for (size_t i = 0; i < clients[clientIndex]->getChannelsInvitedTo().size(); i++)
		{
			if (CapitalizeString(clients[clientIndex]->getChannelsInvitedTo()[i]) == CapitalizeString(channel.GetChannelName()))
				return;
		}
		clients[clientIndex]->setChannelsInvitedTo(channel.GetChannelName());
	}
}

int	ErrorHandler(std::string &nickName, std::string &channel, Client *client, std::deque<Client*> &clients, std::deque<Channel> channels)
{
	std::deque<Client*> clientsInChannel;
	std::deque<Client*> modsInChannel;
	int	ifChannelExist = FALSE;
	int	ifUserOnChannel = FALSE;
	int	ifUserAlreadyIn = FALSE;
	int	ifUserIsMod = FALSE;
	int	channelIndex;

	if (nickName.empty() || channel.empty())
		return(SendError(client, ERR_NEEDMOREPARAMS(client->getNickName(), client->GetHostname(), "INVITE")));
	if (CheckIfClientExist(clients, nickName) == FALSE)
		return (SendError(client, ERR_NOSUCHNICK(client->GetHostname(), client->getNickName(), nickName)));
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
				if (client->getNickName() == clientsInChannel[d]->getNickName())
					ifUserOnChannel = TRUE;
				if (CapitalizeString(nickName) == CapitalizeString(clientsInChannel[d]->getNickName()))
					ifUserAlreadyIn = TRUE;
			}
			for(size_t d = 0; d < modsInChannel.size(); d++)
			{
				if (client->getNickName() == modsInChannel[d]->getNickName())
				{
					ifUserOnChannel = TRUE;
					ifUserIsMod = TRUE;
				}
				if (CapitalizeString(nickName) == CapitalizeString(modsInChannel[d]->getNickName()))
					ifUserAlreadyIn = TRUE;
			}
			break;
		}
	}
	if (ifChannelExist == FALSE)
		return(SendError(client, ERR_NOSUCHCHANNEL(client->GetHostname(), client->getNickName(), channel)));
	else if (ifUserOnChannel == FALSE)
		return(SendError(client, ERR_NOTONCHANNEL(client->GetHostname(), channel)));
	else if (ifUserAlreadyIn == TRUE)
		return (SendError(client, ERR_USERONCHANNEL(client->GetHostname(), channel, client->getNickName())));
	else if (ifUserIsMod == FALSE)
	{
		if (channels[channelIndex].GetChannelActiveModes()[INVITE] == FALSE)	
			return(SendError(client, ERR_CHANOPRIVSNEEDED(client->GetHostname(), channels[channelIndex].GetChannelName())));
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
			if (temp[0] == ':')
				GetInputAfterColon(buffer, temp);
			nickName = temp;
			break;
		}
	}
    while (getline(buffer, temp, ' '))
	{
		if (!temp.empty())
		{
			if (temp[0] == ':')
				GetInputAfterColon(buffer, temp);
			channel = temp;
			break;
		}
	}
	return 0;
}

int    Invite(Client *client, std::deque<Client*> &clients, std::deque<Channel> &channels, std::string &cmd)
{
    std::string nickName;
    std::string channel;
	int			channelIndex;

    GetData(cmd, nickName, channel);
	channelIndex = ErrorHandler(nickName, channel, client, clients, channels);
	if (channelIndex == -1)
		return -1;
	giveAccessToCient(clients, client, channels[channelIndex], nickName);
	return 0;
}
