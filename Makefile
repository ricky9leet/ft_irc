CPP     = c++
RM      = rm -rf
FLAGS   = -Wall -Wextra -Werror -std=c++98
SRC     = main.cpp server/Channel.cpp server/Client.cpp server/Server.cpp \
		  commands/Mode.cpp commands/Topic.cpp commands/authenticator.cpp commands/invite.cpp commands/join.cpp commands/kick.cpp commands/privatemsg.cpp \

OBJ     = $(SRC:.cpp=.o)
NAME    = ircserv
HEADERS = server/Server.hpp server/Client.hpp commands/Errors.hpp server/Channel.hpp

all: $(NAME)

$(NAME): $(OBJ) $(HEADERS)
	$(CPP) $(FLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CPP) $(FLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re bot
