#pragma once

#include "../../irc.hpp"

class	client_credentials;

class	Channel
{
	public:

		Channel( std::string const & channelName );
		Channel( std::string const & channelName, std::string const & channelKey );
		~Channel();

		size_t				GetChannelId() const;
		std::string const & GetChannelName() const;
		std::string const & GetChannelKey() const;
		std::string const & GetChannelTopic() const;
		const std::vector<client_credentials*>& GetChannelMembers() const;
		const std::vector<client_credentials*>& GetChannelModerators() const;
		int	GetChannelUserLimit() const;

		// void	SetChannelName(std::string const & channelName);
		// void	SetChannelKey(std::string const & channelkey);
		void	SetChannelTopic(std::string channelTopic);
		void	SetChannelMember(client_credentials *member);
		void	SetChannelModerator(client_credentials *moderator);
		void	SetChannelUserLimit(int userLimit);

		void	JoinChannel(client_credentials *client, std::string const & providedKey);
		void	PartChannel(client_credentials *client);

	private:

		std::string const					channelName_;
		std::string const					channelKey_;
		std::string							channelTopic_;
		std::vector<client_credentials*>	channelMembers_;
		std::vector<client_credentials*>	channelModerators_;
		int									channelUserLimit_;
		size_t const						channelId_;
};