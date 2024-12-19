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

void	GetFields(std::stringstream &ostream, std::deque<std::string> &args, std::string &chunk)
{
	std::stringstream	stream(chunk);
	std::string			arg;

	if (!chunk.empty() && chunk[0] == ':')
	{
		GetInputAfterColon(ostream, chunk);
		std::cout << "Args: [" << chunk << "]" << std::endl; // Debug mode
		if (!chunk.empty())
			args.push_back(chunk);
		chunk.clear();
		return ;
	}
	while (getline(stream, arg, ','))
	{
		if (!arg.empty() && arg[0] == ':')
			GetInputAfterColon(ostream, arg);
		std::cout << "Args: [" << arg << "]" <<std::endl; // Debug mode
		if (!arg.empty())
			args.push_back(arg);
	}
	chunk.clear();
}

void	GetJoinArgs(std::string &cmdline, std::deque<std::string> &channels, std::deque<std::string> &passwords)
{
	std::stringstream	stream(cmdline);
	std::string			chunk;

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "CMD: " << '[' << chunk << ']' << LF;	// Debug mode
	chunk.clear();

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "Channels: " << '[' << chunk << ']' << LF;	// Debug mode
	GetFields(stream, channels, chunk);

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "Passwords: " << '[' << chunk << ']' << LF;	// Debug mode
	GetFields(stream, passwords, chunk);
}

std::string	CapitalizeString(const std::string &str)
{
	std::string	capitalized(str);

	for (size_t i = 0; i < capitalized.size(); i++)
		capitalized[i] = toupper(capitalized[i]);
	return capitalized;
}

int	CheckValidChannelName(std::string &channelName)
{
	if (channelName[0] == '#')
	{
		if (channelName.find(TAB) == std::string::npos && \
			channelName.find(COL) == std::string::npos && \
			channelName.find(BEL) == std::string::npos && \
			channelName.find(SPACE) == std::string::npos && \
			channelName.size() < MAXCHANNELNAMESIZE)
			return 1;
	}
	return 0;
}

size_t	CheckChannelExistance(std::string &channelName, std::deque<Channel> &channels)
{
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (CapitalizeString(channels[i].GetChannelName()) == CapitalizeString(channelName))
			return i;
	}
	return std::string::npos;
}

void	CreateChannelInstance(Client *client, std::deque<Channel> &channels, std::string channelName)
{
	channels.push_back(Channel(channelName));
	channels.back().JoinChannelAsModerator(client);
	std::cout << client->getNickName() << " created and joined as moderator " << channels.back().GetChannelName() << "[ Channel ID: " << channels.back().GetChannelId() << " ]\n"; // Debug mode
}

int	UserAlreadyInChannel(Client *client, Channel &channel)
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

bool	IsClientInvited(Client *client, std::deque<std::string> channelsInvitedTo, std::string const &channelName)
{
	std::deque<std::string>::const_iterator	it;

	for (size_t i = 0; i < channelsInvitedTo.size(); i++)
	{
		channelsInvitedTo[i] = CapitalizeString(channelsInvitedTo[i]);
	}
	
	it = std::find(channelsInvitedTo.begin(), channelsInvitedTo.end(), CapitalizeString(channelName));

	if (it != channelsInvitedTo.end())
		return true;
	// Error reply 473
	SendError(client, ERR_INVITEONLYCHAN(client->GetHostname(), client->getNickName(), channelName));
	return false;
}

void	AddUserToChannel(Client *client, Channel &channel, std::string givenPassword)
{
	if (channel.GetChannelActiveModes()[INVITE])
	{
		if (IsClientInvited(client, client->getChannelsInvitedTo(), channel.GetChannelName()))
		{
			if (channel.GetChannelActiveModes()[KEY])
				channel.JoinChannel(client, givenPassword);
			else
				channel.JoinChannel(client);
		}
	}
	else if (channel.GetChannelActiveModes()[KEY])
		channel.JoinChannel(client, givenPassword);
	else
		channel.JoinChannel(client);
}

int	TryLaunchRequestedChannels
(Client *client, std::deque<Channel> &channels, std::deque<std::string> &channelNames, std::deque<std::string> &channelPasswords)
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
				if (!UserAlreadyInChannel(client, channels[channelIndex]))
				{
					if (i < channelPasswords.size())
						AddUserToChannel(client, channels[channelIndex], channelPasswords[i]);
					else
						AddUserToChannel(client, channels[channelIndex], "");
				}
				else
					std::cout << "User Already In Channel: Appropriate reply will be set later\n"; // Debug mode
			}
			else
				CreateChannelInstance(client, channels, channelNames[i]);
		}
		else
		{
			// Error reply 476
			SendError(client, ERR_BADCHANMASK(client->GetHostname(), channelNames[i]));
			std::cout << "Cannot create or join the requested channel: [ " << channelNames[i] << " ] Invalid channel name\n"; // Debug mode
			channelNames[i].clear();	// Clear the string to flag it as invalid and keep the vector element empty.
										// We will keep it for password matching purposes.
		}
	}
	return 0;
}

bool	IsEmptyChannel(Channel const &channel)
{
	return channel.GetChannelPopulation() == 0 && std::cout << "Channel erased: " << channel.GetChannelName() << LF;
}

void	JoinNull(Client *client, std::deque<Channel> &channels)
{
	std::string	cmdLine;

	for (size_t i = 0; i < channels.size(); i++)
	{
		cmdLine = ("PART " + channels[i].GetChannelName());
		std::cout << "PART command invoked as follows: [ " << cmdLine << " ]\n"; // Debug mode
		Part(client, channels, cmdLine);
	}
	channels.erase(std::remove_if(channels.begin(), channels.end(), IsEmptyChannel), channels.end()); // ART, do not touch!
	std::cout << "User quit all channels, bye!\n"; // Debug mode
	std::cout << "Channel vector size: " << channels.size() << LF;
}

// Will be called in the command dispatcher
int	Join(Client *client, std::deque<Channel>& channels, std::string &cmdLine)
{
	std::deque<std::string>	channelNames;
	std::deque<std::string>	channelPasswords;
	
	GetJoinArgs(cmdLine, channelNames, channelPasswords);
	if (channelNames.empty())
	{
		// Error reply 461
		SendError(client, ERR_NEEDMOREPARAMS(client->getNickName(), client->GetHostname(), "JOIN"));
		return 1;
	}
	if (channelNames[0] == "0")
		JoinNull(client, channels);
	else
		TryLaunchRequestedChannels(client, channels, channelNames, channelPasswords);
	return 0;
}

/*
join #existing_channel --? if not user already in channel --> add user to channel --> else : discard request with reply.
join #new_channel --> create channel and add user to it as moderator.
join 0 --> part all channels.
*/
