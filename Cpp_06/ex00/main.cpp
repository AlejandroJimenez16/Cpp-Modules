/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:10:19 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/29 13:54:27 by alejandj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#define RED "\033[1;31m"
#define RESET "\033[0m"

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << RED << "ERROR: expected 1 argument" << RESET << std::endl;
		return (1);
	}

	std::string literal = argv[1];

	if (literal.empty())
	{
		std::cerr << RED << "ERROR: empty argument" << RESET << std::endl;
		return (1);
	}

	ScalarConverter::convert(literal);

	return (0);
}
