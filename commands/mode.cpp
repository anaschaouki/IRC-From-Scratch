#include "../irc.hpp"

/*
	Command: MODE
  Parameters: <target> [<modestring> [<mode arguments>...]]

Supported Modes : i / t / k / o / l
	* i : Set/remove Invite-only channel
					MODE <channel> (-/+)i
	* t : Set/remove the restrictions of the TOPIC command to channel operators
					MODE <channel> (-/+)t
	* k : Set/remove the channel key (password)
					MODE <channel> +k <password>
					MODE <channel> -k
	* o : Give/take channel operator privilege
					MODE <channel> (-/+)o <user>
	* l : Set/remove the user limit to channel
					MODE <channel> +l <limit(unsigned long)>
					MODE <channel> -l

Examples:
	MODE #eu-opers +l 10
	:WiZ!jto@tolsun.oulu.fi MODE #eu-opers -l
	MODE #eu-opers +l 10
	MODE #foobar
	:dan!~h@localhost MODE #foobar -bl+i *@192.168.0.1
*/

void	GetModeTarget(std::stringstream &stream, std::string &target)
{
	std::string	chunk;

	SkipSpaces(stream, chunk, SPACE);
	if (!chunk.empty() && chunk[0] == ':')
		GetInputAfterColon(stream, chunk);
	target = chunk;
	std::cout << "Target Channel: " << '[' << chunk << ']' << LF;	// Debug mode
}

bool	InModeOptsSet(char c)
{
	if (c == 'i' || c == 't' || c == 'k' || c == 'o' || c == 'l')
		return true;
	return false;
}

/*
MODE #channel "oo5+-ti-+it+-"
Expected :      < -t -i +i +t >

MODE #channel "+yoy-----lg+til"
Expected :      < +o -l +t +i +l >
*/
void	ExtractIndividualOpts(std::string &optsStr, std::queue<std::string> &modes)
{
	std::string	modeOpt;
	size_t		i, j;

	if (optsStr.empty())
		return ;
	for (i = 0; i < optsStr.size(); i++)
	{
		if (optsStr[i] == '-' || optsStr[i] == '+')
		{
			for (j = i + 1; j < optsStr.size(); j++)
			{
				if (InModeOptsSet(optsStr[j]))
				{
					modeOpt.push_back(optsStr[i]);
					modeOpt.push_back(optsStr[j]);
					modes.push(modeOpt);
					modeOpt.clear();
				}
				else if (optsStr[j] != '+' && optsStr[j] != '-')
					continue ;
				else
					break ;
			}
			i = j - 1;
		}
	}
}

void	GetModeOpts(std::stringstream &stream, std::queue<std::string> &modes)
{
	std::string	chunk;

	SkipSpaces(stream, chunk, SPACE);
	if (!chunk.empty() && chunk[0] == ':')
		GetInputAfterColon(stream, chunk);
	ExtractIndividualOpts(chunk, modes);


	// Debug mode
	std::cout << "Mode Options: ";
	std::queue<std::string> optq = modes;
	while (!optq.empty())
	{
		std::cout << optq.front() << ' ';
		optq.pop();
	}
	std::cout << std::endl;
}

void	GetModeParams(std::stringstream &stream, std::queue<std::string> &params)
{
	std::string	chunk;

	do
	{
		SkipSpaces(stream, chunk, SPACE);
		if (!chunk.empty() && chunk[0] == ':')
			GetInputAfterColon(stream, chunk);
		if (!chunk.empty())
			params.push(chunk);
	}	while (stream.peek() != EOF);


	// Debug mode
	std::cout << "Mode Parameters: ";
	std::queue<std::string> paramq = params;
	while (!paramq.empty())
	{
		std::cout << paramq.front() << ' ';
		paramq.pop();
	}
	std::cout << std::endl;
}

void	GetModeArgs(std::string &cmdLine, std::string &target, std::queue<std::string> &modes, std::queue<std::string> &params)
{
	std::stringstream	stream(cmdLine);
	std::string			chunk;

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "CMD: " << '[' << chunk << ']' << LF;	// Debug mode
	
	GetModeTarget(stream, target);
	GetModeOpts(stream, modes);
	GetModeParams(stream, params);
}

bool	HasModePrivilege(Client *client, Channel &channel)
{
	if (client && client->getUserAuth() == 1)
	{
		for (size_t i = 0; i < channel.GetChannelModerators().size(); i++)
		{
			if (client == channel.GetChannelModerators()[i])
				return true;
		}
	}
	return false;
}

bool	NeedsParams(std::string opt)
{
	if (opt[1] == 'o' || opt == "+k" || opt == "+l")
		return true;
	return false;
}

bool	NickInChannel(Client *client, Channel &channel, std::string &nick)
{
	for (size_t i = 0; i < channel.GetChannelMembers().size(); i++)
	{
		if (CapitalizeString(channel.GetChannelMembers()[i]->getNickName()) == CapitalizeString(nick) \
		&& channel.GetChannelMembers()[i]->getUserAuth() == 1)
			return true;
	}
	for (size_t i = 0; i < channel.GetChannelModerators().size(); i++)
	{
		if (CapitalizeString(channel.GetChannelModerators()[i]->getNickName()) == CapitalizeString(nick) \
		&& channel.GetChannelModerators()[i]->getUserAuth() == 1)
			return true;
	}
	// Error reply 401
	SendError(client, ERR_NOSUCHNICK(client->GetHostname(), nick, channel.GetChannelName()));
	std::cout << "Target user not present in channel\n"; // Debug mode
	return false;
}

bool	ValidLimit(std::string &limit)
{
	for (size_t i = 0; i < limit.size(); i++)
	{
		if (!isdigit(limit[i]))
			return false;
	}

	const char		*str = limit.c_str();
	char			*end = NULL;
	errno = 0;
	unsigned long	i;
	i = strtoul(str, &end, 10);
	if (errno == ERANGE)
	{
		std::cout << "i = " << i << LF;
		std::cout << strerror(errno) << LF << "User limit parameter escapes permitted range of [unsigned long]\n"; // Debug mode
		return false;
	}
	return true;
}

bool	CheckParams(Client *client, Channel &channel, std::string &option, std::queue<std::string> &paramList)
{
	if (!paramList.empty())
	{
		if (option[1] == 'o')
		{
			if (NickInChannel(client, channel, paramList.front()))
				return true;
			return false;
		}
		else if (option [1] == 'l')
		{
			if (ValidLimit(paramList.front()))
				return true;
			return false;
		}
		return true; // The 'k' option is handled implicitely
	}
	return false;
}

/*
-- Check if the necessary extra parameters are available and correct.
-- Match the mode opts with their appropriate params.
*/
void	CheckUpdateModeOpts(Client *client, Channel &channel, std::queue<std::string> &modesToApply, std::queue<std::string> &modesParams)
{
	std::queue<std::string>	validModes;
	std::queue<std::string>	validParams;

	while (!modesToApply.empty())
	{
		if (NeedsParams(modesToApply.front()))
		{
			if (CheckParams(client, channel, modesToApply.front(), modesParams))
			{
				validModes.push(modesToApply.front());
				validParams.push(modesParams.front());
				modesParams.pop();
			}
		}
		else
			validModes.push(modesToApply.front());
		modesToApply.pop();
	}
	modesToApply = validModes;
	modesParams = validParams;
}

bool	ApplyOperatorMode(Channel &channel, std::queue<std::string> &modesParams, char pm, std::deque<std::string> &modeMessage)
{
	if (pm == '+')
	{
		for (size_t i = 0; i < channel.GetChannelMembers().size(); i++)
		{
			if (CapitalizeString(channel.GetChannelMembers()[i]->getNickName()) == CapitalizeString(modesParams.front()))
			{
				channel.SetChannelModerator(channel.GetChannelMembers()[i]);
				channel.UnsetChannelMember(i, true); // The 'true' is a special option that tells Unset that it is being used
													// in a different context and should behave accordingly.
				break ;
			}
		}
	}
	else
	{
		for (size_t i = 0; i < channel.GetChannelModerators().size(); i++)
		{
			if (CapitalizeString(channel.GetChannelModerators()[i]->getNickName()) == CapitalizeString(modesParams.front()))
			{
				channel.SetChannelMember(channel.GetChannelModerators()[i]);
				channel.UnsetChannelModerator(i, true); // The 'true' is a special option that tells Unset that it is being used
														// in a different context and should behave accordingly.
				break ;
			}
		}
	}
	// Contributing to the global MODE message (op privs)
	modeMessage[0] += pm;
	modeMessage[0] += 'o';
	if (!modeMessage[1].empty())
		modeMessage[1] += SPACE;
	modeMessage[1] += modesParams.front();
	modesParams.pop();
	return true;
}

bool	ApplyClientLimitMode(Channel &channel, std::queue<std::string> &modesParams, char pm, std::deque<std::string> &modeMessage)
{
	unsigned long 	i = 0;
	const char		*str = NULL;
	char			*end = NULL;


	if (pm == '+')
	{
		str = modesParams.front().c_str();
		i = strtoul(str, &end, 10);
		channel.SetChannelUserLimit(i);
		channel.SetChannelLimitMode(true);
		if (!modeMessage[1].empty())
			modeMessage[1] += SPACE;
		modeMessage[1] += modesParams.front();
		modesParams.pop();
	}
	else
	{
		channel.SetChannelUserLimit(ULONG_MAX);
		channel.SetChannelLimitMode(false);
	}
	// Contributing to the global MODE message (user limit)
	modeMessage[0] += pm;
	modeMessage[0] += 'l';
	return true;
}

bool	ApplyKeyRestrictionMode(Channel &channel, std::queue<std::string> &modesParams, char pm, std::deque<std::string> &modeMessage)
{
	if (pm == '+')
	{
		channel.SetChannelKey(modesParams.front());
		channel.SetKeyRequiredMode(true);
		if (!modeMessage[1].empty())
			modeMessage[1] += SPACE;
		modeMessage[1] += modesParams.front();
		modesParams.pop();
	}
	else
	{
		channel.SetChannelKey("");
		channel.SetKeyRequiredMode(false);
	}
	// Contributing to the global MODE message (key restriction)
	modeMessage[0] += pm;
	modeMessage[0] += 'k';
	return true;
}

bool	ApplyInviteOnlyMode(Channel &channel, char pm, std::deque<std::string> &modeMessage)
{
	bool	statusChange = false;
	
	if (pm == '+')
		statusChange = channel.SetInviteOnlyMode(true);
	else
		statusChange = channel.SetInviteOnlyMode(false);
	// Contributing to the global MODE message (invite only restriction)
	if (statusChange)
	{
		modeMessage[0] += pm;
		modeMessage[0] += 'i';
	}
	return statusChange;
}

bool	ApplyTopicRestrictionMode(Channel &channel, char pm, std::deque<std::string> &modeMessage)
{
	bool	statusChange = false;
	if (pm == '+')
		statusChange = channel.SetTopicRestrictionMode(true);
	else
		statusChange = channel.SetTopicRestrictionMode(false);
	// Contributing to the global MODE message (topic restriction)
	if (statusChange)
	{
		modeMessage[0] += pm;
		modeMessage[0] += 't';
	}
	return statusChange;
}

void	ApplyModes(Client *client, Channel &channel, std::queue<std::string> &modesToApply, std::queue<std::string> &modesParams)
{
	std::deque<std::string> modeMessage;
	std::string	reply;
	bool	isSet = false;

	reply = COL + client->getNickName() + "!~" + client->getUserName() + '@' + client->GetIpAddr() + " MODE " + channel.GetChannelName() + SPACE;
	modeMessage.push_back(""); // Mode String
	modeMessage.push_back(""); // Mode Params
	while (!modesToApply.empty())
	{
		switch (modesToApply.front()[1])
		{
			case 'o':
				isSet = ApplyOperatorMode(channel, modesParams, modesToApply.front()[0], modeMessage);
				break;
			case 'l':
				isSet = ApplyClientLimitMode(channel, modesParams, modesToApply.front()[0], modeMessage);
				break;
			case 'k':
				isSet = ApplyKeyRestrictionMode(channel, modesParams, modesToApply.front()[0], modeMessage);
				break;
			case 'i':
				isSet = ApplyInviteOnlyMode(channel, modesToApply.front()[0], modeMessage);
				break;
			case 't':
				isSet = ApplyTopicRestrictionMode(channel, modesToApply.front()[0], modeMessage);
				break;
			default:
				SendError(client, ERR_UMODEUNKNOWNFLAG(client->GetHostname(), client->getNickName())); // Error reply 501
				break;
		}
		modesToApply.pop();
	}
	if (isSet)
	{
		reply += modeMessage[0];
		if (!modeMessage[1].empty())
		{
			reply += SPACE;
			reply += modeMessage[1];
		}
		reply += CRLF;
		BroadcastReplyMembers(channel,reply);
	}
	return ;
}

void	TryApplyModes(Client *client, Channel &channel, std::queue<std::string> &modesToApply, std::queue<std::string> &modesParams)
{
	CheckUpdateModeOpts(client, channel, modesToApply, modesParams);
	ApplyModes(client, channel, modesToApply, modesParams);
}

void	SendActiveModesReply(Client *client, Channel &channel)
{
	std::string			modes("+");
	std::string			params;

	if (channel.GetChannelActiveModes()[KEY] && UserAlreadyInChannel(client, channel))
	{
		modes += 'k';
		params += channel.GetChannelKey();
	}
	if (channel.GetChannelActiveModes()[U_LIMIT])
	{
		modes += 'l';
		if (!params.empty())
			params += SPACE;
		params += channel.GetChannelUserLimit();
	}
	if (channel.GetChannelActiveModes()[INVITE])
		modes += 'i';
	modes += 'n';
	if (channel.GetChannelActiveModes()[TOPIC])
		modes += 't';
	// Reply 324 RPL_CHANNELMODEIS
	SendReply(client, RPL_CHANNELMODEIS(client->GetHostname(), client->getNickName(), channel.GetChannelName(), modes, params));
	// Reply 329 RPL_CREATIONTIME
	SendReply(client, RPL_CREATIONTIME(client->GetHostname(), client->getNickName(), channel.GetChannelName(), channel.GetChannelCreatedAt()));
	std::cout << "Channel created at: " << channel.GetChannelCreatedAt() << LF;
}

int	Mode(Client *client, std::deque<Channel> &channels, std::string &cmdLine)
{
	std::string					targetChannel;
	std::queue<std::string>		modesToApply;
	std::queue<std::string>		modesParams;
	size_t						channelIndex = std::string::npos;

	GetModeArgs(cmdLine, targetChannel, modesToApply, modesParams);
	if (CheckValidChannelName(targetChannel))
	{
		channelIndex = CheckChannelExistance(targetChannel, channels);
		if (channelIndex != std::string::npos)
		{
			// This if statement handles the case of MODE with no arguments.
			if (modesToApply.empty())
			{
				SendActiveModesReply(client, channels[channelIndex]);
				return 0;
			}
			if (HasModePrivilege(client, channels[channelIndex]))
			{
				TryApplyModes(client, channels[channelIndex], modesToApply, modesParams);
				return 0;
			}
			else
			{
				// Error reply 482
				SendError(client, ERR_CHANOPRIVSNEEDED(client->GetHostname(), targetChannel));
				std::cout << "You do not have required permissions to perform this action.\n"; // Debug mode
			}
		}
		else
		{
			// Error reply 403
			SendError(client, ERR_NOSUCHCHANNEL(client->GetHostname(), client->getNickName(), targetChannel));
			std::cout << "Channel does not exist: [" << targetChannel << "]\n"; // Debug mode
		}
	}
	else
	{
		// Error reply 403
		SendError(client, ERR_NOSUCHCHANNEL(client->GetHostname(), client->getNickName(), targetChannel));
		std::cout << "Invalid Channel Name: [" << targetChannel << "]\n"; // Debug mode
	}
	return 1;
}
