#include "./serverInfo.hpp"

ServerInfo::ServerInfo()
{
}

ServerInfo::ServerInfo(std::string password, char *port)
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

ServerInfo::~ServerInfo()
{
    close(listenSocket_);
}

 int ServerInfo::getListenSocket()
 {
    return (listenSocket_);
 }
 
std::string ServerInfo::getServerPass()
{
    return (serverPass_);
}
sockaddr_in	*ServerInfo::getServerIp()
{
    return (serverIp_);
}
char *ServerInfo::getBuffer()
{
    return (buffer_);
}
std::vector<struct pollfd> &ServerInfo::getFdList()
{
    return (fdList_);
}

std::string					ServerInfo::GetHostname()
{
    return (hostname_);
}

void						ServerInfo::setListenSocket(int listen_socket)
{
    this->listenSocket_ = listen_socket;
}
void						ServerInfo::setServerPass(std::string server_pass)
{
    this->serverPass_ = server_pass;
}

void						ServerInfo::setFdList(struct pollfd &new_client)
{
    fdList_.push_back(new_client);
}

void                        ServerInfo::removeFd(int index)
{
    std::vector<struct pollfd>::iterator iter;

    iter = fdList_.begin() + (index);
    fdList_.erase(iter);
}
