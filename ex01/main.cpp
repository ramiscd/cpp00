#include <iostream>	// para usar std::cout, std::cin e std::endl
#include <string>	// para usar std::string e std::getline
#include "PhoneBook.hpp"

/*
** main
** ----
** Laço principal da agenda.
**
** - "PhoneBook phoneBook;" cria a agenda na PILHA (stack), sem "new":
**   o construtor roda aqui e o destrutor roda sozinho quando main termina.
** - A cada volta, pede um comando e lê a linha inteira com std::getline.
** - Só três comandos são aceitos, com comparação exata (maiúsculas):
**     ADD    -> phoneBook.addContact()
**     SEARCH -> phoneBook.searchContact()
**     EXIT   -> sai do laço
**   Qualquer outra coisa é simplesmente ignorada e o prompt aparece de novo.
** - Comparar std::string com "==" funciona porque a classe std::string
**   sobrecarrega o operador == (em C teríamos que usar strcmp).
** - Se a leitura falhar (Ctrl+D / EOF), ou se addContact/searchContact
**   retornarem false pelo mesmo motivo, o programa encerra em vez de ficar
**   em loop infinito.
*/
int	main(void)
{
	PhoneBook	phoneBook;
	std::string	command;

	while (true)
	{
		std::cout << "Enter a command (ADD, SEARCH, EXIT): ";
		if (!std::getline(std::cin, command))
		{
			std::cout << std::endl;
			break ;
		}
		if (command == "ADD")
		{
			if (!phoneBook.addContact())
				break ;
		}
		else if (command == "SEARCH")
		{
			if (!phoneBook.searchContact())
				break ;
		}
		else if (command == "EXIT")
			break ;
	}
	return (0);
}
