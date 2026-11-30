#include "KitchenPlan.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

KitchenPlan::KitchenPlan()
        : sizeX(1),
          sizeY(1),
          sizeZ(1) {
}

KitchenPlan::KitchenPlan(double sx, double sy, double sz)
        : sizeX(sx),
          sizeY(sy),
          sizeZ(sz) {

    if (sx <= 0 ||
        sy <= 0 ||
        sz <= 0) {
        throw std::invalid_argument(
                "wrong size(s)");
    }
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

bool KitchenPlan::removeCabinet(std::size_t index) {
    if (index >= cabinets.size()) {
        return false;
    }

    cabinets.erase(cabinets.begin() + index);
    return true;
}

bool KitchenPlan::removeAppliance(std::size_t index) {
    if (index >= appliances.size()) {
        return false;
    }

    appliances.erase(appliances.begin() + index);
    return true;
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
    constexpr double EPSILON = 1e-9;
    constexpr double MIN_DISTANCE = 2.0;

    auto isInsideKitchen = [this](const KitchenObject& object) {
        double minX = object.getPosX() - object.getSizeX() / 2;
        double maxX = object.getPosX() + object.getSizeX() / 2;

        double minY = object.getPosY() - object.getSizeY() / 2;
        double maxY = object.getPosY() + object.getSizeY() / 2;

        double minZ = object.getPosZ() - object.getSizeZ() / 2;
        double maxZ = object.getPosZ() + object.getSizeZ() / 2;

        return minX >= -EPSILON &&
               minY >= -EPSILON &&
               minZ >= -EPSILON &&
               maxX <= sizeX + EPSILON &&
               maxY <= sizeY + EPSILON &&
               maxZ <= sizeZ + EPSILON;
    };

    for (const KitchenCabinet& cabinet : cabinets) {
        if (!isInsideKitchen(cabinet)) {
            return false;
        }
    }

    for (const Appliance& appliance : appliances) {
        if (!isInsideKitchen(appliance)) {
            return false;
        }

        double bottomZ =
                appliance.getPosZ() - appliance.getSizeZ() / 2;

        if (std::abs(bottomZ) > EPSILON) {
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

                if (distance < MIN_DISTANCE - EPSILON) {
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
bool KitchenPlan::operator==(const KitchenPlan& other) const {
    constexpr double EPSILON = 1e-9;

    return std::abs(sizeX - other.sizeX) < EPSILON &&
           std::abs(sizeY - other.sizeY) < EPSILON &&
           std::abs(sizeZ - other.sizeZ) < EPSILON &&
           cabinets == other.cabinets &&
           appliances == other.appliances;
}

std::ostream& operator<<(std::ostream& out, const KitchenPlan& plan) {
    out << plan.getSizeX() << ' ' << plan.getSizeY() << ' '
        << plan.getSizeZ();

    out << ' ' << plan.getCabinets().size();
    for (const KitchenCabinet& cabinet : plan.getCabinets()) {
        out << ' ' << cabinet;
    }

    out << ' ' << plan.getAppliances().size();
    for (const Appliance& appliance : plan.getAppliances()) {
        out << ' ' << appliance;
    }
    return out;
}

std::istream& operator>>(std::istream& in, KitchenPlan& plan) {
    double sx, sy, sz;
    std::size_t cabinetCount;

    if (!(in >> sx >> sy >> sz >> cabinetCount)) {
        return in;
    }

    try {
        KitchenPlan result(sx, sy, sz);

        for (std::size_t i = 0; i < cabinetCount; ++i) {
            KitchenCabinet cabinet;
            if (!(in >> cabinet)) {
                return in;
            }
            result.addCabinet(cabinet);
        }

        std::size_t applianceCount;
        if (!(in >> applianceCount)) {
            return in;
        }

        for (std::size_t i = 0; i < applianceCount; ++i) {
            Appliance appliance;
            if (!(in >> appliance)) {
                return in;
            }
            result.addAppliance(appliance);
        }

        plan = result;
    } catch (const std::invalid_argument&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}
