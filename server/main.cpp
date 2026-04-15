#include "Server.hpp"
#include "Client.hpp"

int main(){
    try {
        Server a(8081, "as");
        a.init();
        a.run();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    
}