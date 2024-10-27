#pragma once

#include "../../irc.hpp"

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

		void	JoinChannel(Client *client, std::string const & providedKey);
		void	PartChannel(Client *client);
		void 	RemoveClientFromChannel(std::string &user);

	private:

		std::string const					channelName_;
		std::string const					channelKey_;
		std::string							channelTopic_;
		std::vector<Client*>	channelMembers_;
		std::vector<Client*>	channelModerators_;
		int									channelUserLimit_;
		size_t const						channelId_;
};