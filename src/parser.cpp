#include "parser.hpp"
#include <sstream>

#include "parser.hpp"
#include <sstream>
#include <string>
#include <vector>

std::string preprocessInput(const std::string &input)
{
std::string result;
  for (char c : input){
    if (c == '>' || c == '&')
    {result += ' ';
     result += c;
     result += ' ';
}else{
    result += c;
 }
}
    return result;
}

std::vector<std::string> Parser::parseInput(const std::string &input)
{
std::string line = preprocessInput(input);
    std::stringstream ss(input);
    std::string token;
    std::vector<std::string> tokens;

    while (ss >> token)
        tokens.push_back(token);

    return tokens;
}
