#include <iostream>
#include <cassert>
#include "KitchenCabinet.h"

#define RUN_TESTS

void Test(){
    std::cout << "running tests..." << std::endl;
    KitchenCabinet unknownCab;
    assert(unknownCab.getMaterial() == "unknown");
    assert(unknownCab.getSizeX() == 0.0);
    assert(unknownCab.getSizeY() == 0.0);
    assert(unknownCab.getSizeZ() == 0.0);
    assert(unknownCab.getPosX() == 0.0);
    assert(unknownCab.getPosY() == 0.0);
    assert(unknownCab.getPosZ() == 0.0);

    unknownCab.setSizeX(2.1);
    unknownCab.setSizeY(7.5);
    unknownCab.setSizeZ(5.1);
    unknownCab.setPos(1, 89, 1000);
    assert(unknownCab.getSizeX() == 2.1);
    assert(unknownCab.getSizeY() == 7.5);
    assert(unknownCab.getSizeZ() == 5.1);
    assert(unknownCab.getPosX() == 1);
    assert(unknownCab.getPosY() == 89);
    assert(unknownCab.getPosZ() == 1000);


    KitchenCabinet cab1("wood", 2.5, 3.5, 4.5, 5.5, 6.7, 7.9);
    assert(cab1.getMaterial() == "wood");
    assert(cab1.getSizeX() == 2.5);
    assert(cab1.getSizeY() == 3.5);
    assert(cab1.getSizeZ() == 4.5);
    assert(cab1.getPosX() == 5.5);
    assert(cab1.getPosY() == 6.7);
    assert(cab1.getPosZ() == 7.9);

    KitchenCabinet cab2(cab1);
    assert(cab2.getMaterial() == "wood");
    assert(cab2.getSizeX() == 2.5);
    assert(cab2.getSizeY() == 3.5);
    assert(cab2.getSizeZ() == 4.5);
    assert(cab2.getPosX() == 5.5);
    assert(cab2.getPosY() == 6.7);
    assert(cab2.getPosZ() == 7.9);

    cab1.setMaterial("metal");
    assert(cab1.getMaterial() == "metal");

    cab1.setSizeX(-2.3);
    assert(cab1.getSizeX() == 2.5);
    cab1.setSizeY(-2.3);
    assert(cab1.getSizeY() == 3.5);
    cab1.setSizeZ(-2.3);
    assert(cab1.getSizeZ() == 4.5);

    assert(cab1.intersection(cab2) == 1);

    cab1.setSizeX(4.0);
    cab1.setSizeY(3.0);
    cab1.setSizeZ(2.0);
    cab1.setPos(40, 50, 60);
    assert(cab1.getSizeX() == 4);
    assert(cab1.getSizeY() == 3);
    assert(cab1.getSizeZ() == 2);
    assert(cab1.getPosX() == 40);
    assert(cab1.getPosY() == 50);
    assert(cab1.getPosZ() == 60);

    assert(cab1.intersection(cab2) == 0);

    std::cout << "tests passed" << std::endl;
}
int main() {
#ifdef RUN_TESTS
    Test();
#else
    std::cout << "Main application is running without tests." << std::endl;
#endif
    return 0;
};