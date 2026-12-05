#include <iostream>	// for std::cout, std::cin and std::endl
#include <string>	// for std::string and std::getline
#include "PhoneBook.hpp"

/*
** main
** ----
** Main loop of the phonebook.
**
** - "PhoneBook phoneBook;" creates the phonebook on the STACK, without
**   "new": the constructor runs here and the destructor runs automatically
**   when main returns.
** - On each iteration, asks for a command and reads the whole line with
**   std::getline.
** - Only three commands are accepted, with an exact (uppercase) match:
**     ADD    -> phoneBook.addContact()
**     SEARCH -> phoneBook.searchContact()
**     EXIT   -> leaves the loop
**   Anything else is simply ignored and the prompt shows up again.
** - Comparing a std::string with "==" works because std::string overloads
**   the == operator (in C we would have to use strcmp).
** - If reading fails (Ctrl+D / EOF), or if addContact/searchContact return
**   false for the same reason, the program exits instead of looping forever.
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
