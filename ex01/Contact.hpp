#ifndef CONTACT_HPP
# define CONTACT_HPP

/*
** Include guard (#ifndef / #define / #endif):
** impede que este cabeçalho seja incluído duas vezes na mesma unidade de
** compilação (o que causaria "redefinição da classe Contact"). O subject
** exige isso: nota 0 sem as proteções.
**
** O cabeçalho também inclui TUDO de que precisa (<string>), para poder ser
** usado sozinho, sem depender de outro include vir antes.
*/
# include <string>

/*
** Classe Contact
** --------------
** Representa UM contato da agenda. Guarda os 5 campos pedidos pelo subject.
**
** - Os atributos são "private": só a própria classe mexe neles diretamente.
**   Quem está de fora (ex.: PhoneBook) precisa usar os métodos públicos
**   (getters/setters). Isso é ENCAPSULAMENTO.
** - O prefixo "_" nos atributos é só uma convenção para diferenciar
**   atributos de variáveis locais/parâmetros.
*/
class Contact
{
public:
	Contact(void);
	~Contact(void);

	/* Setters: gravam um valor em cada campo */
	void				setFirstName(std::string const &value);
	void				setLastName(std::string const &value);
	void				setNickname(std::string const &value);
	void				setPhoneNumber(std::string const &value);
	void				setDarkestSecret(std::string const &value);

	/* Getters: devolvem o valor de cada campo (somente leitura) */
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
