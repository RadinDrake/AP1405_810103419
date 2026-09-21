#include "Warehouse.h"
#include <cctype>
#include <climits>
#include <algorithm>

bool Warehouse::parseCapacity(const std::string& text, int& outCapacity) {
    if (text.empty()) return false;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    try {
        long long value = std::stoll(text);
        if (value <= 0 || value > INT_MAX) return false;
        outCapacity = static_cast<int>(value);
        return true;
    } catch (...) {
        return false;
    }
}

bool Warehouse::isValidBinId(const std::string& binId) {
    if (binId.size() < 2 || binId[0] != 'B') return false;
    for (size_t i = 1; i < binId.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(binId[i]))) return false;
    }
    return true;
}

bool Warehouse::parseNonNegativeInt(const std::string& text, int& outVal) {
    if (text.empty()) return false;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    try {
        long long value = std::stoll(text);
        if (value < 0 || value > INT_MAX) return false;
        outVal = static_cast<int>(value);
        return true;
    } catch (...) {
        return false;
    }
}

bool Warehouse::isValidShipmentId(const std::string& shipmentId) {
    if (shipmentId.size() < 2 || shipmentId[0] != 'S') return false;
    for (size_t i = 1; i < shipmentId.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(shipmentId[i]))) return false;
    }
    return true;
}

bool Warehouse::parsePositiveDouble(const std::string& text, double& outVal) {
    try {
        size_t idx = 0;
        double val = std::stod(text, &idx);
        if (idx != text.size() || val <= 0.0) return false;
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

std::string Warehouse::handleCreateBin(const std::vector<std::string>& args) {
    if (args.size() != 3) {
        return "Error: Invalid capacity";
    }
    const std::string& binId = args[0];
    const std::string& capacityText = args[1];
    const std::string& typeText = args[2];

    if (!isValidBinId(binId)) {
        return "Error: Invalid bin ID format";
    }
    if (bins_.find(binId) != bins_.end()) {
        return "Error: A bin with this ID already exists";
    }
    BinType type;
    if (!Bin::parseType(typeText, type)) {
        return "Error: Invalid bin type";
    }
    int capacity;
    if (!parseCapacity(capacityText, capacity)) {
        return "Error: Invalid capacity";
    }

    bins_.emplace(binId, Bin(binId, capacity, type));
    return "Success: Storage bin " + binId + " created successfully";
}

bool Warehouse::canPlaceBulkInBin(const Bin& bin, const Shipment& shipment) const {
    if (bin.getFreeCapacity() < shipment.getQuantity()) {
        return false;
    }

    auto it = binContents_.find(bin.getId());
    if (it != binContents_.end() && !it->second.empty()) {
        for (const auto& item : it->second) {
            bool hasRegular = (item.getCategory() == ProductCategory::REGULAR);
            bool hasGreenhouse = (item.getCategory() == ProductCategory::GREENHOUSE);

            if (shipment.getCategory() == ProductCategory::REGULAR && hasGreenhouse) return false;
            if (shipment.getCategory() == ProductCategory::GREENHOUSE && hasRegular) return false;
        }
    }

    if (bin.getType() == BinType::DEDICATED) {
        std::string existingFruit = getBinFruitType(bin.getId());
        if (!existingFruit.empty() && existingFruit != shipment.getProductName()) {
            return false;
        }
        return true;
    }

    if (shipment.getCategory() == ProductCategory::ORGANIC) {
        if (bin.getType() == BinType::STANDARD) {
            return false;
        }
    }

    return true;
}

std::string Warehouse::findBestBinForBulk(const Shipment& shipment) const {
    std::string bestDedicatedId = "";
    int bestDedicatedNum = INT_MAX;

    std::string bestOtherId = "";
    int bestOtherNum = INT_MAX;

    for (const auto& pair : bins_) {
        const Bin& bin = pair.second;
        if (canPlaceBulkInBin(bin, shipment)) {
            int num = std::stoi(bin.getId().substr(1));
            if (bin.getType() == BinType::DEDICATED) {
                if (num < bestDedicatedNum) {
                    bestDedicatedNum = num;
                    bestDedicatedId = bin.getId();
                }
            } else {
                if (num < bestOtherNum) {
                    bestOtherNum = num;
                    bestOtherId = bin.getId();
                }
            }
        }
    }

    if (!bestDedicatedId.empty()) return bestDedicatedId;
    return bestOtherId;
}

std::string Warehouse::handleReceiveShipment(const std::vector<std::string>& args) {
    if (args.size() != 7 && args.size() != 8) {
        return "Error: Invalid shipment parameters";
    }

    std::string shipmentId = args[0];
    if (!isValidShipmentId(shipmentId) || shipmentIds_.count(shipmentId) > 0) {
        return "Error: A shipment with this ID already exists";
    }

    DeliveryType deliveryType;
    if (!Shipment::parseDeliveryType(args[1], deliveryType)) {
        return "Error: Invalid shipment parameters";
    }

    size_t offset = (deliveryType == DeliveryType::DIRECT) ? 1 : 0;
    if (args.size() != 7 + offset) {
        return "Error: Invalid shipment parameters";
    }

    std::string targetBinId = "";
    if (deliveryType == DeliveryType::DIRECT) {
        targetBinId = args[2];
    }

    std::string productName = args[2 + offset];
    std::string categoryText = args[3 + offset];
    std::string quantityText = args[4 + offset];
    std::string freshnessText = args[5 + offset];
    std::string decayRateText = args[6 + offset];

    ProductCategory category;
    if (!Shipment::parseCategory(categoryText, category)) {
        return "Error: Invalid product category";
    }

    int quantity = 0;
    if (!parseCapacity(quantityText, quantity)) {
        return "Error: Invalid shipment parameters";
    }

    double freshness = 0.0;
    if (!parsePositiveDouble(freshnessText, freshness) || freshness < 1.0 || freshness > 100.0) {
        return "Error: Invalid shipment parameters";
    }

    double decayRate = 0.0;
    if (!parsePositiveDouble(decayRateText, decayRate)) {
        return "Error: Invalid shipment parameters";
    }

    Shipment shipment(shipmentId, deliveryType, productName, category, quantity, freshness, decayRate);

    if (deliveryType == DeliveryType::DIRECT) {
        auto it = bins_.find(targetBinId);
        if (it == bins_.end()) {
            return "Error: Bin " + targetBinId + " does not exist";
        }
        Bin& bin = it->second;

        if (bin.getFreeCapacity() < quantity) {
            return "Error: Bin capacity exceeded";
        }
        if (bin.getType() == BinType::DEDICATED && !bin.isEmpty() && getBinFruitType(targetBinId) != productName) {
            return "Error: Incompatible product type for dedicated bin";
        }

        shipmentIds_.insert(shipmentId);
        bin.addUsedCapacity(quantity);
        //bin.setCurrentFruitType(productName);
        binContents_[targetBinId].push_back(shipment);

        return "Success: Shipment " + shipmentId + " stored in bin " + targetBinId;
    } else {
        std::string chosenBinId = findBestBinForBulk(shipment);
        shipmentIds_.insert(shipmentId);

        if (!chosenBinId.empty()) {
            Bin& bin = bins_[chosenBinId];
            bin.addUsedCapacity(quantity);
            //bin.setCurrentFruitType(productName);
            binContents_[chosenBinId].push_back(shipment);

            return "Success: Shipment " + shipmentId + " stored in bin " + chosenBinId;
        } else {
            waitingQueue_.push_back(shipment);
            return "Success: Shipment " + shipmentId + " added to waiting queue";
        }
    }
}

void Warehouse::processWaitingQueue() {
    size_t qSize = waitingQueue_.size();
    for (size_t i = 0; i < qSize; ++i) {
        Shipment frontShipment = waitingQueue_.front();
        waitingQueue_.pop_front();

        std::string chosenBinId = findBestBinForBulk(frontShipment);
        if (!chosenBinId.empty()) {
            Bin& bin = bins_[chosenBinId];
            bin.addUsedCapacity(frontShipment.getQuantity());
            //bin.setCurrentFruitType(frontShipment.getProductName());
            binContents_[chosenBinId].push_back(frontShipment);
        } else {
            waitingQueue_.push_back(frontShipment);
        }
    }
}

std::string Warehouse::handleTick(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        return "Error: Invalid time units";
    }

    int timeUnits = 0;
    if (!parseNonNegativeInt(args[0], timeUnits)) {
        return "Error: Invalid time units";
    }

    // 1. Update freshness for shipments in bins
    for (auto& pair : binContents_) {
        const std::string& binId = pair.first;
        Bin& bin = bins_[binId];
        double retentionFactor = bin.getRetentionFactor();
        for (auto& shipment : pair.second) {
            shipment.decayInBin(retentionFactor, timeUnits);
        }
    }

    // 2. Update freshness for shipments in waiting queue & filter out spoiled ones
    std::deque<Shipment> survivingQueue;
    for (auto& shipment : waitingQueue_) {
        shipment.decayInQueue(timeUnits);
        if (!shipment.isSpoiled()) {
            survivingQueue.push_back(shipment);
        } else {
            // Remove from globally tracked IDs if spoiled in queue
            shipmentIds_.erase(shipment.getId());
        }
    }
    waitingQueue_ = survivingQueue;

    // 3. Process remaining queue items for entry into bins
    processWaitingQueue();

    return "Success: Time advanced by " + std::to_string(timeUnits) + " units";
}

std::string Warehouse::handleCheckSpoilage(const std::vector<std::string>& /*args*/) {
    // check_spoilage takes no arguments and has no structural-error case,
    // so we ignore any extra tokens and always proceed.
 
    struct RemovedItem {
        std::string shipmentId;
        std::string productName;
        int quantity;
    };
 
    // binId -> list of shipments removed from it, built in ascending bin-id order.
    std::vector<std::pair<std::string, std::vector<RemovedItem>>> report;
 
    // Visit bins sorted ascending by their numeric id (same convention used
    // in findBestBinForBulk).
    std::vector<std::string> binIds;
    binIds.reserve(bins_.size());
    for (const auto& kv : bins_) binIds.push_back(kv.first);
    std::sort(binIds.begin(), binIds.end(), [](const std::string& a, const std::string& b) {
        return std::stoi(a.substr(1)) < std::stoi(b.substr(1));
    });
 
    for (const auto& binId : binIds) {
        auto contentsIt = binContents_.find(binId);
        if (contentsIt == binContents_.end() || contentsIt->second.empty()) continue;
 
        std::vector<Shipment>& contents = contentsIt->second;
        std::vector<RemovedItem> removedHere;
        std::vector<Shipment> remaining;
        remaining.reserve(contents.size());
 
        for (const auto& shipment : contents) {
            if (shipment.isSpoiled()) {
                // Free the capacity it was occupying and let its ID be reused.
                bins_.at(binId).removeUsedCapacity(shipment.getQuantity());
                shipmentIds_.erase(shipment.getId());
                removedHere.push_back({shipment.getId(), shipment.getProductName(), shipment.getQuantity()});
            } else {
                remaining.push_back(shipment);
            }
        }
 
        if (!removedHere.empty()) {
            contents = remaining; // drop the spoiled shipments from this bin
            report.emplace_back(binId, std::move(removedHere));
            // Note: if `remaining` is now empty and this bin is dedicated,
            // getBinFruitType() will naturally return "" (front() of an
            // empty vector is never read since we guard on !empty()),
            // so the bin is free to accept any new fruit type next time.
        }
    }
 
    if (report.empty()) {
        return "No spoiled product found.";
    }
 
    std::string output = "Spoiled shipments removed:";
    for (const auto& binEntry : report) {
        for (const auto& item : binEntry.second) {
            output += "\n- Bin " + binEntry.first + ": Shipment " + item.shipmentId +
                      " (" + item.productName + ", " + std::to_string(item.quantity) + " units)";
        }
    }
    return output;
}

std::string Warehouse::getBinFruitType(const std::string& binId) const {
    auto it = binContents_.find(binId);
    if (it != binContents_.end() && !it->second.empty()) {
        return it->second.front().getProductName();
    }
    return "";
}

std::string Warehouse::handleCommand(const std::vector<std::string>& tokens) {
    if (tokens.empty()) return "";
    const std::string& command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());

    if (command == "create_bin") {
        return handleCreateBin(args);
    }
    if (command == "receive_shipment") {
        return handleReceiveShipment(args);
    }
    if (command == "tick") {
        return handleTick(args);
    }
    if (command == "check_spoilage") {
        return handleCheckSpoilage(args);
    }

    return "Error: Unknown command";
}