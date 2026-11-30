#pragma once

#include <istream>
#include <ostream>
#include <vector>

#include "KitchenCabinet.h"
#include "Appliance.h"

class KitchenPlan {
private:
    double sizeX;
    double sizeY;
    double sizeZ;

    std::vector<KitchenCabinet> cabinets;
    std::vector<Appliance> appliances;

public:
    KitchenPlan();

    KitchenPlan(double sx, double sy, double sz);

    KitchenPlan(const KitchenPlan& other) = default;

    double getSizeX() const;
    double getSizeY() const;
    double getSizeZ() const;

    void addCabinet(const KitchenCabinet& cabinet);
    void addAppliance(const Appliance& appliance);

    bool removeCabinet(std::size_t index);
    bool removeAppliance(std::size_t index);

    const std::vector<KitchenCabinet>&
    getCabinets() const;

    const std::vector<Appliance>&
    getAppliances() const;

    bool checkConditions() const;

    bool operator==(const KitchenPlan& other) const;
};

std::ostream& operator<<(std::ostream& out, const KitchenPlan& plan);
std::istream& operator>>(std::istream& in, KitchenPlan& plan);
