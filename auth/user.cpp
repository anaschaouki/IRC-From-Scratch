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
int check_if_regist(client_credentials &client_cred)
{
	if (!client_cred.user_name.empty() || !client_cred.real_name.empty())
	{
		error_handler(client_cred, 462);
		return -1;
	}
	return 0;
}

int user(std::vector<client_credentials> &client_cred, std::string data, size_t index)
{
	std::string str;
	std::vector<std::string> result;
	std::string realname;

	if (client_cred[index].user_auth == 1)
		return (error_handler(client_cred[index], 462));
	if (!data.empty() && data[data.length() - 1] == '\n')
		data.erase(data.length() - 1, data.length());
	std::stringstream buffer(data);
	std::getline(buffer, str, ' ');
	while (str.empty())
		std::getline(buffer, str, ' ');
	while (std::getline(buffer, str, ' '))
	{
		while (str.empty())
			std::getline(buffer, str, ' ');
		std::cout << "lo7 " << str << std::endl;
		result.push_back(str);
	}
	std::cout << "latay " << result.size() << std::endl;
	std::cout << "lakhar >" << result[3] << "< | >" << result[3].length() << std::endl;
	if (result.size() < 4)
		return (error_handler(client_cred[index], 461));
	if (result[3][0] == ':' && (result[3].length() < 2 && result.size() < 5))
		return (error_handler(client_cred[index], 461));
	client_cred[index].user_name = result[0];
	if (result[3][0] == ':')
	{
		if (result[3].length() < 2) // user g g g : name name
		{
			for (size_t i = 4; i < result.size(); i++)
				client_cred[index].real_name += result[i];
		}
		if (result.size() >= 4) // user g g g :name / user g g g :name name...
		{
			puts("haaah");
			std::cout << ">" << result[3] << "<" << std::endl;
			result[3].erase(0, 1);
			client_cred[index].real_name = result[3];
			for (size_t i = 4; i < result.size(); i++)
				client_cred[index].real_name += (" " + result[i]);
		}
	}
	else // user g g g name
		client_cred[index].real_name = result[3];
	std::cout << "user = " << client_cred[index].user_name << std::endl;
	std::cout << "real= " << client_cred[index].real_name << std::endl;
	return 0;
}
// user a a aa  bug
// warning new line at last still there
// Command: USER            igonred    ignored
// Parameters: <username> <hostname> <servername> <realname>
// Example: USER guest tolmoon tolsun :Ronnie Reagan