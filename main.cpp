#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "Appliance.h"
#include "ConsoleInterface.h"
#include "KitchenCabinet.h"
#include "KitchenObject.h"

#define RUN_TESTS

void Test() {
    std::cout << "Running tests..." << std::endl;


    KitchenCabinet unknownCab;

    assert(unknownCab.getMaterial() == "unknown");
    assert(unknownCab.getSizeX() == 0.0);
    assert(unknownCab.getSizeY() == 0.0);
    assert(unknownCab.getSizeZ() == 0.0);
    assert(unknownCab.getPosX() == 0.0);
    assert(unknownCab.getPosY() == 0.0);
    assert(unknownCab.getPosZ() == 0.0);
    assert(unknownCab.getType() == "KitchenCabinet");

    unknownCab.setMaterial("wood");
    unknownCab.setSizeX(2.1);
    unknownCab.setSizeY(7.5);
    unknownCab.setSizeZ(5.1);
    unknownCab.setPos(1, 89, 1000);

    assert(unknownCab.getMaterial() == "wood");
    assert(unknownCab.getSizeX() == 2.1);
    assert(unknownCab.getSizeY() == 7.5);
    assert(unknownCab.getSizeZ() == 5.1);
    assert(unknownCab.getPosX() == 1);
    assert(unknownCab.getPosY() == 89);
    assert(unknownCab.getPosZ() == 1000);

    KitchenCabinet cab1(
        "wood", 2.5, 3.5, 4.5, 5.5, 6.7, 7.9
    );

    KitchenCabinet cab2(cab1);

    assert(cab2.getMaterial() == "wood");
    assert(cab2.getSizeX() == 2.5);
    assert(cab2.getSizeY() == 3.5);
    assert(cab2.getSizeZ() == 4.5);
    assert(cab2.getPosX() == 5.5);
    assert(cab2.getPosY() == 6.7);
    assert(cab2.getPosZ() == 7.9);

    cab1.setSizeX(-2.3);
    cab1.setSizeY(-2.3);
    cab1.setSizeZ(-2.3);

    assert(cab1.getSizeX() == 2.5);
    assert(cab1.getSizeY() == 3.5);
    assert(cab1.getSizeZ() == 4.5);

    assert(cab1.intersection(cab2));

    cab1.setPos(40, 50, 60);

    assert(!cab1.intersection(cab2));

    KitchenCabinet invalidCab(
        "metal", -5, -4, -3, 0, 0, 0
    );

    assert(invalidCab.getSizeX() == 0);
    assert(invalidCab.getSizeY() == 0);
    assert(invalidCab.getSizeZ() == 0);


    Appliance appliance;

    assert(appliance.getName() == "unknown");
    assert(appliance.getSizeX() == 0);
    assert(appliance.getSizeY() == 0);
    assert(appliance.getSizeZ() == 0);
    assert(appliance.getPosX() == 0);
    assert(appliance.getPosY() == 0);
    assert(appliance.getPosZ() == 0);
    assert(!appliance.isTurnedOn());
    assert(appliance.getType() == "Appliance");

    appliance.setName("fridge");
    appliance.setSizeX(1.0);
    appliance.setSizeY(0.8);
    appliance.setSizeZ(2.0);
    appliance.setPos(3, 4, 1);

    assert(appliance.getName() == "fridge");
    assert(appliance.getSizeX() == 1.0);
    assert(appliance.getSizeY() == 0.8);
    assert(appliance.getSizeZ() == 2.0);
    assert(appliance.getPosX() == 3);
    assert(appliance.getPosY() == 4);
    assert(appliance.getPosZ() == 1);

    appliance.turnOn();
    assert(appliance.isTurnedOn());

    appliance.turnOff();
    assert(!appliance.isTurnedOn());

    Appliance plita(
        "Plita", 0.6, 0.6, 0.5, 2, 3, 0.5
    );

    assert(plita.getName() == "Plita");
    assert(plita.getSizeX() == 0.6);
    assert(plita.getSizeY() == 0.6);
    assert(plita.getSizeZ() == 0.5);
    assert(plita.getPosX() == 2);
    assert(plita.getPosY() == 3);
    assert(plita.getPosZ() == 0.5);
    assert(!plita.isTurnedOn());

    Appliance plitaCopy(plita);

    assert(plitaCopy.getName() == "Plita");
    assert(plitaCopy.getSizeX() == 0.6);
    assert(plitaCopy.getSizeY() == 0.6);
    assert(plitaCopy.getSizeZ() == 0.5);
    assert(plitaCopy.getPosX() == 2);
    assert(plitaCopy.getPosY() == 3);
    assert(plitaCopy.getPosZ() == 0.5);
    assert(!plitaCopy.isTurnedOn());


    KitchenCabinet cabinet(
        "wood", 2, 2, 2, 0, 0, 0
    );

    Appliance fridge(
        "fridge", 1, 1, 2, 5, 0, 1
    );

    const KitchenObject& object1 = cabinet;
    const KitchenObject& object2 = fridge;

    assert(object1.getType() == "KitchenCabinet");
    assert(object2.getType() == "Appliance");


    std::istringstream cabinetInput(
        "1\n"
        "wood\n"
        "2 3 4\n"
        "5 6 7\n"
    );

    std::ostringstream cabinetOutput;

    runConsoleInterface(cabinetInput, cabinetOutput);

    std::string cabinetResult = cabinetOutput.str();

    assert(cabinetResult.find("Object type: KitchenCabinet")
           != std::string::npos);

    assert(cabinetResult.find("Material: wood")
           != std::string::npos);

    assert(cabinetResult.find("Size: 2 3 4")
           != std::string::npos);

    assert(cabinetResult.find("Position: 5 6 7")
           != std::string::npos);


    std::istringstream applianceInput(
        "2\n"
        "fridge\n"
        "1 2 3\n"
        "4 5 6\n"
        "1\n"
    );

    std::ostringstream applianceOutput;

    runConsoleInterface(applianceInput, applianceOutput);

    std::string applianceResult = applianceOutput.str();

    assert(applianceResult.find("Object type: Appliance")
           != std::string::npos);

    assert(applianceResult.find("Name: fridge")
           != std::string::npos);

    assert(applianceResult.find("State: ON")
           != std::string::npos);


    std::istringstream wrongInput("10\n");
    std::ostringstream wrongOutput;

    runConsoleInterface(wrongInput, wrongOutput);

    std::string wrongResult = wrongOutput.str();

    assert(wrongResult.find("Unknown command.")
           != std::string::npos);


    std::cout << "Tests passed." << std::endl;
}

int main() {
#ifdef RUN_TESTS
    Test();
#else
    runConsoleInterface(std::cin, std::cout);
#endif

    return 0;
}