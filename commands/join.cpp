
#include "../irc.hpp"

// int parse_channels(std::map<std::string, std::string> &channels, std::string chnl_str)
// {
// 	std::stringstream buffer(chnl_str);
// 	std::string temp;
// 	while (getline(buffer, temp, ','))
// 		channels[temp];
// 	return (0);
// }

// int parse_passwords(std::map<std::string, std::string> &passwords, std::string pswd_str)
// {
// 	std::stringstream buffer(pswd_str);
// 	std::string temp;
// 	std::map<std::string, std::string>::iterator iter;

// 	iter = passwords.begin();
// 	while (getline(buffer, temp, ',') && iter != passwords.end())
// 	{
// 		passwords[iter->first] = temp;
// 		iter++;
// 	}
// 	return (0);
// }

// int check_chnl(std::map<std::string, std::string>::iterator channel, std::vector<Channel> channel_vec)
// {
// 	if (channel_vec.size() < 1)
// 		return -1;
// 	for (size_t i = 0; i < channel_vec.size(); i++)
// 		if (channel->first == channel_vec[i].name)
// 			return 0;
// 	return -1;
// }

// expected command join channel,channel password,password
// split them using space as a delimiter
// send eache splited part example channel,channel to the channel parser
// and it will fill out the map of channels[key,value] for you capiche

// still didn't take the edge cases in consideration ඞsus

// so far if the command is used correctly data is collected perfectly

// next ill search the channel map  to see if it contains the requested channel

// all the above is done

// if the channel exists i'll see if the password correct then add the user to it
// else ill throw an error of wrong password or something tanchof lman

// else if not exist ill create a channel class intialize it with name and password
// then ill add it to the official channel vector
// lastly i'll add the user who used the command
// ps if command args are more than two it aint it mate
int join_cmd(std::string channel_info, std::vector<Channel> &channel_vec, client_credentials &client)
{
	(void)channel_vec;
	(void)channel_info;
	(void)client;
	// std::map<std::string, std::string> channels;
	// std::stringstream buffer(channel_info);
	// std::string temp;
	// getline(buffer, temp, ' ');
	// getline(buffer, temp, ' ');
	// parse_channels(channels, temp);
	// getline(buffer, temp, ' ');
	// parse_passwords(channels, temp);
	// std::map<std::string, std::string>::iterator iter = channels.begin();
	// // while (iter != channels.end())
	// // {
	// // 	std::cout << "channel: " << iter->first << std::endl;
	// // 	std::cout << "password: " << iter->second << std::endl;
	// // 	iter++;
	// // }
	// while (iter != channels.end())
	// {
	// 	int i = check_chnl(iter, channel_vec);
	// 	std::cout << "result = " << i << std::endl;
	// 	iter++;
	// }
	return 0;
}