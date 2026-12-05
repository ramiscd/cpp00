# Name of the executable (the subject asks for a "relevant name")
NAME		= phonebook

# Compiler and flags required by the subject
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

# Sources, objects and headers
SRCS		= main.cpp Contact.cpp PhoneBook.cpp
OBJS		= $(SRCS:.cpp=.o)
HEADERS		= Contact.hpp PhoneBook.hpp

# Default rule
all: $(NAME)

# Links the objects and produces the executable (no relink if nothing changed)
$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

# Compiles each .cpp into a .o; also recompiles if any .hpp changes
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
