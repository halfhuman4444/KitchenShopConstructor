#include "Appliance.h"

#include <stdexcept>

Appliance::Appliance()
        : KitchenObject(),
          name("unknown"),
          turnedOn(false) {
}

Appliance::Appliance(
        const std::string& applianceName,
        double sx, double sy, double sz,
        double px, double py, double pz)
        : KitchenObject(sx, sy, sz, px, py, pz),
          name(applianceName),
          turnedOn(false) {

    if (name.empty()) {
        throw std::invalid_argument("wrong name");
    }
}

const std::string& Appliance::getName() const {
    return name;
}

void Appliance::setName(const std::string& applianceName) {
    if (applianceName.empty()) {
        throw std::invalid_argument("wrong name");
    }

    name = applianceName;
}

bool Appliance::isTurnedOn() const {
    return turnedOn;
}

void Appliance::turnOn() {
    turnedOn = true;
}

void Appliance::turnOff() {
    turnedOn = false;
}

std::string Appliance::getType() const {
    return "Appliance";
}