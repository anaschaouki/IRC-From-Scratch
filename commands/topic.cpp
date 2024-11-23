
#include "../irc.hpp"

int IsMod(Channel &channel, Client &client)
{
	for (size_t i = 0; i < channel.GetChannelModerators().size(); i++)
	{
		if (client.getNickName() == channel.GetChannelModerators()[i]->getNickName())
		{
			return TRUE;
			break;
		}
	}
	return FALSE;
}

int ExecuteCommand(Channel &channel, Client &client, std::string topic)
{
	int isMod = IsMod(channel, client);

	if (topic.empty())
	{
		if (channel.GetChannelTopic().empty())
			return (SendError(client, RPL_NOTOPIC(client.GetHostname(), client.getNickName(), channel.GetChannelName())));
		else
		{
			SendReply(client, RPL_TOPIC(client.GetHostname(), client.getNickName(), channel.GetChannelName(), channel.GetChannelTopic()));
			return(SendReply(client, RPL_TOPICWHOTIME(client.GetHostname(), channel.GetChannelTopicChangedBy(), client.getUserName(), client.GetIpAddr(), channel.GetChannelTopicChangedAt(), channel.GetChannelName())));
		}
	}
	if (isMod == FALSE)
		return (SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channel.GetChannelName())));
	if (topic[0] == ':')
	{
		topic.erase(0, 1);
		if (topic.empty()) // >topic #hh :< case
		{
			channel.SetChannelTopic("");
			return(BroadcastReply(channel,  RPL_TOPICBROADCAST(client.GetHostname(), client.getNickName(), client.getUserName(), channel.GetChannelName(), ":")));
		}
	}
	if (!topic.empty())
	{
		channel.SetChannelTopic(topic);
		channel.SetChannelTopicChangedBy(client.getNickName());
		channel.SetChannelTopicChangedAt(time(NULL));
		std::cout << "reason set =" << channel.GetChannelTopic() << "<" << std::endl;
		return(BroadcastReply(channel,  RPL_TOPICBROADCAST(client.GetHostname(), client.getNickName(), client.getUserName(), channel.GetChannelName(), topic)));
	}
	return 0;
}

int GetParsedTopic(std::stringstream &buffer, std::string &topic)
{
	std::string placeholder;

	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			topic = placeholder;
			placeholder.clear();
			while (getline(buffer, placeholder, ' '))
			{
				topic += " " + placeholder; //space is added because of getline returns empty when space is detected
				placeholder.clear();
			}
			break;
		}
		else if (!placeholder.empty())
		{
			topic  = placeholder;
			break;
		}
	}
	return 0;
}

int CheckForChannelErrors(Client &client, std::string &channel, std::vector<Channel> &channels, size_t &index)
{
	int channel_exist = FALSE;
	int client_in_ch = FALSE;

	if (channel.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname(), "TOPIC")));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (CapitalizeString(channel) == CapitalizeString(channels[i].GetChannelName()))
		{
			channel_exist = TRUE;
			index = i;
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				if (client.getNickName() == channels[i].GetChannelMembers()[d]->getNickName())
				{
					client_in_ch = TRUE;
					break;
				}
			}
			for (size_t d = 0; d < channels[i].GetChannelModerators().size(); d++)
			{
				if (client.getNickName() == channels[i].GetChannelModerators()[d]->getNickName())
				{
					client_in_ch = TRUE;
					break;
				}
			}
			break;
		}
	}
	if (channel_exist == FALSE)
		return (SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channel)));
	if (client_in_ch == FALSE)
		return (SendError(client,  ERR_NOTONCHANNEL(client.GetHostname(), channel)));
	return 0;
}

int ParseCommand(Client &client, std::vector<Channel> &channels, std::string &command, size_t &index, std::string &topic)
{
	std::stringstream	buffer(command);
	std::string			placeholder;
	std::string			channel;

	while (getline(buffer, placeholder, ' ') && placeholder.empty()){}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty())
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	if (CheckForChannelErrors(client, channel, channels, index) == -1)
		return -1;
	if (GetParsedTopic(buffer, topic) == -1)
		return -1;
	return 0;
}

int Topic(std::vector<Channel> &channels, Client &client, std::string command)
{
	size_t index;
	std::string topic;
	if (ParseCommand(client, channels, command, index, topic) == -1)
		return -1;
	ExecuteCommand(channels[index], client, topic);
	return 0;
}

//  TOPIC #test :New topic          ; Setting the topic on "#test" to
//                                   "New topic".

//   TOPIC #test :                   ; Clearing the topic on "#test"

//   TOPIC #test                     ; Checking the topic for "#test"
// test if newline gets added with a space to the end for  TOPIC #test    |end meaning there are spaces
