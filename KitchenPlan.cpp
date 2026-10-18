
#include "KitchenPlan.h"

#include <algorithm>
#include <cmath>

KitchenPlan::KitchenPlan()
        : sizeX(0),
          sizeY(0),
          sizeZ(0) {
}

KitchenPlan::KitchenPlan(
        double sx, double sy, double sz)
        : sizeX(sx > 0 ? sx : 0),
          sizeY(sy > 0 ? sy : 0),
          sizeZ(sz > 0 ? sz : 0) {
}

double KitchenPlan::getSizeX() const {
    return sizeX;
}

double KitchenPlan::getSizeY() const {
    return sizeY;
}

double KitchenPlan::getSizeZ() const {
    return sizeZ;
}

void KitchenPlan::addCabinet(
        const KitchenCabinet& cabinet) {
    cabinets.push_back(cabinet);
}

void KitchenPlan::addAppliance(
        const Appliance& appliance) {
    appliances.push_back(appliance);
}

const std::vector<KitchenCabinet>&
KitchenPlan::getCabinets() const {
    return cabinets;
}

const std::vector<Appliance>&
KitchenPlan::getAppliances() const {
    return appliances;
}

bool KitchenPlan::checkConditions() const {
    const double minDistance = 2.0;

    if (sizeX <= 0 || sizeY <= 0 || sizeZ <= 0) {
        return false;
    }

    for (const Appliance& appliance : appliances) {
        double bottomZ =
                appliance.getPosZ()
                - appliance.getSizeZ() / 2;

        if (bottomZ != 0) {
            return false;
        }
    }

    for (std::size_t i = 0; i < cabinets.size(); ++i) {
        for (std::size_t j = i + 1;
             j < cabinets.size(); ++j) {

            const KitchenCabinet& first = cabinets[i];
            const KitchenCabinet& second = cabinets[j];

            if (first.intersection(second)) {
                return false;
            }

            if (first.getMaterial() != second.getMaterial()) {
                double dx = std::max(
                        0.0,
                        std::abs(first.getPosX() - second.getPosX())
                        - (first.getSizeX() + second.getSizeX()) / 2
                );

                double dy = std::max(
                        0.0,
                        std::abs(first.getPosY() - second.getPosY())
                        - (first.getSizeY() + second.getSizeY()) / 2
                );

                double dz = std::max(
                        0.0,
                        std::abs(first.getPosZ() - second.getPosZ())
                        - (first.getSizeZ() + second.getSizeZ()) / 2
                );

                double distance = std::sqrt(
                        dx * dx + dy * dy + dz * dz
                );

                if (distance < minDistance) {
                    return false;
                }
            }
        }
    }

    for (std::size_t i = 0; i < appliances.size(); ++i) {
        for (std::size_t j = i + 1;
             j < appliances.size(); ++j) {

            if (appliances[i].intersection(appliances[j])) {
                return false;
            }
        }
    }

    for (const KitchenCabinet& cabinet : cabinets) {
        for (const Appliance& appliance : appliances) {
            if (cabinet.intersection(appliance)) {
                return false;
            }
        }
    }

    return true;
}
