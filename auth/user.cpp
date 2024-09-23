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
	if (!client.user_name.empty() || !client.real_name.empty())
	{
		error_handler(client, 462);
		return -1;
	}
	return 0;
}

int parseArgs(std::string data, std::vector<std::string> &parsed_args)
{
	std::stringstream buffer(data);
	std::string temp;
	std::string realname;

	while (std::getline(buffer, temp, ' '))
	{
		if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
			break;
	}
	while (std::getline(buffer, temp, ' '))
	{
		if (temp.empty())
		{
			while (getline(buffer, temp, ' '))
			{
				if (!temp.empty() && (temp[0] != '\0' && temp[0] != ' ' && temp[0] != '\n'))
					break;
			}
		}
		parsed_args.push_back(temp);
	}
	return 0;
}

int fillupCredentials(client_credentials &client, std::vector<std::string> parsed_args)
{
	if (parsed_args.size() < 4)
		return (error_handler(client, 461));
	if (parsed_args[3][0] == ':' && (parsed_args[3].length() < 2 && parsed_args.size() < 5))
		return (error_handler(client, 461));
	client.user_name = parsed_args[0];
	if (parsed_args[3][0] == ':')
	{
		if (parsed_args[3].length() < 2) // user g g g : name name
		{
			for (size_t i = 4; i < parsed_args.size(); i++)
				client.real_name += parsed_args[i];
		}
		else if (parsed_args.size() >= 4) // user g g g :name / user g g g :name name...
		{
			parsed_args[3].erase(0, 1);
			client.real_name = parsed_args[3];
			for (size_t i = 4; i < parsed_args.size(); i++)
				client.real_name += (" " + parsed_args[i]);
		}
	}
	else // user g g g name
		client.real_name = parsed_args[3];

	return 0;
}

int user(client_credentials &client, std::string data)
{
	std::string str;
	std::vector<std::string> parsed_args;
	std::string realname;

	if (client.user_auth == 1)
		return (error_handler(client, 462));
	if (!data.empty() && data[data.length() - 1] == '\n')
		data.erase(data.length() - 1, data.length());
	parseArgs(data, parsed_args);
	fillupCredentials(client, parsed_args);
	std::cout << "user = " << client.user_name << std::endl;
	std::cout << "real= " << client.real_name << std::endl;
	return 0;
}
// user a a aa  bug
// warning new line at last still there
// Command: USER            igonred    ignored
// Parameters: <username> <hostname> <servername> <realname>
// Example: USER guest tolmoon tolsun :Ronnie Reagan