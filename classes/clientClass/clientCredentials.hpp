#pragma once

#include "../../irc.hpp"

class client_credentials
{
    private:
        int fd_; //  should be named fd_ and the second one named userAuth_
        int userAuth_;
        int passValid_;
        std::string nickName_;
        std::string userName_;
        std::string realName_;
        std::string recentCmd_;
        std::string serversHostname_;
    public:
        client_credentials();
        client_credentials(int socket);
        ~client_credentials();
        int			getFd();
        int			getUserAuth();
        int			 getPassValid();
        std::string	getNickName();
        std::string	getUserName();
        std::string	getRealName();
        std::string	getrecentCmd();
        std::string GetHostname();
        void        setFd(int fd);
        void		setUserAuth(int userauth); //should have references !!
        void		setPassValid(int passvalid);
        void    	setNickName(std::string nickname);
        void    	setUserName(std::string username);
        void    	setRealName(std::string realname);
        void    	setrecentCmd(std::string recentcmd);
};
