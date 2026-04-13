##
## EPITECH PROJECT, 2026
## personal_teams
## File description:
## Makefile
##

CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -g
CPPFLAGS = -I include -I libs/myteams
LDFLAGS = -L libs/myteams -Wl,-rpath,'$$ORIGIN/libs/myteams'
LDLIBS = -lmyteams -luuid

SERVER_NAME = myteams_server
CLI_NAME = myteams_cli

COMMON_SRC = src/common/Parser.cpp
SERVER_SRC = src/server/main.cpp src/server/Server.cpp $(COMMON_SRC)
CLI_SRC = src/cli/main.cpp $(COMMON_SRC)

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
