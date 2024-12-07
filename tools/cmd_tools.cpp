
#include "../irc.hpp"

int	RemoveUnwantedChars(std::string &cmd)
{
	if (cmd.empty())
		return 0;
	if (cmd[cmd.length() - 1] == '\n')
		cmd.erase(cmd.length() - 1, cmd.length());
	if (cmd[cmd.length() - 1] == '\r')
		cmd.erase(cmd.length() - 1, cmd.length());
	return 0;
}

int TryCommands(std::deque<Channel> &channels, std::deque<Client*> &clients, Client *client, std::string command)
{
	std::string cmd;
	RemoveUnwantedChars(command);
	std::stringstream buffer(command);

	if (client->getUserAuth() == 0)
		return (SendError(client, ERR_NOTREGISTERED(client->getNickName(), client->GetHostname())));
	while (getline(buffer, cmd, ' '))
	{
		if (!cmd.empty())
			break;
	}
	if (cmd.empty())
		return 0;
	RemoveUnwantedChars(cmd);
	cmd = CapitalizeString(cmd);
	// std::cout << ">" << cmd << "<" << std::endl;
	// we should come up with a clever way for command dispatching (this works for the moment)
	if ("PONG" == cmd)
		return 0;
	else if ("NickServ" == cmd)
		return 0;
	else if ("JOIN" == cmd)
		Join(client, channels, command);
	else if ("MODE" == cmd)
		Mode(client, channels, command);
	else if ("PART" == cmd)
		Part(client, channels, command);
	else if ("PRIVMSG" == cmd)
		Privmsg(clients, client, channels, command);
	else if ("TOPIC" == cmd)
		Topic(channels, client, command);
	else if ("KICK" == cmd)
		Kick(command, channels, client);
	else if ("INVITE" == cmd)
		Invite(client, clients, channels, command);
	else
		SendError(client, ERR_UNKNOWNCOMMAND(client->getNickName(), client->GetHostname(), client->getrecentCmd()));
	if (!channels.empty())
	{
		std::cout << "---------------------------------------------------" << std::endl;
		for (size_t d = 0; d < channels[0].GetChannelMembers().size();d++)
		{
			std::cout << channels[0].GetChannelMembers()[d]->getNickName() << " | " << channels[0].GetChannelMembers()[d]->getFd() << std::endl;
		}
		for (size_t d = 0; d < channels[0].GetChannelModerators().size();d++)
		{
			std::cout << channels[0].GetChannelModerators()[d]->getNickName() << " | " << channels[0].GetChannelModerators()[d]->getFd() << std::endl;
		}
		std::cout << "---------------------------------------------------" << std::endl;
	}
	return 0;
}
