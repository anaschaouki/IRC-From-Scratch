
#include "../irc.hpp"

int GetChannelIndex(std::string channel_name, std::vector<Channel> &channels)
{
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel_name == channels[i].GetChannelName())
			return i;
	}
	return -1;
}

int ParseCommand(std::string &channel, std::string &argument, std::string command)
{
	std::string temp;
	std::stringstream buffer(command);
	while (getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			break;
	}
	while (getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
		{
			channel = temp;
			break;
		}
	}
	while (getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n') && argument.empty())
			argument = temp;
		else if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			argument += (' ' + temp);
	}
	if (!channel.empty() && channel[channel.size() - 1] == '\n')
		channel.erase(channel.size() - 1, channel.size());
	if (!argument.empty() && argument[argument.size() - 1] == '\n')
		argument.erase(argument.size() - 1, argument.size());
	return 0;
}

int CheckForErrors(std::string channel, std::string argument, Client &client, std::vector<Channel> channels)
{
	(void)argument;
	int channel_exist = FALSE;
	int client_in_ch = FALSE;
	if (channel.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].GetChannelName())
		{
			channel_exist = TRUE;
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				if (client.getNickName() == channels[i].GetChannelMembers()[d]->getNickName())
				{
					client_in_ch = TRUE;
					break;
				}
			}
			break;
		}
	}
	if (channel_exist == FALSE)
	{
		client.setrecentCmd(channel);
		std::cout << "channel error " << client.getrecentCmd() << std::endl;
		std::cout << "channel error " << channel << std::endl;
		return (SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channel)));
	}
	if (client_in_ch == FALSE)
	{
		client.setrecentCmd(channel);
		return (SendError(client,  ERR_NOTONCHANNEL(client.GetHostname(), channel)));
	}
	return 1;
}

int GetTopicVec(std::vector<std::string> topic_vec, std::string argument)
{
	std::stringstream buffer(argument);
	std::string temp;
	std::string realname;

	while (std::getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			break;
	}
	while (std::getline(buffer, temp, ' '))
	{
		if (temp.empty())
		{
			while (getline(buffer, temp, ' '))
			{
				if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
					break;
			}
		}
		topic_vec.push_back(temp);
	}
	return 0;
}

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

int ExecuteCommand(std::string channel, std::string argument, Client &client, std::vector<Channel> channels)
{

	ssize_t message_size;
	std::vector<std::string> topic_vec;
	std::string					topic;
	size_t index = GetChannelIndex(channel, channels);
	int is_mod = IsMod(channels[index], client);
	if (argument.empty())
	{
		if (channels[index].GetChannelTopic().empty())
			return (SendError(client, ERR_NOTOPIC(client.getNickName(), channel)));
		message_size = channels[index].GetChannelTopic().size();
		if (send(client.getFd(), channels[index].GetChannelTopic().c_str(), message_size, 0) != message_size)
		{
			std::cerr << "Error: cannot send topic message" << std::endl;
			return 0;
		}
	}
	else if (argument == ":")
	{
		if (channels[index].GetChannelTopic().empty())
			return (SendError(client, ERR_NOTOPIC(client.getNickName(), channel)));
		else
			channels[index].SetChannelTopic(""); // set it to empty
	}
	else if (argument[0] == ':' && argument.size() > 2)
	{
		if (is_mod == FALSE)
			return (SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channel)));
<<<<<<< HEAD
		getTopicVec(topic_vec, argument);
		if (!channels[index].GetChannelTopic().empty())
			channels[index].SetChannelTopic(""); // set it to empty
=======
		GetTopicVec(topic_vec, argument);
		if (!channels[index].getChannelTopic().empty())
			channels[index].setChannelTopic(); // set it to empty
>>>>>>> b97e049aabc5036a88010a61215d9f1990fdb7c7
		if (topic_vec[0].length() < 2) // user g g g : name name
		{
			for (size_t i = 1; i < topic_vec.size(); i++)
				topic += topic_vec[i];
		}
		else if (topic_vec[0][0] == ':' && topic_vec[0].length() > 1) // user g g g :name / user g g g :name name...
		{
			topic_vec[0].erase(0, 1);
			topic = topic_vec[0];
			for (size_t i = 1; i < topic_vec.size(); i++)
				topic += (" " + topic_vec[i]);
		}
		else // user g g g name
			topic = topic_vec[0];
		channels[index].SetChannelTopic(topic); // here set it with the variable topic
	}
	return 0;
}

int Topic(std::vector<Channel> channels, Client &client, std::string command)
{
	std::string channel;
	std::string argument;
	ParseCommand(channel, argument, command);
	std::cout << "channel asi " << channel << std::endl;
	std::cout << "argument asi " << argument << std::endl;
	if (CheckForErrors(channel, argument, client, channels) == 0)
		return 0;
	ExecuteCommand(channel, argument, client, channels);
	return 0;
}

//  TOPIC #test :New topic          ; Setting the topic on "#test" to
//                                   "New topic".

//   TOPIC #test :                   ; Clearing the topic on "#test"

//   TOPIC #test                     ; Checking the topic for "#test"
// test if newline gets added with a space to the end for  TOPIC #test    |end meaning there are spaces
