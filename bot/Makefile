CPP = c++
RM = rm -f
CFLAGS = #-Wall -Wextra -Werror -std=c++98
CPPFLAGS = -I../server
NAME = ircbot
SRC = main.cpp Bot.cpp
OBJ = $(SRC:.cpp=.o)
CLIENT_SRC = ../server/Client.cpp
CLIENT_OBJ = Client.o

all: $(NAME)

$(NAME): $(OBJ) $(CLIENT_OBJ)
	$(CPP) $(CFLAGS) $(OBJ) $(CLIENT_OBJ) -o $(NAME)

%.o: %.cpp Bot.hpp
	$(CPP) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(CLIENT_OBJ): $(CLIENT_SRC) ../server/Client.hpp
	$(CPP) $(CFLAGS) $(CPPFLAGS) -c $(CLIENT_SRC) -o $(CLIENT_OBJ)

clean:
	$(RM) $(OBJ) $(CLIENT_OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
