
#include "../irc.hpp"

int	StrToUpper(std::string &str)
{
	for (size_t i = 0; i < str.size(); i++)
		str[i] = toupper(str[i]);
	return 0;
}

int	RemoveUnwantedChars(std::string &cmd)
{
	if (cmd[cmd.length() - 1] == '\n')
		cmd.erase(cmd.length() - 1, cmd.length());
	if (cmd[cmd.length() - 1] == '\r')
		cmd.erase(cmd.length() - 1, cmd.length());
	return 0;
}

int try_commands(std::vector<Channel> &channels, std::vector<client_credentials> clients, client_credentials &client, std::string command)
{
	std::string cmd;
	std::stringstream buffer(command);

	if (client.getUserAuth() == 0)
	{
		puts("kifach");
		return (SendError(client, ERR_NOTREGISTERED(client.getNickName(), client.GetHostname())));
	}
	getline(buffer, cmd, ' ');
	while (cmd.empty())
		getline(buffer, cmd, ' ');
	if (cmd.empty())
		return 0;
	RemoveUnwantedChars(cmd);
	RemoveUnwantedChars(command);
	client.setrecentCmd(cmd);
	StrToUpper(cmd);
	std::cout << ">" << cmd << "<" << std::endl;
	// we should come up with a clever way for command dispatching (this works for the moment)
	if ("JOIN" == cmd)
		Join(&client, channels, command);
	else if ("PART" == cmd)
		Part(&client, channels, command);
	else if ("PRIVMSG" == cmd)
		privmsg(clients, client, channels, command);
	else if ("TOPIC" == cmd)
		topic(channels, client, command);
	else if ("KICK" == cmd)
		kick(command, channels, clients, client);
	else if ("INVITE" == cmd)
		Invite(client, channels, command);
	else
		SendError(client,  ERR_UNKNOWNCOMMAND(client.getNickName(), client.GetHostname(), client.getrecentCmd()));
	return 0;
}