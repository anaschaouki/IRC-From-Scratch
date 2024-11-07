
#include "../irc.hpp"

int	StrToUpper(std::string &str)
{
	for (size_t i = 0; i < str.size(); i++)
		str[i] = toupper(str[i]);
	return 0;
}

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

int TryCommands(std::vector<Channel> &channels, std::vector<Client> &clients, Client &client, std::string command)
{
	std::string cmd;
	RemoveUnwantedChars(command);
	std::stringstream buffer(command);

	if (client.getUserAuth() == 0)
		return (SendError(client, ERR_NOTREGISTERED(client.getNickName(), client.GetHostname())));
	while (getline(buffer, cmd, ' '))
	{
		if (!cmd.empty())
			break;
	}
	if (cmd.empty())
		return 0;
	RemoveUnwantedChars(cmd);
	StrToUpper(cmd);
	// std::cout << ">" << cmd << "<" << std::endl;
	// we should come up with a clever way for command dispatching (this works for the moment)
	if ("JOIN" == cmd)
		Join(&client, channels, command);
	else if ("MODE" == cmd)
		Mode(&client, channels, command);
	else if ("PART" == cmd)
		Part(&client, channels, command);
	else if ("PRIVMSG" == cmd)
		Privmsg(clients, client, channels, command);
	else if ("TOPIC" == cmd)
		Topic(channels, client, command);
	else if ("KICK" == cmd)
		Kick(command, channels, client);
	else if ("INVITE" == cmd)
		Invite(client, clients, channels, command);
	else
		SendError(client, ERR_UNKNOWNCOMMAND(client.getNickName(), client.GetHostname(), client.getrecentCmd()));
	return 0;
}
