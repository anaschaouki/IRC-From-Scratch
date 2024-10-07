
#include "../irc.hpp"

int try_commands(std::vector<Channel> &channel_list, std::vector<client_credentials> clients, client_credentials &client, std::string command)
{
	(void)channel_list;
	std::string cmd;
	std::stringstream buffer(command);

	if (client.getUserAuth() == 0)
		return (SendError(client, ERR_NOTREGISTERED(client, client.getNickName(), client.GetHostname())));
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
	if ("JOIN" == cmd)
		join_cmd(command, channel_list, client);
	else if ("PRIVMSG" == cmd)
		privmsg(clients, client, command);
	else if ("TOPIC" == cmd)
		topic(channel_list, client, command);
	else if ("KICK" == cmd)
		kick(command, channel_list, clients, client);
	else
		SendError(client,  ERR_UNKNOWNCOMMAND(client.getNickName(), client.GetHostname(), client.getrecentCmd()));
	return 0;
}