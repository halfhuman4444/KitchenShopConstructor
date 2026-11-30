#pragma once

#include <istream>
#include <ostream>
#include <string>

#include "KitchenObject.h"

class Appliance : public KitchenObject {
private:
    std::string name;
    bool turnedOn;

public:
    Appliance();

    Appliance(const std::string& applianceName,
              double sx, double sy, double sz,
              double px, double py, double pz);

    Appliance(const Appliance& other) = default;

    const std::string& getName() const;

    void setName(const std::string& applianceName);

    bool isTurnedOn() const;

    void turnOn();
    void turnOff();

    std::string getType() const override;

    bool operator==(const Appliance& other) const;
};

std::ostream& operator<<(std::ostream& out, const Appliance& appliance);
std::istream& operator>>(std::istream& in, Appliance& appliance);
