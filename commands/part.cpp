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
	std::cout << "CMD: " << '[' << chunk << ']' << LF;	// Debug mode
	chunk.clear();

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "Channels: " << '[' << chunk << ']' << LF;	// Debug mode
	GetFields(toPart, chunk);

	SkipSpaces(stream, chunk, SPACE);
	std::cout << "Part Message: " << '[' << chunk << ']' << LF;	// Debug mode
	GetMessage(partMessage, chunk);
}

void	TryRemoveClientFromRequestedChannels
(Client *client, std::vector<Channel> &channels, std::vector<std::string> &toPart, std::string &partMessage)
{
	(void)partMessage;
	size_t	channelIndex = std::string::npos;

	for (size_t i = 0; i < toPart.size(); i++)
	{
		if (CheckValidChannelName(toPart[i]))
		{
			channelIndex = CheckChannelExistance(toPart[i], channels);
			if (channelIndex != std::string::npos)
			{
				channels[channelIndex].PartChannel(client);
				// if (channels[channelIndex].GetChannelPopulation() == 0) // Delete channel when the last user quits.
				// 	channels.erase(channels.begin() + channelIndex); // Works for now.
			}
		}
	}
}

int	Part(Client *client, std::vector<Channel> &channels, std::string &cmdLine)
{
	std::vector<std::string>	toPart;
	std::string					partMessage;

	GetPartArgs(cmdLine, toPart, partMessage);
	TryRemoveClientFromRequestedChannels(client, channels, toPart, partMessage);
	return 0;
}