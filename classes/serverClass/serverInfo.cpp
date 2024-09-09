#include "./serverInfo.hpp"

ServerInfo::ServerInfo()
{
}

ServerInfo::ServerInfo(std::string password, char *port)
{
    int true_val = 1;

    // tar7ib 7aar
    greetings_message = "Welcome to our Only Fans Server !\nYou seem to be unauthenticated by the server !\nTo authenticate yourself you have three commands at your disposal:\n-pass: Usage PASS <password> \n-nick: NICK <nickname>\n-user: USER <username> 0 * <realname>\n";

    // hada howa lmodir li kayjiri clients wach daro chi 7araka such as sending a message or leaving the server aka listen socket
    // function sir liha l tools
    ListenSocket = CreateTcpSocket();

    // hence the name kanzido had options in case ta7 server
    // l os ki3tabr dak listen_socket ba9i active which prevents us from reusing it
    // fach instantly kan 3awdo nkhadmo server
    // but have no fear SO_REUSEADD is here ദ്ദി(˵ •̀ ᴗ - ˵ ) ✧
    setsockopt(ListenSocket, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));

    // sir l tools
    ServerIp = CreateServerAddress(atoi(port));

    // had struct asi ra kayna f doc dyal miro
    // katakhod listen fd w events li interese bihom kat usa m3a poll()
    // ps hadi hia li katrad socket l boss li 7adi m3ahom
    // POLLIN option means we want data to read wla chi new connection
    struct pollfd listen_fd;
    listen_fd.fd = ListenSocket;
    listen_fd.events = POLLIN;
    for (int i = 0; i < 1024; i++)
        Buffer[i] = 0;
    // الكلمة السرية للسيرفر
    server_pass = password;

    // dayr vector dyal had structs(poll_fd) 0 fihom howa lboss li wrah l klian
    fd_list.push_back(listen_fd);
}

ServerInfo::~ServerInfo()
{
    close(ListenSocket);
}
