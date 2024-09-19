
#include "../irc.hpp"

int parseCommand(std::string &channel, std::string &argument, std::string command)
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
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			argument += temp + ' ';
	}
	if (!channel.empty() && channel[channel.size() - 1] == '\n')
		channel.erase(channel.size() - 1, channel.size());
	if (!argument.empty() && argument[argument.size() - 1] == '\n')
		argument.erase(argument.size() - 1, argument.size());
	return 0;
}

int checkForErrors(std::string channel, std::string argument, client_credentials &client, std::vector<Channel> channels)
{
	(void)argument;
	int channel_exist = FALSE;
	int client_in_ch = FALSE;
	if (channel.empty())
		return (error_handler(client, 461));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channel == channels[i].name)
		{
			channel_exist = TRUE;
			for (int d = 0; d < channels[i].clients.size(); d++)
			{
				if (client.nick_name == channels[i].clients[d])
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
		client.recent_cmd = channel;
		std::cout << "channel error " << client.recent_cmd << std::endl;
		std::cout << "channel error " << channel << std::endl;
		return (error_handler(client, 403));
	}
	if (client_in_ch == FALSE)
	{
		client.recent_cmd = channel;
		return (error_handler(client, 442));
	}
	return 1;
}

int topic(std::vector<Channel> channels, client_credentials &client, std::string command)
{
	std::string channel;
	std::string argument;
	parseCommand(channel, argument, command);
	std::cout << "channel asi " << channel << std::endl;
	std::cout << "argument asi " << argument << std::endl;
	if (checkForErrors(channel, argument, client, channels) == 0)
		return 0;
	return 0;
}

//  TOPIC #test :New topic          ; Setting the topic on "#test" to
//                                   "New topic".

//   TOPIC #test :                   ; Clearing the topic on "#test"

//   TOPIC #test                     ; Checking the topic for "#test"