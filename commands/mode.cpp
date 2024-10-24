#include "../irc.hpp"

/*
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

void	GetModeArgs(std::string &cmdLine, std::string &target, std::vector<std::string> &modes, std::vector<std::string> &params)
{
	std::stringstream	stream(cmdLine);
	std::string			chunk;

	SkipSpaces(stream, chunk, SPACE);
}

int	Mode(Client *client, std::vector<Channel> &channels, std::string &cmdLine)
{
	std::string					targetChannel;
	std::vector<std::string>	modesToApply;
	std::vector<std::string>	modesParams;

	GetModeArgs(cmdLine, targetChannel, modesToApply, modesParams);
}