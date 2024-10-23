
#include "../irc.hpp"

int	CheckIfChannelExist(std::vector<Channel> &channels, client_credentials &client,  std::string &target, Channel &targetChannel)
{
	(void)channels;
	(void)client;
	(void)target;
	(void)targetChannel;
	//check the mods vector as well
	// privileges too 
	// int	userIn = FALSE;

	// for (size_t i = 0; i < channels.size(); i++)
	// {
	// 	if (channels[i].getChannelName() == target)
	// 	{
	// 		targetChannel = channels[i]; //  needs overloaded operator in class Channel
	// 		for (size_t d = 0; d < targetChannel.getChannelMembers().size(); d++)
	// 		{
	// 			if (client.getNickName() == targetChannel.getChannelMembers()[d]->getNickName())
	// 				userIn = TRUE;
	// 		}
	// 		if (userIn != TRUE)
	// 			SendError(client, ERR_CANNOTSENDTOCHAN(client.GetHostname(), client.getNickName(), target));
	// 		return TRUE;		
	// 	}
	// }
	SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), target));
	return FALSE;
}

int GetTargets(std::string &command, std::vector<std::string> &targets)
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


int checkIfTargetExist(std::vector<client_credentials> &clients, client_credentials &client, std::string target, client_credentials &targetUser)
{
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (clients[i].getNickName()[clients[i].getNickName().length() - 1] == '\r')
			clients[i].getNickName().erase(clients[i].getNickName().length() - 1, clients[i].getNickName().length());
		std::cout << ">" << clients[i].getNickName() << "<" << ">" << target << "<" << std::endl;
		std::cout << ">" << clients[i].getNickName().length() << "<" << ">" << target.length() << "<" << std::endl;
		if (clients[i].getNickName() == target)
		{
			targetUser = clients[i];
			return TRUE;
		}
	}
	SendError(client, ERR_NOSUCHNICK(client.GetHostname(), client.getNickName(), target));
	return FALSE;
}

int GetParsedMessage(std::stringstream &buffer, std::string &message)
{
	std::string placeholder;
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			if (placeholder.length() > 1)
				placeholder.erase(0, 1);
			else
			{
				placeholder.clear();
				while (getline(buffer, placeholder, ' '))
				{
					if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
						break;
				}
			}
			if (!placeholder.empty())
				message = placeholder;
			placeholder.clear();
			while (getline(buffer, placeholder, ' '))
			{
				message += " " + placeholder; //space is added because of getline returns empty when space is detected
				placeholder.clear();
			}
			break;
		}
		else if (!placeholder.empty())
		{
			message = placeholder;
			break;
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
		GetTargets(target, targets);
	GetParsedMessage(buffer, message);
	buffer.clear();
	std::cout << "1 >" << cmd << "<" << std::endl;
	std::cout << "2 >" << target << "<" << std::endl;
	std::cout << "3 >" << message << "<" << std::endl;
	return 0;
}

// until channels are done then add channel features
// add : hi dude you forgot to add this feature
int privmsg(std::vector<client_credentials> &clients, client_credentials &client, std::vector<Channel> &channels, std::string command)
{
	std::vector<std::string> targets;
	std::string message;
	client_credentials	targetUser;
	Channel				targetChannel;


	getData(command, targets, message);
	std::cout << targets.size() << std::endl;
	if (targets.empty() && message.empty())
		return (SendError(client, ERR_NORECIPIENT(client.GetHostname(), client.getNickName(), "PRIVMSG")));
	if (message.empty())
		return (SendError(client, ERR_NOTEXTTOSEND(client.GetHostname(), client.getNickName())));

	for (size_t i = 0; i < targets.size(); i++)
	{
		if (targets[i][0] != '#')
		{
			if (checkIfTargetExist(clients, client, targets[i], targetUser) == TRUE)
				SendReply(targetUser, RPL_SENDMSG(client.GetHostname(), client.getNickName(), targets[i], message));
		}
		else
		{
			if (CheckIfChannelExist(channels, client, targets[i], targetChannel) == TRUE)
				BroadcastReply(client, targetChannel, message);
		}
	}

	return 0;
}