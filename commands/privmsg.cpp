#include "../irc.hpp"

int	CheckIfChannelExist(std::deque<Channel> &channels, Client *client,  std::string &target, std::string &message)
{
	//check the mods vector as well
	// privileges too 
	int	userIn = FALSE;

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (CapitalizeString(channels[i].GetChannelName()) == CapitalizeString(target))
		{
			for (size_t d = 0; d < channels[i].GetChannelMembers().size(); d++)
			{
				if (client->getNickName() == channels[i].GetChannelMembers()[d]->getNickName())
					userIn = TRUE;
			}
			for (size_t d = 0; d < channels[i].GetChannelModerators().size(); d++)
			{
				if (client->getNickName() == channels[i].GetChannelModerators()[d]->getNickName())
					userIn = TRUE;
			}
			if (userIn != TRUE)
				SendError(client, ERR_CANNOTSENDTOCHAN(client->GetHostname(), client->getNickName(), target));
			else
				BroadcastReply(channels[i], client, RPL_SENDMSG(client->getNickName(), client->getUserName(), client->GetIpAddr(), channels[i].GetChannelName(), message));
			return TRUE;
		}
	}
	SendError(client, ERR_NOSUCHCHANNEL(client->GetHostname(), client->getNickName(), target));
	return FALSE;
}

int CheckIfTargetExist(std::deque<Client*> &clients, Client *client, std::string target, std::string &message)
{
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (CapitalizeString(clients[i]->getNickName()) == CapitalizeString(target) && clients[i]->getUserAuth() == 1)
		{
			std::cout << client->getNickName() << " " << client->GetIpAddr() << client << std::endl;
			SendReply(clients[i], RPL_SENDMSG(client->getNickName(), client->getUserName(), client->GetIpAddr(), target, message));
			return TRUE;
		}
	}
	SendError(client, ERR_NOSUCHNICK(client->GetHostname(), client->getNickName(), target));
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

int GetTargets(std::string &command, std::deque<std::string> &targets)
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

void GetData(std::string &command, std::deque<std::string> &targets, std::string &message)
{
	std::stringstream buffer(command);
	std::string placeholder;
	while (getline(buffer, placeholder, ' ') && placeholder.empty()){}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			targets.push_back(placeholder);
			return;
		}
		if (!placeholder.empty())
		{
			GetTargets(placeholder, targets);
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
			GetInputAfterColon(buffer, placeholder);
		if (!placeholder.empty())
		{
			message = placeholder;
			break;
		}
	}
	placeholder.clear();
	buffer.clear();
}

int Privmsg(std::deque<Client*> &clients, Client *client, std::deque<Channel> &channels, std::string command)
{
	std::deque<std::string> targets;
	std::string message;

	GetData(command, targets, message);
	if (targets.empty())
		return (SendError(client, ERR_NORECIPIENT(client->GetHostname(), client->getNickName(), "PRIVMSG")));
	if (message.empty())
		return (SendError(client, ERR_NOTEXTTOSEND(client->GetHostname(), client->getNickName())));
	for (size_t i = 0; i < targets.size(); i++)
	{
		std::cout << "Target >" << targets[i] << "<" << std::endl;
		if (targets[i][0] != '#')
			CheckIfTargetExist(clients, client, targets[i], message);
		else
			CheckIfChannelExist(channels, client, targets[i], message);
	}
	return 0;
}
