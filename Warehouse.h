#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>
#include <unordered_map>
#include <vector>
#include "Bin.h"

class Warehouse {
public:
    std::string handleCommand(const std::vector<std::string>& tokens);

private:
    std::string handleCreateBin(const std::vector<std::string>& args);
    static bool parseCapacity(const std::string& text, int& outCapacity);
    static bool isValidBinId(const std::string& binId); // Added function
    std::unordered_map<std::string, Bin> bins_; 
};

#endif 
