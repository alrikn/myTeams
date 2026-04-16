##
## EPITECH PROJECT, 2025
## myteams
## File description:
## Makefile
##

CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wno-unused-parameter -g
CPPFLAGS = -I include -I libs/myteams
LDFLAGS = -L libs/myteams
RPATH_FLAGS = -Wl,-rpath,'$$ORIGIN/libs/myteams'
LDLIBS = -lmyteams -luuid

SERVER_NAME = myteams_server
CLI_NAME = myteams_cli


SERVER_SRC = src/server/main.cpp \
	src/server/Server.cpp \
	src/server/server_helper.cpp \
	src/server/Commands/message/PrivateMessage.cpp \
	src/server/ClientManager.cpp \
	src/server/Commands/Commands.cpp \
	src/server/Commands/events/ServerEvents.cpp \
	src/server/Commands/command_helper.cpp \
	src/server/Commands/general/GeneralCommands.cpp \
	src/server/Commands/auth/auth.cpp \
	src/server/Commands/team/TeamCommands.cpp \
	src/server/Commands/team/Subscription.cpp \
	src/server/Commands/context/ContextInfo.cpp \
	src/server/Commands/context/ContextChange.cpp \
	src/server/persistence/save_state.cpp \
	src/server/persistence/load_state.cpp \
	src/server/Environnment.cpp \
	src/common/Parser.cpp \
	src/common/base_64.cpp \


CLI_SRC = src/cli/main.cpp \
	src/common/base_64.cpp \
	src/cli/cli_parser.cpp \
	src/cli/ResponseHandler.cpp \
	src/cli/SuccessFunctions.cpp \
	src/cli/ErrorFunctions.cpp \


SERVER_OBJ = $(SERVER_SRC:.cpp=.o)
CLI_OBJ = $(CLI_SRC:.cpp=.o)
OBJ = $(SERVER_OBJ) $(CLI_OBJ)

all: $(SERVER_NAME) $(CLI_NAME)

$(SERVER_NAME): $(SERVER_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)

$(CLI_NAME): $(CLI_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(SERVER_NAME) $(CLI_NAME)

re: fclean all

binary: LDFLAGS += $(RPATH_FLAGS)
binary: fclean all
