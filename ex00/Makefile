# Nome do executável final
NAME		= megaphone

# Compilador e flags exigidos pelo subject
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98

# Arquivos-fonte e seus objetos (.cpp -> .o)
SRCS		= megaphone.cpp
OBJS		= $(SRCS:.cpp=.o)

# Regra padrão: rodar "make" sozinho constrói o executável
all: $(NAME)

# Liga (link) os objetos e gera o executável.
# Só roda de novo se algum .o mudar (evita "relink" desnecessário).
$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

# Compila cada .cpp em um .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Remove os objetos
clean:
	rm -f $(OBJS)

# Remove os objetos e o executável
fclean: clean
	rm -f $(NAME)

# Recompila tudo do zero
re: fclean all

# Diz ao make que essas regras não são nomes de arquivos
.PHONY: all clean fclean re
