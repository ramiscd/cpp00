#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include "Contact.hpp"

/*
** Classe PhoneBook
** ----------------
** A agenda propriamente dita. Guarda até 8 contatos em um array FIXO
** (alocação dinâmica é proibida no exercício: nada de new/malloc).
**
** Público (o que o main usa):
**   - addContact()    -> comando ADD
**   - searchContact() -> comando SEARCH
**
** Privado (detalhes internos que só a própria classe usa):
**   - o array de contatos e os contadores;
**   - funções auxiliares de leitura, validação e formatação.
**
** Ambos os métodos públicos retornam bool: "false" significa que a entrada
** padrão acabou (o usuário apertou Ctrl+D / EOF) e o programa deve encerrar.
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
	** "static const int" de tipo inteiro pode ser inicializado direto na
	** classe (permitido em C++98) e pode ser usado como tamanho de array.
	** É uma constante única compartilhada pela classe inteira.
	*/
	static const int	MAX_CONTACTS = 8;
	static const int	COLUMN_WIDTH = 10;

	Contact				_contacts[MAX_CONTACTS];
	int					_count;		// quantos contatos estão salvos (0..8)
	int					_nextIndex;	// posição onde o próximo ADD vai gravar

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
