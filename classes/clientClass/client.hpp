#pragma once

#include "../../irc.hpp"

class Client
{
    private:
        int fd_; //  should be named fd_ and the second one named userAuth_
        int userAuth_;
        int passValid_;
		char *ipAddr_;
        std::string nickName_;
        std::string userName_;
        std::string realName_;
        std::string recentCmd_;
        std::string serversHostname_;
		std::string commandBuffer_;
		std::vector<std::string> 	channelsInvitedTo_;
		std::vector<std::string>	channelsJoined_;
    public:
        Client();
        Client(int socket);
        ~Client();
        int			getFd();
        int			getUserAuth();
        int			 getPassValid();
        std::string	getNickName();
        std::string	getUserName();
        std::string	getRealName();
        std::string	getrecentCmd();
        std::string GetHostname();
		std::string	GetIpAddr();
		std::vector<std::string> const&getChannelsInvitedTo() const;
		std::vector<std::string> const &	GetChannelsJoined() const;
		std::string	GetCommandFromBuffer();
		std::string GetCommandBuffer();
        void        setFd(int fd);
        void		setUserAuth(int userauth); //should have references !!
        void		setPassValid(int passvalid);
        void    	setNickName(std::string nickname);
        void    	setUserName(std::string username);
        void    	setRealName(std::string realname);
        void    	setrecentCmd(std::string recentcmd);
		void		setChannelsInvitedTo(std::string channelName);
		void		SetCommandBuffer(std::string buffer);
		void		eraseChannelInvitedTo(std::string channelName);
		void		SetChannelsJoined(std::string channelName);
		void		SetIpAddr(sockaddr_in *addrInfo);
		void		EraseChannelJoined(std::string channelName);
		void		ClearCommandBuffer();
};
