#include "server.hpp"

Server::Server()
{
}

Server::Server(std::string password, char *port)
{
    int true_val = 1;
    listenSocket_ = CreateTcpSocket();
    setsockopt(listenSocket_, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));
	if (fcntl(listenSocket_, O_NONBLOCK, F_SETFL) != 0)
		perror("fcntl");
	gethostname(hostname_, sizeof(hostname_));
    serverIp_ = CreateServerAddress(atoi(port));
    struct pollfd listenFd;
    listenFd.fd = listenSocket_;
    listenFd.events = POLLIN;
    fdList_.push_back(listenFd);
    serverPass_ = password;
}

Server::~Server()
{
    close(listenSocket_);
	free(serverIp_);
}

 int Server::getListenSocket()
 {
    return (listenSocket_);
 }
 
std::string Server::getServerPass()
{
    return (serverPass_);
}
sockaddr_in	*Server::getServerIp()
{
    return (serverIp_);
}
std::vector<struct pollfd> &Server::getFdList()
{
    return (fdList_);
}

std::string					Server::GetHostname()
{
    return (hostname_);
}

void						Server::setListenSocket(int listenSocket)
{
    this->listenSocket_ = listenSocket;
}
void						Server::setServerPass(std::string serverPass)
{
    this->serverPass_ = serverPass;
}

void						Server::setFdList(struct pollfd &newClient)
{
    fdList_.push_back(newClient);
}

void                        Server::removeFd(int index)
{
    std::vector<struct pollfd>::iterator iter;

    iter = fdList_.begin() + (index);
    fdList_.erase(iter);
}
