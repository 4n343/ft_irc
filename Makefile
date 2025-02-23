GREEN	=	\e[92;5;118m
YELLOW	=	\e[93;5;226m
GRAY	=	\e[33;2;37m
RESET	=	\e[0m
CURSIVE	=	\e[33;3m

NAME 	=	ircserv
DIROBJ 	=	.o
CPPC 	=	c++ -fsanitize=address 
RIMOVE 		=	rm -rf
CFLAGS 	=	-Wall -Wextra -Werror -std=c++98 

FAILS 	=	./src/ircserv \
				./src/server \
				./src/client \
				./src/channel \
				./src/commands/PASS \
				./src/commands/NICK \
				./src/commands/USER \
				./src/commands/JOIN \
				./src/commands/MODE \
				./src/commands/PRIVMSG \
				./src/commands/TOPIC \
				./src/commands/INVITE \
				./src/commands/KICK \
				./src/commands/QUIT \

INCLUDE =	./include/server.hpp \
				./include/client.hpp \
				./include/channel.hpp \
				./include/command.hpp \



SRC = $(FAILS:=.cpp)
OBJ = $(addprefix $(DIROBJ)/, $(FAILS:=.o))

all : $(NAME)

clean :
	@$(RIMOVE) $(DIROBJ)
	@printf "$(YELLOW)Clean done$(RESET)\n"

fclean : clean
	@$(RIMOVE) $(NAME)
	@printf "$(YELLOW)Fclean done$(RESET)\n"

re : fclean all

.PHONY : all clean re

$(NAME) : $(OBJ)
	@$(CPPC) $^ -o $@
	@printf "$(CURSIVE)$(GREEN)Compilation done$(RESET)\n"

$(DIROBJ)/%.o : %.cpp $(INCLUDE)
	@mkdir -p $(@D)
	@$(CPPC) $(CFLAGS) -c $< -o $@
	