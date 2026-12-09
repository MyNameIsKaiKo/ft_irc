/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldepenne <ldepenne@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:24:28 by jleray            #+#    #+#             */
/*   Updated: 2026/12/08 14:09:02 by ldepenne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_CPP
#define HEADER_CPP

#include <string>
#include <iostream>
#include "./Message.hpp"

Message	tokenize(std::string raw);
void	parseBuffer(char *buff);

#endif
