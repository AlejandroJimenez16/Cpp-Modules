/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:50:35 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/30 10:51:35 by alejandj         ###   ########.fr       */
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

static bool isPseudoLiteral(const std::string& literal)
{
	return (literal == "+inff" || literal == "-inff" || literal == "inff" || literal == "nanf"
		|| literal == "+inf" || literal == "-inf" || literal == "inf" || literal == "nan");
}

static bool isCharLiteral(const std::string& literal)
{
	if (literal.length() != 1)
		return (false);

	if (std::isdigit(literal[0]))
		return (false);

	return (true);
}

static bool isIntLiteral(const std::string& literal)
{
	if (literal.empty())
		return (false);

	for (size_t i = 0; i < literal.length(); i++)
	{
		if (i == 0 && literal.length() > 1 && (literal[i] == '+' || literal[i] == '-'))
			continue ;

		if (!std::isdigit(literal[i]))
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

	bool hasDigitL = false;
	bool hasDigitR = false;

	// --- Left ---
	for (size_t i = 0; i < left.length(); i++)
	{
		if (i == 0 && (left[i] == '+' || left[i] == '-'))
			continue ;

		if (!std::isdigit(left[i]))
			return (false);

		hasDigitL = true;
	}

	// --- Right ---
	for (size_t i = 0; i < right.length(); i++)
	{
		if (i == right.length() - 1 && (right[right.length() - 1] == 'f'))
			continue ;

		if (!std::isdigit(right[i]))
			return (false);

		hasDigitR = true;
	}

	if (!hasDigitL && !hasDigitR)
		return (false);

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

static void printConversion(double value)
{
	// --- char ---
	if (value < 0 || value > 127)
		std::cout << "char: impossible" << std::endl;
	else if (!std::isprint(value))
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
	if (value < -DBL_MAX || value > DBL_MAX)
		std::cout << "double: impossible" << std::endl;
	else
		std::cout << "double: " << formatFloatDouble(value) << std::endl;
}

void ScalarConverter::convert(const std::string& literal)
{
	if (isPseudoLiteral(literal))
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;

		if (literal == "+inf" || literal == "-inf" || literal == "inf" || literal == "nan")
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

	if (isCharLiteral(literal) || isIntLiteral(literal) || isDecimalLiteral(literal))
	{
		double value;

		if (isCharLiteral(literal))
			value = static_cast<unsigned char>(literal[0]);
		else
			value = strtod(literal.c_str(), NULL);

		printConversion(value);
		return ;
	}

	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}
