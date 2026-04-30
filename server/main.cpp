#include "Server.hpp"
#include "Client.hpp"

int main(int ac, char **av){
    try {
        if (ac != 3)
            throw runtime_error("./ircserv [port] [password]");
        Server server(av[1], av[2]);
        server.init();
        server. run( );
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    
}