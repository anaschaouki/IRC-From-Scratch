
#include "../irc.hpp"

int getTargets(std::string &command, std::vector<std::string> &targets)
{
	std::stringstream buffer(command);
	std::string temp;
	while (getline(buffer, temp, ','))
	{
		if (!temp.empty())
		{
			if (temp[temp.length() - 1] == '\n')
				temp.erase(temp.length() - 1, temp.length());
			targets.push_back(temp);
		}
	}
	return 0;
}

int getData(std::string &command, std::vector<std::string> &targets, std::string &message)
{
	std::string cmd;
	std::string target;

	std::stringstream buffer(command);

	while (getline(buffer, cmd, ' '))
	{
		if (!cmd.empty() && (cmd[0] != '\0' && cmd[0] != ' ' && cmd[0] != '\n'))
			break;
	}
	while (getline(buffer, target, ' '))
	{
		if (!target.empty() && (target[0] != '\0' && target[0] != ' ' && target[0] != '\n'))
			break;
	}
	if (!target.empty())
		getTargets(target, targets);
	while (getline(buffer, message, ' '))
	{
		if (!message.empty() && (message[0] != '\0' && message[0] != ' ' && message[0] != '\n'))
			break;
	}
	buffer.clear();
	std::cout << "1 >" << cmd << "<" << std::endl;
	std::cout << "2 >" << target << "<" << std::endl;
	std::cout << "3 >" << message << "<" << std::endl;
	return 0;
}

int checkIfTargetExist(std::vector<client_credentials> &clients, std::string target, client_credentials &target_info)
{
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (clients[i].getNickName()[clients[i].getNickName().length() - 1] == '\r')
			clients[i].getNickName().erase(clients[i].getNickName().length() - 1, clients[i].getNickName().length());
		std::cout << ">" << clients[i].getNickName() << "<" << ">" << target << "<" << std::endl;
		std::cout << ">" << clients[i].getNickName().length() << "<" << ">" << target.length() << "<" << std::endl;
		if (clients[i].getNickName() == target)
		{
			target_info = clients[i];
			return 1;
		}
	}
	return 0;
}

// until channels are done then add channel features
// add : hi dude you forgot to add this feature
int privmsg(std::vector<client_credentials> &clients, client_credentials &client, std::string command)
{
	std::vector<std::string> targets;
	std::string message;
	ssize_t message_len;
	client_credentials target_info;
	getData(command, targets, message);
	std::cout << targets.size() << std::endl;
	if (message.empty() && targets.size() == 0)
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	if (message.empty())
		return (SendError(client, ERR_NOTEXTTOSEND(client.GetHostname(), client.getNickName())));

	for (size_t i = 0; i < targets.size(); i++)
	{
		if (checkIfTargetExist(clients, targets[i], target_info) == 0)
		{
			if (!message.empty() && message[message.length() - 1] == '\n')
				message.erase(message.length() - 1, message.length());
			client.setrecentCmd(message);
			SendError(client, ERR_NOSUCHNICK(client.getNickName(), targets[i], "to be tested"));
		}
		else
		{
			if (!message.empty() && message[message.length() - 1] != '\n')
				message += '\n';
			message_len = strlen(message.c_str());
			if (send(target_info.getFd(), message.c_str(), message_len, 0) != message_len)
				std::cerr << "Error: " << "failed to send message to target !" << std::endl;
		}
	}

	return 0;
}