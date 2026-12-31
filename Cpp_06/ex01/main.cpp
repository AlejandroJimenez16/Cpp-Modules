/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejandj <alejandj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 13:07:39 by alejandj          #+#    #+#             */
/*   Updated: 2026/12/31 15:28:30 by alejandj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"

#define GREEN "\033[1;32m"
#define RED "\033[1;31m"
#define RESET "\033[0m"

int main(void)
{
	Data data;
	data.value = 42;

	std::cout << "========== SERIALIZER TEST ==========" << std::endl;

	Data* original = &data;
	std::cout << "Original     : " << original << " (value = " << original->value << ")" << std::endl;

	uintptr_t raw = Serializer::serialize(original);
	std::cout << "Serialized   : " << raw << std::endl;

	Data* result = Serializer::deserialize(raw);
	std::cout << "Deserialized : " << result << " (value = " << result->value << ")" << std::endl;

	if (original == result)
		std::cout << GREEN << "OK: same address!!" << RESET << std::endl;
	else
		std::cerr << RED << "ERROR: address is not equal" << RESET << std::endl;

	std::cout << "=====================================" << std::endl;

	return (0);
}
