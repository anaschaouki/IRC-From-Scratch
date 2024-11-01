#include "Channel.hpp"

static size_t	id = 0;

// Probably will be removed
Channel::Channel( std::string const & channelName, std::string const & channelKey ) :	channelName_(channelName),
																						channelKey_(channelKey),
																						channelUserLimit_(ULONG_MAX),
																						channelId_(id++) ,
																						channelActiveModes_(4, false) {}

Channel::Channel( std::string const & channelName ) :	channelName_(channelName),
														channelUserLimit_(ULONG_MAX),
														channelId_(id++) ,
														channelActiveModes_(4, false) {}

Channel::~Channel() {
	//Nothing for the moment
}

size_t	Channel::GetChannelId() const
{
	return this->channelId_;
}

int	Channel::GetChannelUserLimit() const
{
	return this->channelUserLimit_;
}

std::string const &	Channel::GetChannelName() const
{
	return this->channelName_;
}

std::string const &	Channel::GetChannelKey() const
{
	return this->channelKey_;
}

std::string const &	Channel::GetChannelTopic() const
{
	return this->channelTopic_;
}

const std::vector<Client*>&	Channel::GetChannelMembers() const
{
	return this->channelMembers_;
}

const std::vector<Client*>&	Channel::GetChannelModerators() const
{
	return this->channelModerators_;
}

const std::vector<bool>&	Channel::GetChannelActiveModes() const
{
	return this->channelActiveModes_;
}

void	Channel::SetChannelKey(std::string channelKey)
{
	this->channelKey_ = channelKey;
}

void	Channel::SetChannelUserLimit(unsigned long userLimit)
{
	this->channelUserLimit_ = userLimit;
}

void	Channel::SetChannelTopic(std::string channelTopic)
{
	this->channelTopic_ = channelTopic;
}

void	Channel::SetChannelMember(Client *member)
{
	if (member)
		this->channelMembers_.insert(this->channelMembers_.end(), member);
	return ;
}

void	Channel::UnsetChannelMember(size_t index)
{
	if (index < channelMembers_.size())
		this->channelMembers_.erase(channelMembers_.begin() + index);
}

void	Channel::SetChannelModerator(Client *moderator)
{
	if (moderator)
		this->channelModerators_.push_back(moderator);
	return ;
}

void	Channel::UnsetChannelModerator(size_t index)
{
	if (index < channelModerators_.size())
		this->channelModerators_.erase(channelModerators_.begin() + index);
}

bool	Channel::SetInviteOnlyMode(bool toggle)
{
	if (this->channelActiveModes_[INVITE] != toggle)
	{
		this->channelActiveModes_[INVITE] = toggle;
		std::cout << "Invite only status: " << toggle << '\n'; // Debug mode
		return true;
	}
	return false;
}

bool	Channel::SetTopicRestrictionMode(bool toggle)
{
	if (this->channelActiveModes_[TOPIC] != toggle)
	{
		this->channelActiveModes_[TOPIC] = toggle;
		std::cout << "Topic restriction status: " << toggle << '\n'; // Debug mode
		return true;
	}
	return false;
}

bool	Channel::SetKeyRequiredMode(bool toggle)
{
	if (this->channelActiveModes_[KEY] != toggle)
	{
		this->channelActiveModes_[KEY] = toggle;
		std::cout << "Key required status: " << toggle << '\n'; // Debug mode
		std::cout << "Key: " << this->channelKey_ << '\n';
		return true;
	}
	return false;
}

bool	Channel::SetChannelLimitMode(bool toggle)
{
	if (this->channelActiveModes_[U_LIMIT] != toggle)
	{
		this->channelActiveModes_[U_LIMIT] = toggle;
		std::cout << "Channel limit status: " << toggle << '\n'; // Debug mode
		std::cout << "User Limit: " << this->channelUserLimit_ << '\n';
		return true;
	}
	return false;
}

bool	CheckClientData(Client *client, std::string const & providedKey, std::string const & channelKey)
{
	if (client && client->getUserAuth() == 1)
		if (providedKey == channelKey)
			return true;
	return false;
}

// Will be adjusted later to support moderation purposes, Not used for the moment.
void	Channel::JoinChannel(Client *client, std::string const & providedKey)
{
	if (CheckClientData(client, providedKey, this->channelKey_))
		this->channelMembers_.push_back(client);
}

void	Channel::PartChannel(Client *client)
{
	if (client && client->getUserAuth() == 1)
	{
		for (size_t i = 0; i < this->channelMembers_.size(); i++)
		{
			if (client == channelMembers_[i])
			{
				this->channelMembers_.erase(channelMembers_.begin() + i);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
		for (size_t i = 0; i < this->channelModerators_.size(); i++)
		{
			if (client == channelModerators_[i])
			{
				this->channelModerators_.erase(channelModerators_.begin() + i);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
	}
}
