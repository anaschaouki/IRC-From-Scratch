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

int	Mode(Client *client, std::vector<Channel> &channels, std::string &cmdLine)
{
	std::string					targetChannel;
	std::vector<std::string>	modesToApply;
	std::vector<std::string>	modesParams;

	GetModeArgs(cmdLine, targetChannel, modesToApply, modesParams);
}