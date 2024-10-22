#include "../irc.hpp"

void	GetMessage(std::string &partMessage, std::string &chunk)
{
	// This is gonna need support for colon ':'
	partMessage = chunk;
}

void	GetPartArgs(std::string &cmdline, std::vector<std::string> &toPart, std::string &partMessage)
{
	std::stringstream	stream(cmdline);
	std::string			chunk;

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "CMD: " << '[' << chunk << ']' << LF;
	chunk.clear();

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "Channels: " << '[' << chunk << ']' << LF;
	GetFields(toPart, chunk);

	SkipSpaces(stream, chunk, SPACE);
	// std::cout << "Part Message: " << '[' << chunk << ']' << LF;
	GetMessage(partMessage, chunk);
}

void	CapitalizeString(std::string &str)
{
	for (size_t i = 0; i < str.size(); i++)
		str[i] = toupper(str[i]);
}

int	CheckValidChannelName(std::string &channelName)
{
	CapitalizeString(channelName);
	if (channelName[0] == '#')
	{
		if (channelName.find(TAB) != std::string::npos || \
			channelName.find(COL) != std::string::npos || \
			channelName.find(BEL) != std::string::npos)
			return 1;
	}
	return 0;
}

size_t	CheckChannelExistance(std::string &channelName, std::vector<Channel> &channels)
{
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].GetChannelName() == channelName)
			return i;
	}
	return std::string::npos;
}

void	TryRemoveClientFromRequestedChannels
(client_credentials *client, std::vector<Channel> &channels, std::vector<std::string> &toPart, std::string &partMessage)
{
	size_t	channelIndex = std::string::npos;

	for (size_t i = 0; i < toPart.size(); i++)
	{
		if (CheckValidChannelName(toPart[i]))
		{
			channelIndex = CheckChannelExistance(toPart[i], channels);
			if (channelIndex != std::string::npos)
				channels[i].PartChannel(client);
		}
	}
}

int	Part(client_credentials *client, std::vector<Channel> &channels, std::string &cmdLine)
{
	std::vector<std::string>	toPart;
	std::string					partMessage;

	GetPartArgs(cmdLine, toPart, partMessage);
	TryRemoveClientFromRequestedChannels(client, channels, toPart, partMessage);
}