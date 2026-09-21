#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include "Bin.h"
#include "Shipment.h"

class Warehouse {
public:
    std::string handleCommand(const std::vector<std::string>& tokens);

private:
    std::string handleCreateBin(const std::vector<std::string>& args);
    std::string handleReceiveShipment(const std::vector<std::string>& args);
    std::string handleTick(const std::vector<std::string>& args);

    std::string handleCheckSpoilage(const std::vector<std::string>& args);

    static bool parseCapacity(const std::string& text, int& outCapacity);
    static bool parseNonNegativeInt(const std::string& text, int& outVal);
    static bool isValidBinId(const std::string& binId);
    static bool isValidShipmentId(const std::string& shipmentId);
    static bool parsePositiveDouble(const std::string& text, double& outVal);

    bool canPlaceBulkInBin(const Bin& bin, const Shipment& shipment) const;
    std::string findBestBinForBulk(const Shipment& shipment) const;
    void processWaitingQueue();
    std::string getBinFruitType(const std::string& binId) const;

    std::unordered_map<std::string, Bin> bins_;
    std::unordered_set<std::string> shipmentIds_; 
    std::deque<Shipment> waitingQueue_;
    std::unordered_map<std::string, std::vector<Shipment>> binContents_;
};

#endif 