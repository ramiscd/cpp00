#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include "Contact.hpp"

/*
** PhoneBook class
** ---------------
** The phonebook itself. Stores up to 8 contacts in a FIXED array
** (dynamic allocation is forbidden in this exercise: no new/malloc).
**
** Public (what main uses):
**   - addContact()    -> ADD command
**   - searchContact() -> SEARCH command
**
** Private (internal details only the class itself uses):
**   - the contacts array and the counters;
**   - helper functions for reading, validating and formatting.
**
** Both public methods return bool: "false" means standard input has ended
** (the user pressed Ctrl+D / EOF) and the program should exit.
*/
class PhoneBook
{
public:
	PhoneBook(void);
	~PhoneBook(void);

	bool				addContact(void);
	bool				searchContact(void) const;

private:
	/*
	** An integral "static const int" can be initialized directly inside the
	** class (allowed in C++98) and can be used as an array size.
	** It is a single constant shared by the whole class.
	*/
	static const int	MAX_CONTACTS = 8;
	static const int	COLUMN_WIDTH = 10;

	Contact				_contacts[MAX_CONTACTS];
	int					_count;		// how many contacts are stored (0..8)
	int					_nextIndex;	// slot where the next ADD will write

	static bool			_readLine(std::string const &prompt, std::string &out);
	static bool			_readField(std::string const &prompt, std::string &out);
	static bool			_isBlank(std::string const &str);
	static bool			_hasControlChars(std::string const &str);
	static bool			_isValidPhone(std::string const &str);
	static std::string	_formatColumn(std::string const &str);
	void				_printTable(void) const;
	void				_printContact(int index) const;
};

#endif
