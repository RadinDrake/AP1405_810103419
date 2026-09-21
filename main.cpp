#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Warehouse.h"

static std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

int main() {
    Warehouse warehouse;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) continue; 
        std::string output = warehouse.handleCommand(tokens);
        if (!output.empty()) {
            std::cout << output << std::endl;
        }
    }

    return 0;
}
