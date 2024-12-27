/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 02:21:18 by anchaouk          #+#    #+#             */
/*   Updated: 2024/12/03 22:06:02 by hlaadiou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	CheckForDups(std::deque<Client*> &clients, int index, std::string nickname)
{
	for (size_t i = 0; i < clients.size();i++)
	{
		if (CapitalizeString(clients[i]->getNickName()) == CapitalizeString(nickname))
		{
			if (clients[i] == clients[index])
				return 1;
			SendError(clients[index], ERR_NICKNAMEINUSE(clients[index]->getNickName(), clients[index]->GetHostname()));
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

int	ParseCommand(std::stringstream &buffer, std::deque<Client*> &clients, size_t index, std::string &nickName)
{
	std::string placeholder;

	while (getline(buffer, placeholder, ' ') && placeholder.empty()){}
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
		return (SendError(clients[index], ERR_NONICKNAMEGIVEN(clients[index]->getNickName(), clients[index]->GetHostname())));
	if (checkFirstCharacter(placeholder[0]) != 0)
		return (SendError(clients[index], ERR_ERRONEUSNICKNAME(placeholder, clients[index]->GetHostname())));
	for (size_t i = 1; i < placeholder.size(); i++)
	{
		if (checkParsedCharacter(placeholder[i]) == -1)
			return (SendError(clients[index],  ERR_ERRONEUSNICKNAME(placeholder, clients[index]->GetHostname())));
	}
	nickName = placeholder;
	return 0;
}

int Nick(std::deque<Client*> &clients, std::deque<Channel> &channels, std::string command, size_t index)
{
	std::stringstream buffer(command);
	std::string nickName;
	
	if (ParseCommand(buffer, clients, index, nickName) == 0)
	{
		if (nickName.size() > 9)
			return(SendError(clients[index], ERR_ERRONEUSNICKNAME(nickName, clients[index]->GetHostname())));
		if (CheckForDups(clients, index, nickName) == 0)
		{
			if (clients[index]->getNickName() != "*" && clients[index]->getUserAuth() == 1)
			{
				if (clients[index]->GetChannelsJoined().size() == 0)
					SendReply(clients[index], RPL_NICK(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr(), nickName));
				else
				{
					SendReply(clients[index], RPL_NICK(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr(), nickName));
					BroadcastReplyForAll(clients[index], channels, RPL_NICK(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr(), nickName));
				}
			}
			clients[index]->setNickName(nickName);
		}
	}
	return 0;
}
