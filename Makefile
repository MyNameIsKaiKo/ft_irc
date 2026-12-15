NAME        = ircserv

CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98 -MMD -MP -g

OBJ_DIR		= obj/

SRC_DIR     = src
PARSER_DIR  = src/parser
COMMAND_DIR = src/CommandsDir
NETWORK_DIR = src/network
DATA_DIR	= src/data
INC_DIR     = includes

SRCS        = $(SRC_DIR)/main.cpp \
			  $(SRC_DIR)/Client.cpp \
			  $(SRC_DIR)/Channel.cpp \
			  $(PARSER_DIR)/Parser.cpp \
			  $(PARSER_DIR)/Message.cpp \
			  $(PARSER_DIR)/cmdParsing.cpp \
			  $(NETWORK_DIR)/NetworkData.cpp \
			  $(NETWORK_DIR)/init_server.cpp \
			  $(COMMAND_DIR)/User.cpp \
			  $(COMMAND_DIR)/Pass.cpp \
			  $(COMMAND_DIR)/Nick.cpp \
			  $(COMMAND_DIR)/Mode.cpp \
			  $(COMMAND_DIR)/Join.cpp \
			  $(COMMAND_DIR)/Invite.cpp \
			  $(COMMAND_DIR)/ft_send.cpp \
			  $(COMMAND_DIR)/Kick.cpp \
			  $(COMMAND_DIR)/Topic.cpp \
			  $(COMMAND_DIR)/Privmsg.cpp \
			  $(COMMAND_DIR)/Part.cpp \
			  $(COMMAND_DIR)/Quit.cpp

OBJS        = $(SRCS:%.cpp=$(OBJ_DIR)%.o)
DEPS        = $(SRCS:%.cpp=$(OBJ_DIR)%.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $^ -o $(NAME)

$(OBJ_DIR)%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I $(INC_DIR) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
