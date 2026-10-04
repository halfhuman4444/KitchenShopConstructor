#include "Appliance.h"

Appliance::Appliance()
    : KitchenObject(),
      name("unknown"),
      turnedOn(false) {
}

Appliance::Appliance(const std::string& applianceName,
                     double sx, double sy, double sz,
                     double px, double py, double pz)
    : KitchenObject(sx, sy, sz, px, py, pz),
      name(applianceName),
      turnedOn(false) {
}

std::string Appliance::getName() const {
    return name;
}

void Appliance::setName(const std::string& applianceName) {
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