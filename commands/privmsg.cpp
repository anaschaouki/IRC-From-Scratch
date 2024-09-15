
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

	while (cmd.empty())
		getline(buffer, cmd, ' ');
	while (target.empty())
		getline(buffer, target, ' ');
	if (!target.empty())
		getTargets(target, targets);
	while (message.empty())
		getline(buffer, message, ' ');
	std::cout << "1 >" << cmd << "<" << std::endl;
	std::cout << "2 >" << target << "<" << std::endl;
	std::cout << "3 >" << message << "<" << std::endl;
	// if message is missing error here
	return 0;
}

int checkIfTargetExist(std::vector<client_credentials> &clients, std::string target, client_credentials &target_info)
{
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (clients[i].nick_name[clients[i].nick_name.length() - 1] == '\r')
			clients[i].nick_name.erase(clients[i].nick_name.length() - 1, clients[i].nick_name.length());
		std::cout << ">" << clients[i].nick_name << "<" << ">" << target << "<" << std::endl;
		std::cout << ">" << clients[i].nick_name.length() << "<" << ">" << target.length() << "<" << std::endl;
		if (clients[i].nick_name == target)
		{
			target_info = clients[i];
			return 1;
		}
	}
	return 0;
}

int privmsg(std::vector<client_credentials> &clients, client_credentials &client, std::string command)
{
	std::vector<std::string> targets;
	std::string message;
	size_t message_len;
	client_credentials target_info;
	getData(command, targets, message);
	for (size_t i = 0; i < targets.size(); i++)
	{
		if (checkIfTargetExist(clients, targets[i], target_info) == 0)
		{
			puts("in");
			if (!message.empty() && message[message.length() - 1] == '\n')
				message.erase(message.length() - 1, message.length());
			client.recent_cmd = message;
			error_handler(client, 401);
		}
		else
		{
			message_len = strlen(message.c_str());
			if (send(target_info.fd, message.c_str(), message_len, 0) != message_len)
				std::cerr << "Error: " << "failed to send message to target !" << std::endl;
		}
	}

	return 0;
}