#ifndef CONTACT_HPP
# define CONTACT_HPP

/*
** Include guard (#ifndef / #define / #endif):
** prevents this header from being included twice in the same translation
** unit (which would cause a "redefinition of class Contact" error). The
** subject requires it: grade 0 without include guards.
**
** The header also includes EVERYTHING it needs (<string>), so it can be
** used on its own, without depending on another include coming first.
*/
# include <string>

/*
** Contact class
** -------------
** Represents ONE phonebook contact. Holds the 5 fields required by the
** subject.
**
** - The attributes are "private": only the class itself touches them
**   directly. Outside code (e.g. PhoneBook) must use the public methods
**   (getters/setters). This is ENCAPSULATION.
** - The "_" prefix on attributes is just a convention to tell attributes
**   apart from local variables/parameters.
*/
class Contact
{
public:
	Contact(void);
	~Contact(void);

	/* Setters: store a value in each field */
	void				setFirstName(std::string const &value);
	void				setLastName(std::string const &value);
	void				setNickname(std::string const &value);
	void				setPhoneNumber(std::string const &value);
	void				setDarkestSecret(std::string const &value);

	/* Getters: return the value of each field (read-only) */
	std::string const	&getFirstName(void) const;
	std::string const	&getLastName(void) const;
	std::string const	&getNickname(void) const;
	std::string const	&getPhoneNumber(void) const;
	std::string const	&getDarkestSecret(void) const;

private:
	std::string			_firstName;
	std::string			_lastName;
	std::string			_nickname;
	std::string			_phoneNumber;
	std::string			_darkestSecret;
};

#endif
