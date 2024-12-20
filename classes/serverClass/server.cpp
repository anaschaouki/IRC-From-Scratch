#include "server.hpp"

Server::Server()
{
}

Server::Server(std::string password, char *port)
{
    int true_val = 1;
    listenSocket_ = CreateTcpSocket();
    if (setsockopt(listenSocket_, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val)) != 0)
	{
		close (listenSocket_);
		perror("setsockopt");
		exit(2);
	}
	if (fcntl(listenSocket_, F_SETFL, O_NONBLOCK) != 0)
	{
		close (listenSocket_);
		perror("fcntl");
		exit(2);
	}
	if (gethostname(hostname_, sizeof(hostname_)) != 0)
	{
		close (listenSocket_);
		perror("gethostname");
		exit(2);
	}
    serverIp_ = CreateServerAddress(std::atoi(port));
    struct pollfd listenFd;
    listenFd.fd = listenSocket_;
    listenFd.events = POLLIN;
    fdList_.push_back(listenFd);
    serverPass_ = password;
}

Server::~Server()
{
    close(listenSocket_);
	delete serverIp_;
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
