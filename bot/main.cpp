#include "Bot.hpp"
void signal_handler(int signum){}
int main(int ac, char **av)
{
    if (ac != 6)
    {
        std::cerr << "Usage: ./ircbot <host> <port> <password> <nick> <channel>" << std::endl;
        return (1);
    }
    for (int i = 1; i < 6; i++)
    {
        if (!*av[i])
        {
            std::cerr << "Usage: ./ircbot <host> <port> <password> <nick> <channel>" << std::endl;
            return (1);
        }
    }
    try
    {
        // signal(SIGINT, signal_handler);
        // signal(SIGQUIT, SIG_IGN);
        Bot bot(av[1], av[2], av[3], av[4], av[5]);
        bot.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
