
#include "../irc.hpp"

int sendAutheticationSuccess(client_credentials &client_cred)
{
	SendError(client_cred, RPL_WELCOME(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_YOURHOST(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_CREATED(client_cred.getNickName(), client_cred.GetHostname()));
	SendError(client_cred, RPL_MYINFO(client_cred.getNickName(), client_cred.GetHostname()));
	// might need to add RPL_ISUPPORT (005)
	return 0;
}

int checkIfAuthComplete(client_credentials &client)
{
	if ((client.getPassValid() == 1 && client.getNickName() != "*") &&
		(!client.getUserName().empty() && !client.getNickName().empty()) && !client.getRealName().empty())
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
	RemoveUnwantedChars(cmd);
	std::stringstream buffer(cmd);
	size_t i = 0;
	int status = -1;

	while (getline(buffer, cmd_res, ' ')) // handles this case "  pass"
	{
		if (!cmd.empty())
			break;
	}
	if (cmd_res.empty())
		return -1;
	std::cout << cmd_res << "|" << std::endl;
	while (i < cmd_res.size())
	{
		c = toupper(cmd_res[i]);
		cmd_res[i] = c;
		i++;
	}
	std::cout << "up cmd >"<< cmd_res << "<" << std::endl;
	if (cmd_res != "PASS" && client_cred[index].getPassValid() == 0)
		return (SendError(client_cred[index], ERR_NOTREGISTERED(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	if (cmd_res == "NICK") // ongoing
		nick(client_cred, cmd, index);
	else if (cmd_res == "USER") // still needs testing
		user(client_cred[index], cmd);
	else if (cmd_res == "PASS") // no bugs so far
		pass(client_cred, cmd, index, server_info);
	else
		status = 0;
	if (client_cred[index].getUserAuth() == 0)
		checkIfAuthComplete(client_cred[index]);
	return status;
}
