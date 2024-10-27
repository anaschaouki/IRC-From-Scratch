#pragma once

#include "../../irc.hpp"

#define	INVITE	0
#define	TOPIC	1
#define	KEY		2
#define	U_LIMIT	3

class	Client;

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
		const std::vector<Client*>& GetChannelMembers() const;
		const std::vector<Client*>& GetChannelModerators() const;
		int	GetChannelUserLimit() const;

		void	SetChannelTopic(std::string channelTopic);
		void	SetChannelMember(Client *member);
		void	SetChannelModerator(Client *moderator);
		void	SetChannelUserLimit(int userLimit);

		bool	SetInviteOnlyMode(bool toggle);
		bool	SetTopicRestrictionMode(bool toggle);
		bool	SetKeyRequiredMode(bool toggle);
		bool	SetChannelLimitMode(bool toggle);

		void	JoinChannel(Client *client, std::string const & providedKey);
		void	PartChannel(Client *client);

	private:

		std::string const		channelName_;
		std::string const		channelKey_;
		std::string				channelTopic_;
		std::vector<Client*>	channelMembers_;
		std::vector<Client*>	channelModerators_;
		int						channelUserLimit_;
		size_t const			channelId_;
		std::vector<bool>		channelActiveModes_;
};