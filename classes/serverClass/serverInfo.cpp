#include "./serverInfo.hpp"

ServerInfo::ServerInfo()
{
	 greetings_message = "Welcome to our Only Fans Server !\nYou seem to be unauthenticated by the server !\nTo authenticate yourself you have three commands at your disposal:\n-pass: Usage PASS <password> \n-nick: NICK <nickname>\n-user: USER <username> 0 * <realname>\n";
}

ServerInfo::ServerInfo(std::string password, char *port)
{
    int true_val = 1;
	gethostname(hostname_, sizeof(hostname_));
    greetings_message = "Welcome to our Only Fans Server !\nYou seem to be unauthenticated by the server !\nTo authenticate yourself you have three commands at your disposal:\n-pass: Usage PASS <password> \n-nick: NICK <nickname>\n-user: USER <username> 0 * <realname>\n";
    ListenSocket = CreateTcpSocket();
    setsockopt(ListenSocket, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));
    ServerIp = CreateServerAddress(atoi(port));
    struct pollfd listen_fd;
    listen_fd.fd = ListenSocket;
    listen_fd.events = POLLIN;
    for (int i = 0; i < 1024; i++)
        Buffer[i] = 0;
    server_pass = password;
    fd_list.push_back(listen_fd);
}

ServerInfo::~ServerInfo()
{
    close(ListenSocket);
}

 int ServerInfo::getListenSocket()
 {
    return (ListenSocket);
 }
 
std::string ServerInfo::getServerPass()
{
    return (server_pass);
}
const char *ServerInfo::getGreetingsMessage()
{
    return (greetings_message);
}
sockaddr_in	*ServerInfo::getServerIp()
{
    return (ServerIp);
}
char *ServerInfo::getBuffer()
{
    return (Buffer);
}
std::vector<struct pollfd> ServerInfo::getFdList()
{
    return (fd_list);
}

std::string					ServerInfo::GetHostname()
{
    return (hostname_);
}

void						ServerInfo::setListenSocket(int listen_socket)
{
    this->ListenSocket = listen_socket;
}
void						ServerInfo::setServerPass(std::string server_pass)
{
    this->server_pass = server_pass;
}

void						ServerInfo::setFdList(struct pollfd &new_client)
{
    fd_list.push_back(new_client);
}

void                        ServerInfo::removeFd(int index)
{
    std::vector<struct pollfd>::iterator iter;

    iter = fd_list.begin() + (index);
    fd_list.erase(iter);
}
