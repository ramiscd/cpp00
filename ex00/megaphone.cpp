/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   megaphone.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:39:59 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/03 20:30:00 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>	// para usar std::cout e std::endl
#include <string>	// para usar std::string
#include <cctype>	// para usar std::toupper

/*
** printUpper
** ----------
** Recebe uma string e escreve cada caractere dela na saída padrão já
** convertido para MAIÚSCULO.
**
** - "static" aqui significa que a função só existe dentro deste arquivo
**   (ligação interna). Ninguém de fora precisa dela.
** - O parâmetro é "std::string const &": uma REFERÊNCIA constante. Referência
**   evita copiar a string inteira (seria lento com textos grandes) e "const"
**   garante que a função não vai alterar o texto original.
** - std::toupper espera um valor que caiba em "unsigned char" (ou EOF). Se
**   passarmos um char negativo (ex.: letras acentuadas em UTF-8), o
**   comportamento é indefinido. Por isso fazemos o cast para unsigned char
**   antes, e depois voltamos para char para imprimir como caractere (e não
**   como número).
** - static_cast<> é o jeito "C++" de converter tipos: é explícito e o
**   compilador verifica se a conversão faz sentido (diferente do cast de C).
*/
static void	printUpper(std::string const &str)
{
	for (std::string::size_type i = 0; i < str.length(); i++)
		std::cout << static_cast<char>(std::toupper(static_cast<unsigned char>(str[i])));
}

/*
** main
** ----
** Ponto de entrada do programa.
**
** - argc = quantidade de argumentos (inclui o nome do programa em argv[0]).
** - argv = vetor de strings em estilo C com os argumentos.
**
** Comportamento exigido pelo subject:
** 1) Sem argumentos (argc < 2): imprime a mensagem de "microfonia".
** 2) Com argumentos: imprime todos eles em maiúsculo, um colado no outro
**    (SEM espaço extra entre eles — repare no exemplo do subject: os espaços
**    que aparecem na saída já estavam DENTRO dos argumentos, como em " ! ").
** 3) No final, sempre uma quebra de linha (std::endl também faz flush).
**
** Cada argv[i] (char *) é convertido para std::string antes de ser passado
** para printUpper: isso é "resolver de maneira C++", como pede o subject.
*/
int	main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
		return (0);
	}
	for (int i = 1; i < argc; i++)
		printUpper(std::string(argv[i]));
	std::cout << std::endl;
	return (0);
}
