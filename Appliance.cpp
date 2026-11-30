#include "Appliance.h"

#include <iomanip>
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
bool Appliance::operator==(const Appliance& other) const {
    return KitchenObject::operator==(other) &&
           name == other.name &&
           turnedOn == other.turnedOn;
}

std::ostream& operator<<(std::ostream& out, const Appliance& appliance) {
    out << std::quoted(appliance.getName()) << ' '
        << appliance.getSizeX() << ' ' << appliance.getSizeY() << ' '
        << appliance.getSizeZ() << ' '
        << appliance.getPosX() << ' ' << appliance.getPosY() << ' '
        << appliance.getPosZ() << ' '
        << (appliance.isTurnedOn() ? 1 : 0);
    return out;
}

std::istream& operator>>(std::istream& in, Appliance& appliance) {
    std::string name;
    double sx, sy, sz, px, py, pz;
    int turnedOn;

    if (!(in >> std::quoted(name) >> sx >> sy >> sz
             >> px >> py >> pz >> turnedOn)) {
        return in;
    }

    try {
        Appliance result(name, sx, sy, sz, px, py, pz);
        if (turnedOn == 1) {
            result.turnOn();
        }
        appliance = result;
    } catch (const std::invalid_argument&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}
