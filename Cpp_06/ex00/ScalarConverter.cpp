/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:50:35 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/22 17:23:17 by alejandj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& object)
{
	(void)object;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& object)
{
	(void)object;
	return (*this);
}

ScalarConverter::~ScalarConverter() {}

// ===================================================================================

static bool isPseudoLiteral(const std::string& literal)
{
	return (literal == "+inff" || literal == "-inff" || literal == "nanf" 
		|| literal == "+inf" || literal == "-inf" || literal == "nan");
}

static bool isCharLiteral(const std::string& literal)
{
	if (literal.length() != 1)
		return (false);

	if (isdigit(literal[0]))
		return (false);

	return (true);
}

static bool isIntLiteral(const std::string& literal)
{
	for (size_t i = 0; i < literal.length(); i++)
	{
		if (i == 0 && (literal[i] == '+' || literal[i] == '-'))
			continue ;

		if (!isdigit(literal[i]))
			return (false);
	}

	return (true);
}

void ScalarConverter::convert(const std::string& literal)
{
	// 1. Check if is pseudo-literal
	if (isPseudoLiteral(literal))
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;

		if (literal == "+inf" || literal == "-inf" || literal == "nan")
		{
			std::cout << "float: " << literal + 'f' << std::endl;
			std::cout << "double: " << literal << std::endl;
		}
		else
		{
			std::cout << "float: " << literal << std::endl;
			std::cout << "double: " << literal.substr(0, literal.length() - 1) << std::endl;
		}

		return ;
	}
	
	// 2. Check if is char
	if (isCharLiteral(literal))
	{
		char c = literal[0];

		if (!isprint(c))
			std::cout << "char: Non displayable" << std::endl;
		else
			std::cout << "char: '" << c << "'" << std::endl;

		std::cout << "int: " << static_cast<int>(c) << std::endl;
		std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(c) << "f" << std::endl;
		std::cout << "double: " << static_cast<double>(c) << std::endl;

		return ;
	}

	// 3. Check if is int
	if (isIntLiteral(literal))
	{
		double n = strtod(literal.c_str(), NULL);

		if (n < CHAR_MIN || n > CHAR_MAX)
			std::cout << "char: impossible" << std::endl;
		else if (!isprint(n))
			std::cout << "char: Non displayable" << std::endl;
		else
			std::cout << "char: '" << static_cast<char>(n) << "'" << std::endl;

		if (n < INT_MIN || n > INT_MAX)
			std::cout << "int: impossible" << std::endl;
		else
			std::cout << "int: " << static_cast<int>(n) << std::endl;

		if (n < -FLT_MAX || n > FLT_MAX)
			std::cout << "float: impossible" << std::endl;
		else
		{
			// Scientific notation
			if (n <= -1000000 || n >= 1000000)
				std::cout << "float: " << static_cast<float>(n) << "f" << std::endl;
			else
				std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(n) << "f" << std::endl;
		}

		std::cout << "double: " << n << std::endl;

		return ;
	}

	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
	
}
