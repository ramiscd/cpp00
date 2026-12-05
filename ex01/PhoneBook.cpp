#include "PhoneBook.hpp"
#include <iostream>	// para usar std::cout, std::cin e std::endl
#include <iomanip>	// para usar std::setw e std::right (formatação da tabela)
#include <cctype>	// para usar std::isspace, std::isdigit e std::iscntrl

/*
** Construtor
** ----------
** Usa uma LISTA DE INICIALIZAÇÃO (": _count(0), _nextIndex(0)").
** Ela inicializa os atributos no momento em que são criados, em vez de
** criar e depois atribuir dentro das chaves. É a forma recomendada em C++.
**
** A agenda começa vazia: 0 contatos, e o próximo será gravado na posição 0.
** O array _contacts é construído automaticamente (8 x Contact::Contact()).
*/
PhoneBook::PhoneBook(void) : _count(0), _nextIndex(0)
{
}

/*
** Destrutor
** ---------
** Nada para liberar (sem "new"). Ao destruir a PhoneBook, os 8 Contacts do
** array são destruídos automaticamente. "Os contatos são perdidos para
** sempre!", como diz o subject.
*/
PhoneBook::~PhoneBook(void)
{
}

/*
** _readLine (privada, static)
** ---------------------------
** Mostra "prompt" e lê UMA linha inteira do teclado para "out".
**
** - Usamos std::getline em vez de "std::cin >> x" porque o >> para no
**   primeiro espaço: "Maria Clara" viraria só "Maria". O getline lê a
**   linha toda, incluindo espaços.
** - "out" é passado por REFERÊNCIA NÃO-const: é assim que a função devolve
**   a string lida para quem chamou.
** - Retorna false se a leitura falhar (EOF: usuário apertou Ctrl+D, ou a
**   entrada veio de um arquivo que acabou). Sem esse tratamento o programa
**   entraria em loop infinito, porque std::cin fica em estado de erro e
**   todo getline seguinte falha na hora.
** - "static" em um método = ele não usa nenhum atributo do objeto (não tem
**   "this"); pertence à classe, não a uma instância.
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
** _isBlank (privada, static)
** --------------------------
** Retorna true se a string estiver vazia OU tiver apenas espaços em branco
** (espaço, tab...). O subject diz que um contato não pode ter campos
** vazios, e um campo "   " é, na prática, vazio.
**
** O cast para unsigned char evita comportamento indefinido em std::isspace
** com caracteres negativos (acentos em UTF-8).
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
** _hasControlChars (privada, static)
** ----------------------------------
** Retorna true se a string tiver caracteres de controle (tab, ESC, etc.).
** Eles bagunçariam a tabela do SEARCH (um tab, por exemplo, "pula" várias
** colunas na tela e quebra o alinhamento de 10 caracteres).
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
** _readField (privada, static)
** ----------------------------
** Pede um campo do contato e REPETE a pergunta até o usuário digitar algo
** válido (não vazio e sem caracteres de controle).
**
** Retorna false apenas em EOF (repassando o resultado de _readLine), para
** que addContact possa abortar e o programa encerrar.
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
** _isValidPhone (privada, static)
** -------------------------------
** Validação extra (o subject não exige, mas é um "comportamento relevante"):
** um telefone aceito tem apenas dígitos, podendo começar com '+'
** (ex.: "11987654321" ou "+5511987654321"). Precisa ter pelo menos 1 dígito.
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
** addContact (pública) — comando ADD
** ----------------------------------
** Pede os 5 campos, um por vez, e salva o novo contato.
**
** Detalhes importantes:
** 1) Os valores são lidos primeiro para variáveis LOCAIS. Só depois que os
**    5 campos estiverem válidos é que gravamos no array. Assim, se o usuário
**    der Ctrl+D no meio, nenhum contato "pela metade" fica salvo.
** 2) Buffer circular: _nextIndex indica onde gravar. Depois de gravar,
**    avança com "% MAX_CONTACTS" (resto da divisão por 8), ou seja,
**    0,1,2,...,7,0,1,... Quando a agenda está cheia, a posição apontada por
**    _nextIndex é justamente a do contato MAIS ANTIGO — exatamente o que o
**    subject pede para substituir no 9º ADD.
** 3) _count cresce até 8 e para; ele diz quantas posições são válidas para
**    o SEARCH mostrar.
** 4) "Contact &contact = ..." é uma referência: mexemos direto no elemento
**    do array, sem copiar.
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
** _formatColumn (privada, static)
** -------------------------------
** Prepara um texto para caber numa coluna de 10 caracteres:
** - se tiver MAIS de 10, pega os 9 primeiros e coloca '.' no lugar do 10º
**   (ex.: "Alexandrina" -> "Alexandri.");
** - se tiver 10 ou menos, devolve igual. O alinhamento à direita é feito
**   depois com std::setw, na hora de imprimir.
*/
std::string	PhoneBook::_formatColumn(std::string const &str)
{
	if (str.length() > static_cast<std::string::size_type>(COLUMN_WIDTH))
		return (str.substr(0, COLUMN_WIDTH - 1) + ".");
	return (str);
}

/*
** _printTable (privada, const)
** ----------------------------
** Imprime a lista de contatos em 4 colunas: índice, primeiro nome,
** sobrenome e apelido. Cada coluna tem 10 caracteres, alinhada à direita,
** separadas por '|'.
**
** - std::setw(10) (de <iomanip>) define a largura SÓ do próximo item
**   impresso; por isso aparece antes de cada coluna.
** - std::right alinha à direita (preenche com espaços à esquerda). Ele é
**   "persistente": fica valendo até ser trocado.
** - O método é const porque só LÊ os contatos, não altera nada.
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
** _printContact (privada, const)
** ------------------------------
** Mostra TODAS as informações de um contato, um campo por linha (aqui sem
** truncar: o usuário vê o texto completo).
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
** searchContact (pública, const) — comando SEARCH
** -----------------------------------------------
** 1) Se a agenda estiver vazia, avisa e volta ao menu.
** 2) Mostra a tabela resumida.
** 3) Pede um índice. Como são no máximo 8 contatos, um índice válido é
**    SEMPRE um único dígito entre 0 e _count - 1. Então basta checar:
**    - a entrada tem exatamente 1 caractere;
**    - esse caractere é um dígito;
**    - o valor (caractere - '0') é menor que _count.
**    Isso já rejeita "", "abc", "-1", "12", " 3", "9" etc. sem precisar
**    converter string -> número.
**    ("input[0] - '0'" funciona porque os dígitos são consecutivos na
**    tabela ASCII: '3' - '0' == 3.)
** 4) Índice inválido -> mensagem de erro e volta ao menu (é o
**    "comportamento relevante" que escolhemos).
**
** É const: pesquisar não altera a agenda.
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
