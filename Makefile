##
## EPITECH PROJECT, 2025
## my_ftp
## File description:
## Makefile
##

NAME = myftp
SRC = main.cpp	\
	src/Server.cpp \
	src/server_helper.cpp \
	src/Parser.cpp \
	src/Commands.cpp \
	src/Client.cpp \
	src/command_helper.cpp \



OBJ = $(SRC:.cpp=.o)
CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -g
CPPFLAGS = -I include

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -o $(NAME) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
