#include "KitchenCabinet.h"

#include <iomanip>
#include <stdexcept>

KitchenCabinet::KitchenCabinet()
        : KitchenObject(),
          material("unknown") {
}

KitchenCabinet::KitchenCabinet(
        const std::string& mat,
        double sx, double sy, double sz,
        double px, double py, double pz)
        : KitchenObject(sx, sy, sz, px, py, pz),
          material(mat) {

    if (material.empty()) {
        throw std::invalid_argument("wromg material");
    }
}

const std::string& KitchenCabinet::getMaterial() const {
    return material;
}

void KitchenCabinet::setMaterial(const std::string& mat) {
    if (mat.empty()) {
        throw std::invalid_argument("wrong material");
    }
    material = mat;
}

std::string KitchenCabinet::getType() const {
    return "KitchenCabinet";
}
bool KitchenCabinet::operator==(const KitchenCabinet& other) const {
    return KitchenObject::operator==(other) &&
           material == other.material;
}

std::ostream& operator<<(std::ostream& out, const KitchenCabinet& cabinet) {
    out << std::quoted(cabinet.getMaterial()) << ' '
        << cabinet.getSizeX() << ' ' << cabinet.getSizeY() << ' '
        << cabinet.getSizeZ() << ' '
        << cabinet.getPosX() << ' ' << cabinet.getPosY() << ' '
        << cabinet.getPosZ();
    return out;
}

std::istream& operator>>(std::istream& in, KitchenCabinet& cabinet) {
    std::string material;
    double sx, sy, sz, px, py, pz;

    if (!(in >> std::quoted(material) >> sx >> sy >> sz >> px >> py >> pz)) {
        return in;
    }

    try {
        cabinet = KitchenCabinet(material, sx, sy, sz, px, py, pz);
    } catch (const std::invalid_argument&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}
