/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:25:36 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/12 19:20:51 by alejandj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <string>
#include <iostream>		// std::fixed
#include <iomanip>		// std::setprecision
#include <cstdlib>		// strtod
#include <climits>

class ScalarConverter
{
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter& object);
		ScalarConverter& operator=(const ScalarConverter& object);
		~ScalarConverter();

	public:
		static void convert(const std::string& literal);
};

#endif