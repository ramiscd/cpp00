#include "Contact.hpp"

/*
** Default constructor
** -------------------
** Called automatically when a Contact is created. Since PhoneBook has an
** array "Contact _contacts[8]", this constructor runs 8 times when the
** phonebook is created.
**
** Nothing to do here: each std::string already initializes itself as an
** empty string (std::string's own constructor takes care of that).
*/
Contact::Contact(void)
{
}

/*
** Destructor
** ----------
** Called automatically when the Contact stops existing (end of scope /
** when the PhoneBook is destroyed). Nothing was allocated with "new", so
** there is nothing to free: the std::strings clean up after themselves.
*/
Contact::~Contact(void)
{
}

/*
** Setters
** -------
** Each setter receives the new value by CONST REFERENCE
** (std::string const &): the string is not copied on the call and the
** function promises not to modify it. Inside, we copy it into the private
** attribute.
**
** Validation (empty field, valid phone number...) is done BEFORE, in
** PhoneBook, which is the class that talks to the user.
*/
void	Contact::setFirstName(std::string const &value)
{
	_firstName = value;
}

void	Contact::setLastName(std::string const &value)
{
	_lastName = value;
}

void	Contact::setNickname(std::string const &value)
{
	_nickname = value;
}

void	Contact::setPhoneNumber(std::string const &value)
{
	_phoneNumber = value;
}

void	Contact::setDarkestSecret(std::string const &value)
{
	_darkestSecret = value;
}

/*
** Getters
** -------
** Return a CONST REFERENCE to the attribute:
** - reference: no copy of the string is made (more efficient);
** - const return: the caller cannot modify the attribute through it, so
**   encapsulation stays protected.
**
** The "const" AFTER the parentheses marks the method as a "const member
** function": it promises not to modify the object. This allows calling it
** on const objects — for example inside PhoneBook::searchContact(), which
** is also const.
*/
std::string const	&Contact::getFirstName(void) const
{
	return (_firstName);
}

std::string const	&Contact::getLastName(void) const
{
	return (_lastName);
}

std::string const	&Contact::getNickname(void) const
{
	return (_nickname);
}

std::string const	&Contact::getPhoneNumber(void) const
{
	return (_phoneNumber);
}

std::string const	&Contact::getDarkestSecret(void) const
{
	return (_darkestSecret);
}
