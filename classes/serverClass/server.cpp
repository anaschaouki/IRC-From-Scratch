#include "server.hpp"

Server::Server()
{
}

Server::Server(std::string password, char *port)
{
    int true_val = 1;
	gethostname(hostname_, sizeof(hostname_));
    listenSocket_ = CreateTcpSocket();
    setsockopt(listenSocket_, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));
    serverIp_ = CreateServerAddress(atoi(port));
    struct pollfd listen_fd;
    listen_fd.fd = listenSocket_;
    listen_fd.events = POLLIN;
    for (int i = 0; i < 1024; i++)
        buffer_[i] = 0;
    serverPass_ = password;
    fdList_.push_back(listen_fd);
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
char *Server::getBuffer()
{
    return (buffer_);
}
std::vector<struct pollfd> &Server::getFdList()
{
    return (fdList_);
}

std::string					Server::GetHostname()
{
    return (hostname_);
}

void						Server::setListenSocket(int listen_socket)
{
    this->listenSocket_ = listen_socket;
}
void						Server::setServerPass(std::string server_pass)
{
    this->serverPass_ = server_pass;
}

void						Server::setFdList(struct pollfd &new_client)
{
    fdList_.push_back(new_client);
}

void                        Server::removeFd(int index)
{
    std::vector<struct pollfd>::iterator iter;

    iter = fdList_.begin() + (index);
    fdList_.erase(iter);
}
