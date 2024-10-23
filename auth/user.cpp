/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/03 19:06:22 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/13 22:41:50 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int getParsedRealname(std::stringstream &buffer, std::string &realname)
{
	std::string placeholder;

	if (realname.empty())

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
				realname = placeholder;
			placeholder.clear();
			while (getline(buffer, placeholder, ' '))
			{
				realname += " " + placeholder; //space is added because of getline returns empty when space is detected
				placeholder.clear();
			}
			break;
		}
		else if (!placeholder.empty())
		{
			realname = placeholder;
			break;
		}
	}
		
	return 0;
}

int ParseCommand(client_credentials &client, std::string &command, std::string &username, std::string &realname)
{
	std::stringstream buffer(command);
	std::string placeholder;

	while (getline(buffer, placeholder, ' ')) // skip USER
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
			break;
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' ')) // take username aka first argument in user command
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
		{
			username = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n'))
			break;
	}
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && (placeholder[0] != ' ' && placeholder[0] != '\n')) // both loops to skip uncollected args
			break;
	}
	placeholder.clear();
	getParsedRealname(buffer, realname);
	client.setUserName(username);
	client.setRealName(realname);
	if (username.empty() || realname.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	return 0;
}
// >user a a a    < bug
int user(client_credentials &client, std::string data)
{
	std::string str;
	std::string username;
	std::string realname;

	if (client.getUserAuth() == 1)
		return (SendError(client, ERR_ALREADYREGISTERED(client.getNickName(), client.GetHostname())));
	if (!data.empty() && data[data.length() - 1] == '\n')
		data.erase(data.length() - 1, data.length());
	ParseCommand(client, data, username, realname);
	std::cout << "user = " << client.getUserName() << std::endl;
	std::cout << "real= " << client.getRealName() << std::endl;
	return 0;
}
// user a a aa  bug
// warning new line at last still there
// Command: USER            igonred    ignored
// Parameters: <username> <hostname> <servername> <realname>
// Example: USER guest tolmoon tolsun :Ronnie Reagan