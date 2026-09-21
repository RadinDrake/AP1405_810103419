#include "Shipment.h"

Shipment::Shipment(const std::string& id, DeliveryType deliveryType, const std::string& productName,
                   ProductCategory category, int quantity, double freshness, double decayRate)
    : id_(id), deliveryType_(deliveryType), productName_(productName),
      category_(category), quantity_(quantity), freshness_(freshness), decayRate_(decayRate) {}

void Shipment::decayInBin(double retentionFactor, int timeUnits) {
    for (int t = 0; t < timeUnits; ++t) {
        if (freshness_ <= 0.0) {
            freshness_ = 0.0;
            break;
        }

        double effectiveRate = decayRate_;
        if (category_ == ProductCategory::REGULAR) {
            effectiveRate = decayRate_ * retentionFactor;
        } else if (category_ == ProductCategory::ORGANIC) {
            if (freshness_ > 50.0) {
                effectiveRate = decayRate_ * retentionFactor;
            } else {
                effectiveRate = 2.0 * decayRate_ * retentionFactor;
            }
        } else if (category_ == ProductCategory::GREENHOUSE) {
            effectiveRate = decayRate_;
        }

        freshness_ -= effectiveRate;
        if (freshness_ < 0.0) {
            freshness_ = 0.0;
        }
    }
}

void Shipment::decayInQueue(int timeUnits) {
    for (int t = 0; t < timeUnits; ++t) {
        if (freshness_ <= 0.0) {
            freshness_ = 0.0;
            break;
        }
        freshness_ -= (2.0 * decayRate_);
        if (freshness_ < 0.0) {
            freshness_ = 0.0;
        }
    }
}

bool Shipment::parseDeliveryType(const std::string& text, DeliveryType& outType) {
    if (text == "DIRECT") {
        outType = DeliveryType::DIRECT;
        return true;
    }
    if (text == "BULK") {
        outType = DeliveryType::BULK;
        return true;
    }
    return false;
}

bool Shipment::parseCategory(const std::string& text, ProductCategory& outCategory) {
    if (text == "regular") {
        outCategory = ProductCategory::REGULAR;
        return true;
    }
    if (text == "organic") {
        outCategory = ProductCategory::ORGANIC;
        return true;
    }
    if (text == "greenhouse") {
        outCategory = ProductCategory::GREENHOUSE;
        return true;
    }
    return false;
}