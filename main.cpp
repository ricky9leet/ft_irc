#include "server/Server.hpp"
#include "server/Client.hpp"

void signal_handler(int signum)
{
    (void)signum;
}

void setup_signals()
{
    signal(SIGINT, signal_handler);
    signal(SIGQUIT, SIG_IGN);
}

int main(int ac, char **av){
    try {
        if (ac != 3)
            throw runtime_error("./ircserv [port] [password]");
        Server server(av[1], av[2]);
        setup_signals();
        server.init();
        server.run( );
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    
}