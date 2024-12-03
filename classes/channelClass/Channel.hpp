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

		Channel(std::string const & channelName);
		~Channel();

		size_t				GetChannelId() const;
		std::string const & GetChannelName() const;
		std::string const & GetChannelKey() const;
		std::string const & GetChannelTopic() const;
		const std::vector<Client*>& GetChannelMembers() const;
		const std::vector<Client*>& GetChannelModerators() const;
		std::string const	GetChannelUserLimit() const;
		unsigned long		GetChannelPopulation() const;
		const std::vector<bool>&	GetChannelActiveModes() const;
		std::string const &	GetChannelCreatedAt() const;
		std::string const &	GetChannelTopicChangedAt() const;
		std::string const &	GetChannelTopicChangedBy() const;

		void	SetChannelTopicChangedAt(std::time_t timestamp);
		void	SetChannelTopicChangedBy(std::string nickname);
		void	SetChannelKey(std::string channelKey);
		void	SetChannelTopic(std::string channelTopic);
		void	SetChannelMember(Client *member);
		void	UnsetChannelMember(size_t index);
		void	SetChannelModerator(Client *moderator);
		void	UnsetChannelModerator(size_t index);
		void	SetChannelUserLimit(unsigned long userLimit);

		bool	SetInviteOnlyMode(bool toggle);
		bool	SetTopicRestrictionMode(bool toggle);
		bool	SetKeyRequiredMode(bool toggle);
		bool	SetChannelLimitMode(bool toggle);

		void	JoinChannel(Client *client);
		void	JoinChannel(Client *client, std::string const & providedKey);
		void	JoinChannelAsModerator(Client *client);
		void	PartChannel(Client *client);

	private:

		std::string				channelName_;
		std::string				channelKey_;
		std::string				channelTopic_;
		std::string				channelCreatedAt_;
		std::string				channelTopicChangedBy_;
		std::string				channelTopicChangedAt_;
		std::vector<Client*>	channelMembers_;
		std::vector<Client*>	channelModerators_;
		unsigned long			channelPopulation_;
		unsigned long			channelUserLimit_;
		size_t					channelId_;
		std::vector<bool>		channelActiveModes_;
};
