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

// checks if the user already registered
int check_if_regist(client_credentials &client)
{
	if (!client.getUserName().empty() || !client.getNickName().empty())
	{
		SendError(client, ERR_ALREADYREGISTERED(client.getNickName(), client.GetHostname()));
		return -1;
	}
	return 0;
}

int fillupCredentials(client_credentials &client, std::vector<std::string> parsed_args)
{
	std::string realname;
	size_t		index;
	if (parsed_args.size() < 4)
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	if (parsed_args[3][0] == ':' && (parsed_args[3].length() < 2 && parsed_args.size() < 5))
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	client.setUserName(parsed_args[0]);
	if (parsed_args[3][0] == ':')
	{
		if (parsed_args[3].length() == 1) // user g g g : name name
		{
			index = 4;
			while (index < parsed_args.size() && parsed_args[index] == " ") // might remove this after checking if spaces after : are in 
				index++;
			while  (index < parsed_args.size())
			{
				realname += parsed_args[index];
				index++;
			}
		}
		else if (parsed_args.size() >= 4) // user g g g :name / user g g g :name name...
		{
			parsed_args[3].erase(0, 1);
			realname = parsed_args[3];
			for (size_t i = 4; i < parsed_args.size(); i++)
				realname += (parsed_args[i]);
		}
	}
	else // user g g g name
		realname = parsed_args[3];
	client.setRealName(realname);
	return 0;
}

int parseArgs(std::string data, std::vector<std::string> &parsed_args)
{
	std::stringstream buffer(data);
	std::string temp;

	while (std::getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			break; 
	}
	temp.clear();
	while (std::getline(buffer, temp, ' '))
	{
		if (parsed_args.size() == 3 && temp[0] == ':')
		{
			std::cout << "pushed >" << temp << "<" <<std::endl;
			parsed_args.push_back(temp);
			while (std::getline(buffer, temp, ' '))
			{
				std::cout << "pushed >" << temp << "<" <<std::endl;
				if (temp.empty())
					parsed_args.push_back(" ");
				else
				{
					temp += ' ';
					parsed_args.push_back(temp);
				}
			}
		}
		else if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
		{
			parsed_args.push_back(temp);
			temp.clear();
		}
	}
	return 0;
}

// >user a a a    < bug
int user(client_credentials &client, std::string data)
{
	std::string str;
	std::vector<std::string> parsed_args;
	std::string realname;

	if (client.getUserAuth() == 1)
		return (SendError(client, ERR_ALREADYREGISTERED(client.getNickName(), client.GetHostname())));
	if (!data.empty() && data[data.length() - 1] == '\n')
		data.erase(data.length() - 1, data.length());
	parseArgs(data, parsed_args);
	fillupCredentials(client, parsed_args);
	std::cout << "user = " << client.getUserName() << std::endl;
	std::cout << "real= " << client.getRealName() << std::endl;
	return 0;
}
// user a a aa  bug
// warning new line at last still there
// Command: USER            igonred    ignored
// Parameters: <username> <hostname> <servername> <realname>
// Example: USER guest tolmoon tolsun :Ronnie Reagan