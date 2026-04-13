#include "Server.hpp"
#include "Client.hpp"

int main(){
    try {
        Server a(8080, "as");
        a.init();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    
}