
#include "../irc.hpp"

int sendAutheticationSuccess(client_credentials &client_cred)
{
	SendError(client_cred, RPL_WELCOME(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_YOURHOST(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_CREATED(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_MYINFO(client_cred.getNickName(), client_cred.GetHostname()));
	return 0;
}

int checkIfAuthComplete(client_credentials &client)
{
	if ((client.getPassValid() == 1 && client.getNickName() != "*") &&
		(!client.getUserName().empty() && !client.getNickName().empty()))
	{
		client.setUserAuth(1);
		sendAutheticationSuccess(client);
	}
	return 0;
}

int try_auth_commands(std::vector<client_credentials> &client_cred, int index, std::string cmd, ServerInfo &server_info)
{
	char c;
	std::string cmd_res;
	std::stringstream buffer(cmd);
	size_t i = 0;
	int status = 0;

	getline(buffer, cmd_res, ' ');
	while (cmd_res.empty()) // handles this case "  pass"
		getline(buffer, cmd_res, ' ');
	// std::cout << cmd << "|" << std::endl;
	// std::cout << cmd_res << "|" << std::endl;
	if (cmd_res.empty() || cmd_res[0] == '\n')
		return 0;
	// while (i < cmd.size() && cmd[i] != ' ' && cmd[i] != '\n' && cmd[i] != ':')
	// {
	//     cmd_res += cmd[i];
	//     i++;
	// }
	// i = 0;
	std::stringstream newline(cmd_res);
	getline(newline, cmd_res, '\n');
	std::cout << cmd_res << "|" << std::endl;
	while (i < cmd_res.size())
	{
		c = toupper(cmd_res[i]);
		cmd_res[i] = c;
		i++;
	}
	if (cmd_res != "PASS" && client_cred[index].getPassValid() == 0)
		return (SendError(client_cred[index], ERR_NOTREGISTERED(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	if (cmd_res == "NICK") // ongoing
		nick(client_cred, cmd, index);
	else if (cmd_res == "USER") // still needs testing
		user(client_cred[index], cmd);
	else if (cmd_res == "PASS") // no bugs so far
		pass(client_cred, cmd, index, server_info);
	else
		status = -1;
	if (client_cred[index].getUserAuth() == 0)
		checkIfAuthComplete(client_cred[index]);
	return status;
}
