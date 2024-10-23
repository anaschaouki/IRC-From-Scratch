#include "../irc.hpp"

// JOIN	Parameters: <channel>{,<channel>} [<key>{,<key>}]
//	Alt Params: 0

// [JOIN]
// [#channel1,#channel2] | [0]
// [password1,password2]
// [\r\n]

void	SkipSpaces(std::stringstream &stream, std::string &chunk, char sep)
{
	while (getline(stream, chunk, sep))
	{
		if (!chunk.empty())
			break;
	}
}

void	GetFields(std::vector<std::string> &args, std::string &chunk)
{
	std::stringstream	stream(chunk);
	std::string			arg;

	while (getline(stream, arg, ','))
	{
		if (!arg.empty())
			args.push_back(arg);
	}
	chunk.clear();
}

void	GetJoinArgs(std::string &cmdline, std::vector<std::string> &channels, std::vector<std::string> &passwords)
{
	std::stringstream	stream(cmdline);
	std::string			chunk;

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "CMD: " << '[' << chunk << ']' << LF;
	chunk.clear();

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "Channels: " << '[' << chunk << ']' << LF;
	GetFields(channels, chunk);

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "Passwords: " << '[' << chunk << ']' << LF;
	GetFields(passwords, chunk);
}

void	CapitalizeString(std::string &str)
{
	for (size_t i = 0; i < str.size(); i++)
		str[i] = toupper(str[i]);
}

int	CheckValidChannelName(std::string &channelName)
{
	CapitalizeString(channelName);
	if (channelName[0] == '#')
	{
		if (channelName.find(TAB) != std::string::npos || \
			channelName.find(COL) != std::string::npos || \
			channelName.find(BEL) != std::string::npos)
			return 1;
	}
	return 0;
}

size_t	CheckChannelExistance(std::string &channelName, std::vector<Channel> &channels)
{
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].GetChannelName() == channelName)
			return i;
	}
	return std::string::npos;
}

void	CreateChannelInstance(client_credentials *client, std::vector<Channel> &channels, std::string channelName)
{
	// Password will be set later when MODE is implemented.
	channels.push_back(Channel(channelName));
	// This might be moved to the Channel's constructor
	channels.back().SetChannelModerator(client);
}

int	UserAlreadyInChannel(client_credentials *client, Channel &channel)
{
	for (size_t i = 0; i < channel.GetChannelMembers().size(); i++)
	{
		if (client == channel.GetChannelMembers()[i])
			return 1;
	}
	for (size_t i = 0; i < channel.GetChannelModerators().size(); i++)
	{
		if (client == channel.GetChannelModerators()[i])
			return 1;
	}
	return 0;
}

int	TryLaunchRequestedChannels
(client_credentials *client, std::vector<Channel> &channels, std::vector<std::string> &channelNames, std::vector<std::string> &channelPasswords)
{
	(void)channelPasswords;
	size_t	channelIndex = std::string::npos;

	for (size_t i = 0; i < channelNames.size(); i++)
	{
		if (CheckValidChannelName(channelNames[i]))
		{
			channelIndex = CheckChannelExistance(channelNames[i], channels);
			if (channelIndex != std::string::npos)
			{
				if (!UserAlreadyInChannel(client, channels[i]))
					channels[i].SetChannelMember(client); // Should use the Channel's member function for joining.
				else
					std::cout << "User Already In Channel: You should set the appropriate reply\n";
			}
			else
				CreateChannelInstance(client, channels, channelNames[i]);
		}
		else
			channelNames[i].clear();	// Clear the string to flag it as invalid and keep the vector element empty.
										// We will keep it for password matching purposes.
	}
	return 0;
}

// This approach could be improved.
void	JoinNull(client_credentials *client, std::vector<Channel> &channels)
{
	std::string	cmdLine;

	for (size_t i = 0; i < channels.size(); i++)
	{
		cmdLine = ("PART " + channels[i].GetChannelName());
		Part(client, channels, cmdLine);
	}
}

// Will be called in the command dispatcher
int	Join(client_credentials *client, std::vector<Channel>& channels, std::string &cmdLine)
{
	std::vector<std::string>	channelNames;
	std::vector<std::string>	channelPasswords;
	
	GetJoinArgs(cmdLine, channelNames, channelPasswords);
	if (channelNames[0] == "0")
		JoinNull(client, channels); // Part all channels.
	else
		TryLaunchRequestedChannels(client, channels, channelNames, channelPasswords);
	return 0;
}

/*
join #existing_channel --? if not user already in channel --> add user to channel --> else : discard request with reply.
join #new_channel --> add user to channel
join 0 --> part all channels.
*/
