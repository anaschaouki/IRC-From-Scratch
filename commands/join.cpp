
#include "../irc.hpp"

int join_cmd(std::string channel_info, std::vector<Channel> &channel_vec, client_credentials &client)
{
	(void)channel_vec;
	(void)client;
	std::string name;
	std::string password;
	std::string temp;
	std::stringstream buffer(channel_info);
	getline(buffer, temp, ' ');
	getline(buffer, name, ' ');
	getline(buffer, password, ' ');
	std::cout << "name = " << name << std::endl;
	std::cout << "password = " << password << std::endl;
	return 0;
}