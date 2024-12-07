
#include "../irc.hpp"

int sendAutheticationSuccess(Client *client)
{
	SendError(client, RPL_WELCOME(client->getNickName(), client->GetHostname()));
	SendError(client, RPL_YOURHOST(client->getNickName(), client->GetHostname()));
	SendError(client, RPL_CREATED(client->getNickName(), client->GetHostname()));
	SendError(client, RPL_MYINFO(client->getNickName(), client->GetHostname()));
	// might need to add RPL_ISUPPORT (005)
	return 0;
}

int checkIfAuthComplete(Client *client)
{
	if ((client->getPassValid() == 1 && client->getNickName() != "*") &&
		(!client->getUserName().empty() && !client->getNickName().empty()) && !client->getRealName().empty())
	{
		client->setUserAuth(1);
		sendAutheticationSuccess(client);
	}
	return 0;
}

int TryAuthCommands(std::deque<Client*> &clients, std::deque<Channel> channels, int index, std::string cmd, Server &server)
{
	RemoveUnwantedChars(cmd);
	std::stringstream	buffer(cmd);
	std::string 		command;
	int					status = -1;

	while (getline(buffer, command, ' ')) // handles this case "  pass"
	{
		if (!command.empty())
			break;
	}
	if (command.empty())
		return -1;
	command = CapitalizeString(command);
	if (command != "PASS" && clients[index]->getPassValid() == 0)
		return (SendError(clients[index], ERR_NOTREGISTERED(clients[index]->getNickName(), clients[index]->GetHostname())));
	if (command == "NICK") // ongoing
		Nick(clients, channels, cmd, index);
	else if (command == "USER") // still needs testing
		User(clients[index], cmd);
	else if (command == "PASS") // no bugs so far
		Pass(clients, cmd, index, server);
	else
		status = 0;
	if (clients[index]->getUserAuth() == 0)
		checkIfAuthComplete(clients[index]);
	return status;
}
