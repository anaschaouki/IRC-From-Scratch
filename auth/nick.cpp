/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 02:21:18 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 06:26:42 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	CheckForDups(std::vector<client_credentials> clients, int index, std::string nickname)
{
	for (size_t i = 0; i < clients.size();i++)
	{
		if (clients[i].getNickName() == nickname)
		{
			SendError(clients[index], ERR_NICKNAMEINUSE(clients[index].getNickName(), clients[index].GetHostname()));
			return 1;
		}
	}
	return 0;
}

int check_ifalphanum(char c)
{
	if (isdigit(c) || isalpha(c) || c == '\n' || c == '\r' || c == '_')
		return 0;
	return -1;
}

// pass bug not enough...
// duplicated nicks check for them
int nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index)
{
	std::stringstream buffer(nickname);
	std::string str;
	std::vector<std::string> result;
	size_t i;

	i = 0;
	std::cout << "og =" << nickname << std::endl;
	while (std::getline(buffer, str, ' '))
	{
		if (str[0] != '\0' && str[0] != ' ' && str[0] != '\n')
			result.push_back(str);
	}
	if (result.size() == 1 || (result.size() == 2 && result[1][0] == ':'))
		return (SendError(client_cred[index], ERR_NONICKNAMEGIVEN(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	else
	{
		if (!result[1].empty() && result[1][result[1].length() - 1] == '\n')
			result[1].erase(result[1].length() - 1, result[1].length());
		while (i < result[1].size())
		{
			if (check_ifalphanum(result[1][i]) == -1)
				return (SendError(client_cred[index],  ERR_ERRONEUSNICKNAME(client_cred[index].getNickName(), client_cred[index].GetHostname())));
			i++;
		}
	}
	while (i < client_cred.size())
	{
		if (client_cred[i].getNickName() == result[1] && i != index)
			return (SendError(client_cred[index], ERR_NICKNAMEINUSE(client_cred[index].getNickName(), client_cred[index].GetHostname())));
		i++;
	}
	if (CheckForDups(client_cred, index, result[1]) == 0)
	{
		client_cred[index].setNickName(result[1]);
		std::cout << "Your are known now as " << result[1] << std::endl;
	}
	return 0;
}
