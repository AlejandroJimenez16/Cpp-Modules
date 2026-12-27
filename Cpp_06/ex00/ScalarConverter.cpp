/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:50:35 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/27 14:20:35 by alejandj         ###   ########.fr       */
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
	if (literal.length() == 1 && !isdigit(literal[0]))
		return (false);

	for (size_t i = 0; i < literal.length(); i++)
	{
		if (i == 0 && (literal[i] == '+' || literal[i] == '-'))
			continue ;

		if (!isdigit(literal[i]))
			return (false);
	}

	return (true);
}

static bool isDecimalLiteral(const std::string& literal)
{
	size_t pos = literal.find(".");

	if (pos == std::string::npos)
		return (false);

	std::string left = literal.substr(0, pos);
	std::string right = literal.substr(pos + 1);

	if (left.empty() || right.empty())
		return (false);
	
	// --- Left ---
	if (!isIntLiteral(left))
		return (false);

	// --- Right ---
	size_t len = right.length();

	if (len == 1 && !isdigit(right[0]))
		return (false);

	for (size_t i = 0; i < len; i++)
	{
		if (i == len - 1 && (right[len - 1] == 'f'))
			continue ;

		if (!isdigit(right[i]))
			return (false);
	}

	return (true);
}

static std::string formatFloatDouble(double value)
{
	std::ostringstream os;
	os << value;
	std::string format = os.str();
		
	if (format.find_first_not_of("+-0123456789") == std::string::npos)
		format += ".0";

	return (format);
}

static void printConversion(const std::string& literal)
{
	double value = strtod(literal.c_str(), NULL);

	// --- char ---
	if (value < CHAR_MIN || value > CHAR_MAX)
		std::cout << "char: impossible" << std::endl;
	else if (!isprint(value))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(value) << "'" << std::endl;

	// --- int ---
	if (value < INT_MIN || value > INT_MAX)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(value) << std::endl;

	// --- float ---
	if (value < -FLT_MAX || value > FLT_MAX)
		std::cout << "float: impossible" << std::endl;
	else
		std::cout << "float: " << formatFloatDouble(static_cast<float>(value)) << "f" << std::endl;
		
	// --- double ---
	std::cout << "double: " << formatFloatDouble(value) << std::endl;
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
		std::cout << "float: " << static_cast<float>(c) << ".0f" << std::endl;
		std::cout << "double: " << static_cast<double>(c) << ".0" << std::endl;

		return ;
	}

	// 3. Check if is int, float o double
	if (isIntLiteral(literal) || isDecimalLiteral(literal))
	{
		printConversion(literal);
		return ;
	}

	// 4. Invalid value
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
	
}
