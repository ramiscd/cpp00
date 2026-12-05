# Name of the final executable
NAME		= megaphone

# Compiler and flags required by the subject
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

# Source files and their objects (.cpp -> .o)
SRCS		= megaphone.cpp
OBJS		= $(SRCS:.cpp=.o)

# Default rule: running "make" alone builds the executable
all: $(NAME)

# Links the objects and produces the executable.
# Only runs again if some .o changed (avoids unnecessary relinking).
$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

# Compiles each .cpp into a .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Removes the objects
clean:
	rm -f $(OBJS)

# Removes the objects and the executable
fclean: clean
	rm -f $(NAME)

# Rebuilds everything from scratch
re: fclean all

# Tells make these rules are not file names
.PHONY: all clean fclean re
