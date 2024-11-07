#include "../irc.hpp"

void	kickUser(Channel &channel, std::map<std::string, int> &vars)
{
	 if (vars["targetFlag"] == MEMBER)
	 {
		 /*
		 for (size_t i = 0; i < channel.GetChannelModerators()[vars["targetIndex"]]->getChannelsInvitedTo().size();i++)
		 {
		 	std::cout << "-----------------members------------------" << std::endl;
		 	std::cout << channel.GetChannelMembers()[vars["targetIndex"]]->getChannelsInvitedTo()[i] << std::endl;
		 	std::cout << "-------------------------------------" << std::endl;
		 }
		 */
		channel.GetChannelMembers()[vars["targetIndex"]]->eraseChannelInvitedTo(channel.GetChannelName());
		channel.UnsetChannelMember(vars["targetIndex"]);
	 }
	 else if (vars["targetFlag"] == MOD)
	 {
		 /*
		 for (size_t i = 0; i < channel.GetChannelMembers()[vars["targetIndex"]]->getChannelsInvitedTo().size();i++)
		 {
		 	std::cout << "-----------------mods------------------" << std::endl;
		 	std::cout << channel.GetChannelModerators()[vars["targetIndex"]]->getChannelsInvitedTo()[i] << std::endl;
		 	std::cout << "-------------------------------------" << std::endl;
		 }
		 */
		channel.GetChannelModerators()[vars["targetIndex"]]->eraseChannelInvitedTo(channel.GetChannelName());
		channel.UnsetChannelModerator(vars["targetIndex"]);
	 }
}

int	ExecuteCommand(Channel &channel, Client &client, std::string &targetName, std::map<std::string, int> &vars, std::string &reason)
{
	std::string	kickReply;
	kickReply = RPL_KICK(client.GetHostname(), client.getNickName(), targetName, reason);
	BroadcastReply(channel, kickReply);
	kickUser(channel, vars);	
	return 0;
}

void	InitVars(Channel &channel, Client &client, std::string targetName, std::map<std::string, int> &vars)
{
	size_t	clientIndex = 0;
	vars["clientIn"] = FALSE;
	vars["targetIn"] = FALSE;
	vars["isMod"] = FALSE;
	vars["targetIndex"] = 0;
	vars["targetFlag"] = MEMBER;
	if (SearchForClient(channel, targetName, clientIndex, MEMBER) == TRUE)
	{
		vars["targetIndex"] = clientIndex;
		vars["targetIn"] = TRUE;
	}
	if (SearchForClient(channel, targetName, clientIndex, MOD) == TRUE)
	{
		vars["targetIn"] = TRUE;
		vars["targetFlag"] = MOD;
		vars["targetIndex"] = clientIndex;
	}
	if (SearchForClient(channel, client.getNickName(), clientIndex, MEMBER) == TRUE)
		vars["clientIn"] = TRUE;
	if (SearchForClient(channel, client.getNickName(), clientIndex, MOD) == TRUE)
	{
		vars["clientIn"] = TRUE;
		vars["isMod"] = TRUE;
	}
}

int CheckForErrors(Client &client, std::vector<Channel> &channels, std::string &channelName, std::string &targetName, std::string &reason)
{
	int							channelExist = FALSE;
	std::map<std::string, int>	vars;

	if (channels.empty())
		return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channelName)));
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channelName == channels[i].GetChannelName())
		{
			channelExist = TRUE;
			InitVars(channels[i], client, targetName, vars);
			if (vars["clientIn"] == FALSE)
				return (SendError(client, ERR_NOTONCHANNEL(client.GetHostname(), channelName))); // add message in error handler
			else if (vars["targetIn"] == FALSE)
				return (SendError(client, ERR_USERNOTINCHANNEL(client.GetHostname(), channelName))); // add message in error handler
			else if (vars["isMod"] == FALSE)
				return (SendError(client, ERR_CHANOPRIVSNEEDED(client.GetHostname(), channelName)));
			else
				ExecuteCommand(channels[i], client, targetName, vars, reason);
		}
	}
	if (channelExist == FALSE)
		return(SendError(client, ERR_NOSUCHCHANNEL(client.GetHostname(), client.getNickName(), channelName)));
	return 0;
}

int	ParseUsers(std::string &user, std::vector<std::string> &users)
{
	std::stringstream	buffer(user);
	std::string			temp;
	
	while (getline(buffer, temp, ','))
	{
		if (!temp.empty() && temp[0] != '\n')
			users.push_back(temp);
	}
	return 0;
}

void ParseCommand(std::string &command, std::string &channel, std::string &user, std::string &reason)
{
	std::stringstream buffer(command);
	std::string placeholder;
	while (getline(buffer, placeholder, ' ') && placeholder.empty()){}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
		{
			channel = placeholder;
			return;
		}
		if (!placeholder.empty())
		{
			channel = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
			GetInputAfterColon(buffer, placeholder);
		if (!placeholder.empty())
		{
			user = placeholder;
			break;
		}
	}
	placeholder.clear();
	while (getline(buffer, placeholder, ' '))
	{
		if (!placeholder.empty() && placeholder[0] == ':')
			GetInputAfterColon(buffer, placeholder);
		if (!placeholder.empty())
		{
			reason  = placeholder;
			break;
		}
	}
	if (reason.empty())
		reason = "for no reason at all";
}

int Kick(std::string command, std::vector<Channel> &channels, Client &client)
{
	std::string channel;
	std::string users;
	std::vector<std::string> usersVec;
	std::string reason;

	ParseCommand(command, channel, users, reason);
	if (!users.empty())
		ParseUsers(users, usersVec);
	if (channel.empty() || usersVec.empty())
		return (SendError(client, ERR_NEEDMOREPARAMS(client.getNickName(), client.GetHostname())));
	for (size_t i = 0; i < channels.size();i++)
		std::cout << channels[i].GetChannelName() << std::endl;
	for (size_t i = 0; i < usersVec.size();i++)
		CheckForErrors(client, channels, channel, usersVec[i], reason);
	return 0;
}
