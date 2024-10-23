#pragma once

#include "../../irc.hpp"

class	Client;

class    Channel
{
	public:

		Channel( std::string const & name );
		Channel();
		~Channel();

		size_t		const & getChannelUserLimit() const;
		std::string const & getChannelName() const;
		std::string const & getChannelKey() const;
		std::string const & getChannelTopic() const;
		std::vector<Client*> const & getChannelMembers() const;
		std::vector<Client*> const & getChannelModerators() const;
		Channel								&operator=(const Channel &channel);

		void    setChannelUserLimit();
		void    setChannelName();
		void    setChannelKey();
		void    setChannelTopic();
		void    setChannelMember();
		void    setChannelModerator();

	private:

		size_t                                channelUserLimit_;
		std::string const                    channelName_;
		std::string const                    channelKey_;
		std::string                            channelTopic_;
		std::vector<Client*>    channelMembers_;
		std::vector<Client*>    channelModerators_;
};