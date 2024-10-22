
#include "../irc.hpp"

int try_commands(std::vector<Channel> &channels, std::vector<client_credentials> clients, client_credentials &client, std::string command)
{
	std::string cmd;
	std::stringstream buffer(command);

	if (client.getUserAuth() == 0)
		return (SendError(client, ERR_NOTREGISTERED(client.getNickName(), client.GetHostname())));
	getline(buffer, cmd, ' ');
	while (cmd.empty())
		getline(buffer, cmd, ' ');
	if (cmd.empty())
		return 0;
	if (cmd[cmd.length() - 1] == '\n')
		cmd.erase(cmd.length() - 1, cmd.length());
	std::cout << ">" << cmd << "<" << std::endl;
	client.setrecentCmd(cmd);
	for (size_t i = 0; i < cmd.size(); i++)
		cmd[i] = toupper(cmd[i]);
	std::cout << ">" << cmd << "<" << std::endl;
	// we should come up with a clever way for command dispatching (this works for the moment)
	if ("JOIN" == cmd)
		Join(&client, channels, command);
	else if ("PART" == cmd)
		Part(&client, channels, command);
	else if ("PRIVMSG" == cmd)
		privmsg(clients, client, command);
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