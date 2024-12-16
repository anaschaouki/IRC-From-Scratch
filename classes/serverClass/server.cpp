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

 int Server::GetListenSocket()
 {
    return (listenSocket_);
 }
 
std::string Server::GetServerPass()
{
    return (serverPass_);
}
sockaddr_in	*Server::GetServerIp()
{
    return (serverIp_);
}
std::vector<struct pollfd> &Server::GetFdList()
{
    return (fdList_);
}

std::string					Server::GetHostname()
{
    return (hostname_);
}

void						Server::SetListenSocket(int listenSocket)
{
    this->listenSocket_ = listenSocket;
}
void						Server::SetServerPass(std::string serverPass)
{
    this->serverPass_ = serverPass;
}

void						Server::SetFdList(struct pollfd &newClient)
{
    fdList_.push_back(newClient);
}

void                        Server::RemoveFd(int index)
{
    std::vector<struct pollfd>::iterator iter;

    iter = fdList_.begin() + (index);
    fdList_.erase(iter);
}
