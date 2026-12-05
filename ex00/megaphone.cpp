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

#include <iostream>	// for std::cout and std::endl
#include <string>	// for std::string
#include <cctype>	// for std::toupper

/*
** printUpper
** ----------
** Takes a string and writes each of its characters to standard output,
** converted to UPPERCASE.
**
** - "static" here means the function only exists inside this file
**   (internal linkage). Nothing outside needs it.
** - The parameter is "std::string const &": a CONST REFERENCE. A reference
**   avoids copying the whole string (slow for large texts) and "const"
**   guarantees the function will not modify the original text.
** - std::toupper expects a value that fits in an "unsigned char" (or EOF).
**   Passing a negative char (e.g. accented letters in UTF-8) is undefined
**   behavior. That is why we cast to unsigned char first, and then back to
**   char so it is printed as a character (and not as a number).
** - static_cast<> is the "C++ way" of converting types: it is explicit and
**   the compiler checks that the conversion makes sense (unlike a C cast).
*/
static void	printUpper(std::string const &str)
{
	for (std::string::size_type i = 0; i < str.length(); i++)
		std::cout << static_cast<char>(std::toupper(static_cast<unsigned char>(str[i])));
}

/*
** main
** ----
** Program entry point.
**
** - argc = number of arguments (includes the program name in argv[0]).
** - argv = array of C-style strings with the arguments.
**
** Behavior required by the subject:
** 1) No arguments (argc < 2): print the "feedback noise" message.
** 2) With arguments: print all of them in uppercase, one right after the
**    other (NO extra space between them — look at the subject's example:
**    the spaces in the output were already INSIDE the arguments, as in " ! ").
** 3) At the end, always a newline (std::endl also flushes the stream).
**
** Each argv[i] (char *) is converted to a std::string before being passed
** to printUpper: this is "solving it the C++ way", as the subject asks.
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
