#include "PhoneBook.hpp"
#include <iostream>	// for std::cout, std::cin and std::endl
#include <iomanip>	// for std::setw and std::right (table formatting)
#include <cctype>	// for std::isspace, std::isdigit and std::iscntrl

/*
** Constructor
** -----------
** Uses an INITIALIZATION LIST (": _count(0), _nextIndex(0)").
** It initializes the attributes at the moment they are created, instead
** of creating them and then assigning inside the braces. This is the
** recommended way in C++.
**
** The phonebook starts empty: 0 contacts, and the next one goes to slot 0.
** The _contacts array is built automatically (8 x Contact::Contact()).
*/
PhoneBook::PhoneBook(void) : _count(0), _nextIndex(0)
{
}

/*
** Destructor
** ----------
** Nothing to free (no "new"). When the PhoneBook is destroyed, the 8
** Contacts in the array are destroyed automatically. "The contacts are
** lost forever!", as the subject says.
*/
PhoneBook::~PhoneBook(void)
{
}

/*
** _readLine (private, static)
** ---------------------------
** Shows "prompt" and reads ONE whole line from the keyboard into "out".
**
** - We use std::getline instead of "std::cin >> x" because >> stops at the
**   first whitespace: "Mary Jane" would become just "Mary". getline reads
**   the whole line, spaces included.
** - "out" is passed by NON-const REFERENCE: that is how the function hands
**   the string it read back to the caller.
** - Returns false if reading fails (EOF: the user pressed Ctrl+D, or the
**   input came from a file that ended). Without this the program would
**   loop forever, because std::cin stays in an error state and every
**   following getline fails immediately.
** - "static" on a method = it does not use any attribute of the object (it
**   has no "this"); it belongs to the class, not to an instance.
*/
bool	PhoneBook::_readLine(std::string const &prompt, std::string &out)
{
	std::cout << prompt;
	if (!std::getline(std::cin, out))
	{
		std::cout << std::endl;
		return (false);
	}
	return (true);
}

/*
** _isBlank (private, static)
** --------------------------
** Returns true if the string is empty OR contains only whitespace (space,
** tab...). The subject says a saved contact can't have empty fields, and a
** field like "   " is, in practice, empty.
**
** The cast to unsigned char avoids undefined behavior in std::isspace with
** negative characters (accents in UTF-8).
*/
bool	PhoneBook::_isBlank(std::string const &str)
{
	for (std::string::size_type i = 0; i < str.length(); i++)
	{
		if (!std::isspace(static_cast<unsigned char>(str[i])))
			return (false);
	}
	return (true);
}

/*
** _hasControlChars (private, static)
** ----------------------------------
** Returns true if the string contains control characters (tab, ESC, etc.).
** They would mess up the SEARCH table (a tab, for example, "jumps" several
** columns on screen and breaks the 10-character alignment).
*/
bool	PhoneBook::_hasControlChars(std::string const &str)
{
	for (std::string::size_type i = 0; i < str.length(); i++)
	{
		if (std::iscntrl(static_cast<unsigned char>(str[i])))
			return (true);
	}
	return (false);
}

/*
** _readField (private, static)
** ----------------------------
** Asks for one contact field and REPEATS the question until the user types
** something valid (not empty and without control characters).
**
** Returns false only on EOF (passing on _readLine's result), so that
** addContact can abort and the program can exit.
*/
bool	PhoneBook::_readField(std::string const &prompt, std::string &out)
{
	while (true)
	{
		if (!_readLine(prompt, out))
			return (false);
		if (_isBlank(out))
			std::cout << "This field cannot be empty." << std::endl;
		else if (_hasControlChars(out))
			std::cout << "This field contains invalid characters." << std::endl;
		else
			return (true);
	}
}

/*
** _isValidPhone (private, static)
** -------------------------------
** Extra validation (not required by the subject, but a "relevant
** behavior"): an accepted phone number has digits only, optionally
** starting with '+' (e.g. "11987654321" or "+5511987654321"). It must have
** at least 1 digit.
*/
bool	PhoneBook::_isValidPhone(std::string const &str)
{
	std::string::size_type	i = 0;

	if (str[0] == '+')
		i = 1;
	if (i == str.length())
		return (false);
	for (; i < str.length(); i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			return (false);
	}
	return (true);
}

/*
** addContact (public) — ADD command
** ---------------------------------
** Asks for the 5 fields, one at a time, and saves the new contact.
**
** Important details:
** 1) The values are first read into LOCAL variables. Only after all 5
**    fields are valid do we write them into the array. This way, if the
**    user presses Ctrl+D halfway through, no "half" contact is saved.
** 2) Circular buffer: _nextIndex says where to write. After writing, it
**    advances with "% MAX_CONTACTS" (remainder of division by 8), i.e.
**    0,1,2,...,7,0,1,... When the phonebook is full, the slot pointed to by
**    _nextIndex is exactly the OLDEST contact — which is what the subject
**    asks to replace on the 9th ADD.
** 3) _count grows up to 8 and stops; it tells SEARCH how many slots are
**    valid to display.
** 4) "Contact &contact = ..." is a reference: we work directly on the
**    array element, without copying it.
*/
bool	PhoneBook::addContact(void)
{
	std::string	firstName;
	std::string	lastName;
	std::string	nickname;
	std::string	phoneNumber;
	std::string	darkestSecret;

	if (!_readField("First name: ", firstName)
		|| !_readField("Last name: ", lastName)
		|| !_readField("Nickname: ", nickname))
		return (false);
	while (true)
	{
		if (!_readField("Phone number: ", phoneNumber))
			return (false);
		if (_isValidPhone(phoneNumber))
			break ;
		std::cout << "Invalid phone number: use digits only"
			<< " (an optional leading '+' is allowed)." << std::endl;
	}
	if (!_readField("Darkest secret: ", darkestSecret))
		return (false);

	Contact	&contact = _contacts[_nextIndex];
	contact.setFirstName(firstName);
	contact.setLastName(lastName);
	contact.setNickname(nickname);
	contact.setPhoneNumber(phoneNumber);
	contact.setDarkestSecret(darkestSecret);

	_nextIndex = (_nextIndex + 1) % MAX_CONTACTS;
	if (_count < MAX_CONTACTS)
		_count++;
	std::cout << "Contact saved." << std::endl;
	return (true);
}

/*
** _formatColumn (private, static)
** -------------------------------
** Prepares a text to fit in a 10-character column:
** - if it is LONGER than 10, keep the first 9 characters and put '.' in
**   place of the 10th (e.g. "Alexandrina" -> "Alexandri.");
** - if it is 10 or shorter, return it unchanged. Right alignment is done
**   later with std::setw, at print time.
*/
std::string	PhoneBook::_formatColumn(std::string const &str)
{
	if (str.length() > static_cast<std::string::size_type>(COLUMN_WIDTH))
		return (str.substr(0, COLUMN_WIDTH - 1) + ".");
	return (str);
}

/*
** _printTable (private, const)
** ----------------------------
** Prints the contact list in 4 columns: index, first name, last name and
** nickname. Each column is 10 characters wide, right-aligned, separated
** by '|'.
**
** - std::setw(10) (from <iomanip>) sets the width of the NEXT printed item
**   ONLY; that is why it appears before each column.
** - std::right aligns to the right (pads with spaces on the left). It is
**   "sticky": it stays in effect until changed.
** - The method is const because it only READS the contacts, it changes
**   nothing.
*/
void	PhoneBook::_printTable(void) const
{
	std::cout << std::right
		<< std::setw(COLUMN_WIDTH) << "Index" << '|'
		<< std::setw(COLUMN_WIDTH) << "First Name" << '|'
		<< std::setw(COLUMN_WIDTH) << "Last Name" << '|'
		<< std::setw(COLUMN_WIDTH) << "Nickname" << std::endl;
	for (int i = 0; i < _count; i++)
	{
		std::cout
			<< std::setw(COLUMN_WIDTH) << i << '|'
			<< std::setw(COLUMN_WIDTH) << _formatColumn(_contacts[i].getFirstName()) << '|'
			<< std::setw(COLUMN_WIDTH) << _formatColumn(_contacts[i].getLastName()) << '|'
			<< std::setw(COLUMN_WIDTH) << _formatColumn(_contacts[i].getNickname()) << std::endl;
	}
}

/*
** _printContact (private, const)
** ------------------------------
** Shows ALL the information of one contact, one field per line (no
** truncation here: the user sees the full text).
*/
void	PhoneBook::_printContact(int index) const
{
	Contact const	&contact = _contacts[index];

	std::cout << "First name:     " << contact.getFirstName() << std::endl;
	std::cout << "Last name:      " << contact.getLastName() << std::endl;
	std::cout << "Nickname:       " << contact.getNickname() << std::endl;
	std::cout << "Phone number:   " << contact.getPhoneNumber() << std::endl;
	std::cout << "Darkest secret: " << contact.getDarkestSecret() << std::endl;
}

/*
** searchContact (public, const) — SEARCH command
** ----------------------------------------------
** 1) If the phonebook is empty, say so and go back to the menu.
** 2) Show the summary table.
** 3) Ask for an index. Since there are at most 8 contacts, a valid index
**    is ALWAYS a single digit between 0 and _count - 1. So it is enough
**    to check that:
**    - the input has exactly 1 character;
**    - that character is a digit;
**    - its value (character - '0') is less than _count.
**    This already rejects "", "abc", "-1", "12", " 3", "9", etc. without
**    converting a string to a number.
**    ("input[0] - '0'" works because digits are consecutive in the ASCII
**    table: '3' - '0' == 3.)
** 4) Invalid index -> error message and back to the menu (this is the
**    "relevant behavior" we chose).
**
** It is const: searching does not change the phonebook.
*/
bool	PhoneBook::searchContact(void) const
{
	std::string	input;
	int			index;

	if (_count == 0)
	{
		std::cout << "The phonebook is empty." << std::endl;
		return (true);
	}
	_printTable();
	if (!_readLine("Enter the index of the contact to display: ", input))
		return (false);
	if (input.length() != 1 || !std::isdigit(static_cast<unsigned char>(input[0])))
	{
		std::cout << "Invalid index." << std::endl;
		return (true);
	}
	index = input[0] - '0';
	if (index >= _count)
	{
		std::cout << "Index out of range." << std::endl;
		return (true);
	}
	_printContact(index);
	return (true);
}
