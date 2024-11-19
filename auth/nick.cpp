/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 02:21:18 by anchaouk          #+#    #+#             */
/*   Updated: 2024/11/17 21:05:50 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	CheckForDups(std::deque<Client> clients, int index, std::string nickname)
{
	for (size_t i = 0; i < clients.size();i++)
	{
		if (clients[i].getNickName() == nickname)
		{
			if (&clients[i] == &clients[index])
				return 1;
			SendError(clients[index], ERR_NICKNAMEINUSE(clients[index].getNickName(), clients[index].GetHostname()));
			return 1;
		}
	}
	return 0;
}

int checkParsedCharacter(char c)
{
	if (isdigit(c) || isalpha(c) || c == '[' || c == ']' || c == '_'
		|| c == '|' || c == '{' || c == '}' || c == '\\' || c == '^' || c == '-')
		return 0;
	return -1;
}

int	checkFirstCharacter(char c)
{
	if (isalpha(c) || c == '[' || c == ']' || c == '_'
		|| c == '|' || c == '{' || c == '}' || c == '\\' || c == '^')
		return 0;
	return -1;

}

// duplicated nicks check for them (fixed)
int nick(std::deque<Client> &client, std::vector<Channel> &channels, std::string command, size_t index)
{
	std::stringstream buffer(command);
	std::string placeholder;

	getline(buffer, placeholder, ' ');
	placeholder.clear();
	while (std::getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			GetInputAfterColon(buffer, placeholder);
			break;
		}
		if (!placeholder.empty())
			break;
	}
	if (placeholder.empty())
		return (SendError(client[index], ERR_NONICKNAMEGIVEN(client[index].getNickName(), client[index].GetHostname())));
	else
	{
		std::cout << "nick>" << placeholder << "<" << std::endl;
		if (checkFirstCharacter(placeholder[0]) != 0)
			return (SendError(client[index], ERR_ERRONEUSNICKNAME(placeholder, client[index].GetHostname())));
		for (size_t i = 1; i < placeholder.size(); i++)
		{
			if (checkParsedCharacter(placeholder[i]) == -1)
				return (SendError(client[index],  ERR_ERRONEUSNICKNAME(placeholder, client[index].GetHostname())));
		}
	}
	if (CheckForDups(client, index, placeholder) == 0)
	{
		if (client[index].getNickName() != "*" && client[index].getUserAuth() == 1)
		{
			SendReply(client[index], RPL_NICK(client[index].getNickName(), client[index].getUserName(), client[index].GetIpAddr(), placeholder));
			BroadcastReplyForAll(client[index], channels, RPL_NICK(client[index].getNickName(), client[index].getUserName(), client[index].GetIpAddr(), placeholder));
		}
		client[index].setNickName(placeholder);
		std::cout << "Your are known now as>" << placeholder << "<" << std::endl;
	}
	return 0;
}
