#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <iostream>
#include "./Message.hpp"

Message	tokenize(std::string raw);
std::vector<Message>	parseBuffer(int clientFd, std::string& buffer);

#endif
