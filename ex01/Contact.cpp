#include "Contact.hpp"

/*
** Construtor padrão
** -----------------
** É chamado automaticamente quando um Contact é criado. Como a PhoneBook
** tem um array "Contact _contacts[8]", este construtor roda 8 vezes quando
** a agenda nasce.
**
** Não precisamos fazer nada: cada std::string já se inicializa sozinha
** como string vazia (o construtor de std::string cuida disso).
*/
Contact::Contact(void)
{
}

/*
** Destrutor
** ---------
** É chamado automaticamente quando o Contact deixa de existir (fim do
** escopo / quando a PhoneBook é destruída). Não alocamos nada com "new",
** então não há nada para liberar: as std::string se liberam sozinhas.
*/
Contact::~Contact(void)
{
}

/*
** Setters
** -------
** Cada setter recebe o novo valor por REFERÊNCIA CONSTANTE
** (std::string const &): não copia a string na chamada e promete não
** alterá-la. Dentro, fazemos a cópia para o atributo privado.
**
** A validação (campo vazio, telefone válido...) é feita ANTES, na
** PhoneBook, que é quem conversa com o usuário.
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
** Devolvem uma REFERÊNCIA CONSTANTE para o atributo:
** - referência: não faz cópia da string (mais eficiente);
** - const no retorno: quem recebe não consegue alterar o atributo por ela,
**   então o encapsulamento continua protegido.
**
** O "const" DEPOIS dos parênteses marca o método como "const member
** function": ele promete não modificar o objeto. Isso permite chamá-lo em
** objetos const — por exemplo dentro de PhoneBook::searchContact(), que
** também é const.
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
