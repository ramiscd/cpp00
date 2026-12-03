# Nome do executável ("dê um nome relevante", pede o subject)
NAME		= phonebook

# Compilador e flags exigidos pelo subject
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

# Fontes, objetos e cabeçalhos
SRCS		= main.cpp Contact.cpp PhoneBook.cpp
OBJS		= $(SRCS:.cpp=.o)
HEADERS		= Contact.hpp PhoneBook.hpp

# Regra padrão
all: $(NAME)

# Liga os objetos e gera o executável (sem relink se nada mudou)
$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

# Compila cada .cpp em .o; recompila também se algum .hpp mudar
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
