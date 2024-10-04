#pragma once

#include "../../irc.hpp"

class client_credentials
{
    private:
        int fd;
        int user_auth;
        int pass_valid;
        std::string nick_name;
        std::string user_name;
        std::string real_name;
        std::string recent_cmd;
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
        void        setFd(int fd);
        void		setUserAuth(int userauth);
        void		setPassValid(int passvalid);
        void    	setNickName(std::string nickname);
        void    	setUserName(std::string username);
        void    	setRealName(std::string realname);
        void    	setrecentCmd(std::string recentcmd);
};
