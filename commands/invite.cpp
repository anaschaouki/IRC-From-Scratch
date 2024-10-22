#include "../irc.hpp"

int	ErrorHandler(std::string &nickName, std::string &channel, client_credentials &client, std::vector<Channel> channels)
{
	std::vector<client_credentials*> clientsInChannel;
	std::vector<client_credentials*> modsInChannel;
	int	ifChannelExist = FALSE;
	int	ifUserOnChannel = FALSE;
	int	ifUserAlreadyIn = FALSE;
	int	ifUserIsMod = FALSE;
	int	channelIndex;

	if (nickName.empty() || channel.empty())
		return(SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size();i++)
	{
		if (channel == channels[i].getChannelName())
		{
			clientsInChannel = channels[i].getChannelMembers();
			modsInChannel = channels[i].getChannelModerators();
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
	else if (ifUserIsMod == FALSE)
		return(SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channels[channelIndex].getChannelName())));
	if (ifUserAlreadyIn == TRUE)
		return (SendError(client, ERR_USERONCHANNEL(client.GetHostname(), channel, client.getNickName())));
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
int    Invite(client_credentials &client, std::vector<Channel> &channels, std::string &cmd)
{
    std::string nickName;
    std::string channel;
	int			channelIndex;

	if (!cmd.empty() && cmd[cmd.length() - 1] == '\n')
		cmd.erase(cmd.length() - 1, cmd.length());
	if (!cmd.empty() && cmd[cmd.length() - 1] == '\r')
		cmd.erase(cmd.length() - 1, cmd.length());
    GetData(cmd, nickName, channel);
	channelIndex = ErrorHandler(nickName, channel, client, channels);
	if (channelIndex == -1)
		return -1;
	//change function name to send Reply or make a new one will see tommorow
	BroadcastReply(client, channels[channelIndex], RPL_INVITING(client.GetHostname(), client.getNickName(), nickName, channel));
	//broadcast the message to all other users on channel here 
	// give access to the channel since the invite has been successful 
	return 0;
}