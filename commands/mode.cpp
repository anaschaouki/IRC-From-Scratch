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
					MODE <channel> (-/+)k <password>
	* o : Give/take channel operator privilege
					MODE <channel> (-/+)o <user>
	* l : Set/remove the user limit to channel
					MODE <channel> (-/+)l <limit(int)>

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
void	ExtractIndividualOpts(std::string &optsStr, std::vector<std::string> &modes)
{
	std::string	modeOpt;
	size_t		i;
	size_t		j;
	// Maybe trim whitespaces (Until further tests are done)
	// Some cases of consecutive +/- signs or at the end of the string should be taken care of later.
	// Needs tests.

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
					modes.push_back(modeOpt);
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

void	GetModeOpts(std::stringstream &stream, std::vector<std::string> &modes)
{
	std::string	chunk;

	SkipSpaces(stream, chunk, SPACE);
	ExtractIndividualOpts(chunk, modes);
}

void	GetModeParams(std::stringstream &stream, std::vector<std::string> &params)
{
	std::string	chunk;

	do
	{
		SkipSpaces(stream, chunk, SPACE);
		if (!chunk.empty())
			params.push_back(chunk);
	}	while (stream.peek() != EOF);
}

void	GetModeArgs(std::string &cmdLine, std::string &target, std::vector<std::string> &modes, std::vector<std::string> &params)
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

/*
-- Check if mode already applied (add a vector of active modes in a channel).
-- Check if the necessary extra parameters are available and correct.
-- Match the mode opts with their appropriate params and apply them one by one.
*/
bool	CheckModeOpts(std::vector<std::string> &modesToApply, std::vector<std::string> &modesParams)
{
	for (size_t i = 0; i < modesToApply.size(); i++)
	{
	}
}

bool	ApplyModes(Channel channel, std::vector<std::string> &modesToApply, std::vector<std::string> &modesParams)
{
}

bool	TryApplyModes(Channel &channel, std::vector<std::string> &modesToApply, std::vector<std::string> &modesParams)
{
	if (CheckModeOpts(modesToApply, modesParams))
	{
		ApplyModes(channel, modesToApply, modesParams);
		return true;
	}
	return false;
}

int	Mode(Client *client, std::vector<Channel> &channels, std::string &cmdLine)
{
	std::string					targetChannel;
	std::vector<std::string>	modesToApply;
	std::vector<std::string>	modesParams;
	size_t						channelIndex = std::string::npos;

	GetModeArgs(cmdLine, targetChannel, modesToApply, modesParams);
	if (CheckValidChannelName(targetChannel))
	{
		channelIndex = CheckChannelExistance(targetChannel, channels);
		if (channelIndex != std::string::npos)
		{
			if (HasModePrivilege(client, channels[channelIndex]))
			{
				TryApplyModes(channels[channelIndex], modesToApply, modesParams);
			}
		}
	}
}