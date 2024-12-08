/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/03 19:06:22 by anchaouk          #+#    #+#             */
/*   Updated: 2024/11/07 19:44:25 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int CheckIfUserParsed(std::string name)
{
	for (size_t i = 0; i < name.size(); i++)
	{
		if (!isdigit(name[i]) && !isalpha(name[i]))
			return FALSE;
	}
	return TRUE;
}

int CheckIfRealNameParsed(std::string name)
{
	for (size_t i = 0; i < name.size(); i++)
	{
		if (!isalpha(name[i]) &&  name[i] != ' ')
			return FALSE;
	}
	return TRUE;
}


int ParseCommand(Client *client, std::string &command, std::string &userName, std::string &realName)
{
	std::stringstream	buffer(command);
	std::string			placeholder;

	while (getline(buffer, placeholder, ' ') && placeholder.empty()){}
	placeholder.clear();
	while (getline(buffer, placeholder, ' ')) // take username aka first argument in user command
	{
		if (!placeholder.empty())
		{
			if (placeholder[0] == ':')
				GetInputAfterColon(buffer, placeholder);
			userName = placeholder;
			break;
		}
	}
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty())
		{
			if (placeholder[0] == ':')
				GetInputAfterColon(buffer, placeholder);
			break;
		}
	}
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty())
		{
			if (placeholder[0] == ':')
				GetInputAfterColon(buffer, placeholder);
			break;
		}
	}
	while (getline(buffer, placeholder, ' ')) // take realname  aka first argument in user command
	{
		if (!placeholder.empty())
		{
			if (placeholder[0] == ':')
				GetInputAfterColon(buffer, placeholder);
			realName = placeholder;
			break;
		}
	}
	placeholder.clear();
	if (userName.empty() || realName.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client->getNickName(), client->GetHostname(), "USER")));
	if (CheckIfUserParsed(userName) == FALSE)
		return (SendError(client, ERR_USERINVALID(client->GetHostname(), client->getNickName())));
	if (CheckIfRealNameParsed(realName) == FALSE)
		return (SendError(client, ERR_REALNAMEINVALID(client->GetHostname(), client->getNickName())));
	return 0;
}

int User(Client *client, std::string command)
{
	std::string userName;
	std::string realName;

	if (client->getUserAuth() == 1)
		return (SendError(client, ERR_ALREADYREGISTERED(client->getNickName(), client->GetHostname())));
	if (ParseCommand(client, command, userName, realName) == 0)
	{
		client->setUserName(userName);
		client->setRealName(realName);
	}
	// std::cout << "user = " << client.getUserName() << std::endl;
	// std::cout << "real= " << client.getRealName() << std::endl;
	return 0;
}
