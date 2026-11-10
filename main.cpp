
#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Appliance.h"
#include "ConsoleInterface.h"
#include "KitchenCabinet.h"
#include "KitchenObject.h"
#include "KitchenPlan.h"

#include <windows.h>
#include <psapi.h>



void printMemoryUsage() {
    PROCESS_MEMORY_COUNTERS memory;

    GetProcessMemoryInfo(
            GetCurrentProcess(), &memory, sizeof(memory));

    std::cout << "Memory usage: "
              << memory.WorkingSetSize / 1024
              << " KB" << std::endl;
}

void Test() {
    std::cout << "Running tests..." << std::endl;

    constexpr double EPSILON = 1e-9;

    auto almostEqual = [EPSILON](double a, double b) {
        return std::abs(a - b) < EPSILON;
    };

    KitchenCabinet unknownCab;

    assert(unknownCab.getMaterial() == "unknown");
    assert(almostEqual(unknownCab.getSizeX(), 1.0));
    assert(almostEqual(unknownCab.getSizeY(), 1.0));
    assert(almostEqual(unknownCab.getSizeZ(), 1.0));
    assert(almostEqual(unknownCab.getPosX(), 0.0));
    assert(almostEqual(unknownCab.getPosY(), 0.0));
    assert(almostEqual(unknownCab.getPosZ(), 0.0));
    assert(unknownCab.getType() == "KitchenCabinet");

    unknownCab.setMaterial("wood");
    unknownCab.setSizeX(2.1);
    unknownCab.setSizeY(7.5);
    unknownCab.setSizeZ(5.1);
    unknownCab.setPos(1, 89, 1000);

    assert(unknownCab.getMaterial() == "wood");
    assert(almostEqual(unknownCab.getSizeX(), 2.1));
    assert(almostEqual(unknownCab.getSizeY(), 7.5));
    assert(almostEqual(unknownCab.getSizeZ(), 5.1));
    assert(almostEqual(unknownCab.getPosX(), 1));
    assert(almostEqual(unknownCab.getPosY(), 89));
    assert(almostEqual(unknownCab.getPosZ(), 1000));


    KitchenCabinet cab1("wood", 2.5, 3.5, 4.5, 5.5, 6.7, 7.9);
    KitchenCabinet cab2(cab1);

    assert(cab2.getMaterial() == "wood");
    assert(almostEqual(cab2.getSizeX(), 2.5));
    assert(almostEqual(cab2.getSizeY(), 3.5));
    assert(almostEqual(cab2.getSizeZ(), 4.5));
    assert(almostEqual(cab2.getPosX(), 5.5));
    assert(almostEqual(cab2.getPosY(), 6.7));
    assert(almostEqual(cab2.getPosZ(), 7.9));

    bool invalidSizeXThrown = false;
    bool invalidSizeYThrown = false;
    bool invalidSizeZThrown = false;

    try {
        cab1.setSizeX(-2.3);
    } catch (const std::invalid_argument&) {
        invalidSizeXThrown = true;
    }

    try {
        cab1.setSizeY(-2.3);
    } catch (const std::invalid_argument&) {
        invalidSizeYThrown = true;
    }

    try {
        cab1.setSizeZ(-2.3);
    } catch (const std::invalid_argument&) {
        invalidSizeZThrown = true;
    }

    assert(invalidSizeXThrown);
    assert(invalidSizeYThrown);
    assert(invalidSizeZThrown);

    assert(almostEqual(cab1.getSizeX(), 2.5));
    assert(almostEqual(cab1.getSizeY(), 3.5));
    assert(almostEqual(cab1.getSizeZ(), 4.5));


    assert(cab1.intersection(cab2));

    cab1.setPos(40, 50, 60);
    assert(!cab1.intersection(cab2));



    bool invalidCabThrown = false;

    try {
        KitchenCabinet invalidCab("metal", -5, -4, -3, 0, 0, 0);
    } catch (const std::invalid_argument&) {
        invalidCabThrown = true;
    }

    assert(invalidCabThrown);


    KitchenCabinet cabinetA("wood", 2, 2, 2, 0, 0, 0);
    KitchenCabinet cabinetB("metal", 2, 2, 2, 2, 0, 0);

    assert(!cabinetA.intersection(cabinetB));


    KitchenCabinet epsilonIntersectionCab1(
            "wood", 2, 2, 2, 0, 0, 0);

    KitchenCabinet epsilonIntersectionCab2(
            "wood", 2, 2, 2, 1.9999999995, 0, 0);

    assert(!epsilonIntersectionCab1.intersection(
            epsilonIntersectionCab2));

    KitchenCabinet closeIntersectionCab(
            "wood", 2, 2, 2, 1.999999998, 0, 0);

    assert(epsilonIntersectionCab1.intersection(
            closeIntersectionCab));


    Appliance appliance;

    assert(appliance.getName() == "unknown");
    assert(almostEqual(appliance.getSizeX(), 1.0));
    assert(almostEqual(appliance.getSizeY(), 1.0));
    assert(almostEqual(appliance.getSizeZ(), 1.0));
    assert(almostEqual(appliance.getPosX(), 0.0));
    assert(almostEqual(appliance.getPosY(), 0.0));
    assert(almostEqual(appliance.getPosZ(), 0.0));
    assert(!appliance.isTurnedOn());
    assert(appliance.getType() == "Appliance");


    appliance.setName("fridge");
    appliance.setSizeX(1.0);
    appliance.setSizeY(0.8);
    appliance.setSizeZ(2.0);
    appliance.setPos(3, 4, 1);

    assert(appliance.getName() == "fridge");
    assert(almostEqual(appliance.getSizeX(), 1.0));
    assert(almostEqual(appliance.getSizeY(), 0.8));
    assert(almostEqual(appliance.getSizeZ(), 2.0));
    assert(almostEqual(appliance.getPosX(), 3));
    assert(almostEqual(appliance.getPosY(), 4));
    assert(almostEqual(appliance.getPosZ(), 1));


    appliance.turnOn();
    assert(appliance.isTurnedOn());

    appliance.turnOff();
    assert(!appliance.isTurnedOn());


    Appliance plita("Plita", 0.6, 0.6, 0.5, 2, 3, 0.5);

    assert(plita.getName() == "Plita");
    assert(almostEqual(plita.getSizeX(), 0.6));
    assert(almostEqual(plita.getSizeY(), 0.6));
    assert(almostEqual(plita.getSizeZ(), 0.5));
    assert(almostEqual(plita.getPosX(), 2));
    assert(almostEqual(plita.getPosY(), 3));
    assert(almostEqual(plita.getPosZ(), 0.5));
    assert(!plita.isTurnedOn());


    Appliance plitaCopy(plita);

    assert(plitaCopy.getName() == "Plita");
    assert(almostEqual(plitaCopy.getSizeX(), 0.6));
    assert(almostEqual(plitaCopy.getSizeY(), 0.6));
    assert(almostEqual(plitaCopy.getSizeZ(), 0.5));
    assert(almostEqual(plitaCopy.getPosX(), 2));
    assert(almostEqual(plitaCopy.getPosY(), 3));
    assert(almostEqual(plitaCopy.getPosZ(), 0.5));
    assert(!plitaCopy.isTurnedOn());

    KitchenCabinet cabinet("wood", 2, 2, 2, 0, 0, 0);
    Appliance fridge("fridge", 1, 1, 2, 5, 0, 1);

    const KitchenObject& object1 = cabinet;
    const KitchenObject& object2 = fridge;

    assert(object1.getType() == "KitchenCabinet");
    assert(object2.getType() == "Appliance");


    KitchenCabinet testCabinet("wood", 2, 2, 2, 0, 0, 0);
    Appliance testAppliance("oven", 1, 1, 1, 0, 0, 0);

    assert(testCabinet.intersection(testAppliance));


    KitchenPlan emptyPlan;

    assert(almostEqual(emptyPlan.getSizeX(), 1.0));
    assert(almostEqual(emptyPlan.getSizeY(), 1.0));
    assert(almostEqual(emptyPlan.getSizeZ(), 1.0));
    assert(emptyPlan.checkConditions());


    bool invalidPlanThrown = false;

    try {
        KitchenPlan invalidPlan(-1, 5, 3);
    } catch (const std::invalid_argument&) {
        invalidPlanThrown = true;
    }

    assert(invalidPlanThrown);


    KitchenPlan plan(10, 10, 3);

    assert(almostEqual(plan.getSizeX(), 10));
    assert(almostEqual(plan.getSizeY(), 10));
    assert(almostEqual(plan.getSizeZ(), 3));
    assert(plan.checkConditions());


    KitchenPlan planCopy(plan);

    assert(almostEqual(planCopy.getSizeX(), 10));
    assert(almostEqual(planCopy.getSizeY(), 10));
    assert(almostEqual(planCopy.getSizeZ(), 3));
    assert(planCopy.getCabinets().empty());
    assert(planCopy.getAppliances().empty());
    assert(planCopy.checkConditions());


    KitchenCabinet cabinet1("wood", 2, 2, 2, 2, 2, 1);
    KitchenCabinet cabinet2("wood", 2, 2, 2, 6, 2, 1);

    plan.addCabinet(cabinet1);
    plan.addCabinet(cabinet2);

    assert(plan.getCabinets().size() == 2);
    assert(plan.checkConditions());


    KitchenPlan copiedFilledPlan(plan);

    assert(copiedFilledPlan.getCabinets().size() == 2);
    assert(copiedFilledPlan.getAppliances().empty());
    assert(copiedFilledPlan.checkConditions());


    Appliance appliance1("fridge", 1, 1, 2, 8, 8, 1);

    plan.addAppliance(appliance1);

    assert(plan.getAppliances().size() == 1);
    assert(plan.checkConditions());


    KitchenPlan differentMaterialsPlan(10, 10, 3);

    differentMaterialsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    differentMaterialsPlan.addCabinet(
            KitchenCabinet("metal", 2, 2, 2, 5, 2, 1)
    );

    assert(!differentMaterialsPlan.checkConditions());


    KitchenPlan distantMaterialsPlan(10, 10, 3);

    distantMaterialsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    distantMaterialsPlan.addCabinet(
            KitchenCabinet("metal", 2, 2, 2, 6, 2, 1)
    );

    assert(distantMaterialsPlan.checkConditions());


    KitchenPlan epsilonMaterialsPlan(10, 10, 3);

    epsilonMaterialsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    epsilonMaterialsPlan.addCabinet(
            KitchenCabinet("metal", 2, 2, 2, 5.9999999995, 2, 1)
    );

    assert(epsilonMaterialsPlan.checkConditions());

    KitchenPlan tooCloseMaterialsPlan(10, 10, 3);

    tooCloseMaterialsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    tooCloseMaterialsPlan.addCabinet(
            KitchenCabinet("metal", 2, 2, 2, 5.999999998, 2, 1)
    );

    assert(!tooCloseMaterialsPlan.checkConditions());


    KitchenPlan intersectingCabinetsPlan(10, 10, 3);

    intersectingCabinetsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    intersectingCabinetsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 3, 2, 1)
    );

    assert(!intersectingCabinetsPlan.checkConditions());


    KitchenPlan outOfBoundsAppliancePlan(10, 10, 3);

    outOfBoundsAppliancePlan.addAppliance(
            Appliance("fridge", 1, 1, 1, 10.5, 5, 0.5)
    );

    assert(!outOfBoundsAppliancePlan.checkConditions());


    KitchenPlan floatingAppliancePlan(10, 10, 3);

    floatingAppliancePlan.addAppliance(
            Appliance("fridge", 1, 1, 2, 5, 5, 2)
    );

    assert(!floatingAppliancePlan.checkConditions());


    KitchenPlan intersectingAppliancesPlan(10, 10, 3);

    intersectingAppliancesPlan.addAppliance(
            Appliance("fridge", 2, 2, 2, 2, 2, 1)
    );

    intersectingAppliancesPlan.addAppliance(
            Appliance("oven", 2, 2, 2, 3, 2, 1)
    );

    assert(!intersectingAppliancesPlan.checkConditions());


    KitchenPlan intersectingObjectsPlan(10, 10, 3);

    intersectingObjectsPlan.addCabinet(
            KitchenCabinet("wood", 2, 2, 2, 2, 2, 1)
    );

    intersectingObjectsPlan.addAppliance(
            Appliance("oven", 1, 1, 2, 2, 2, 1)
    );

    assert(!intersectingObjectsPlan.checkConditions());


    std::istringstream emptyKitchenInput(
            "10 10 3\n"
            "3\n"
            "0\n"
    );

    std::ostringstream emptyKitchenOutput;

    runConsoleInterface(emptyKitchenInput, emptyKitchenOutput);

    const std::string emptyKitchenResult = emptyKitchenOutput.str();

    assert(emptyKitchenResult.find("Kitchen planner") != std::string::npos);
    assert(emptyKitchenResult.find("Kitchen cabinets: 0") != std::string::npos);
    assert(emptyKitchenResult.find("Appliances: 0") != std::string::npos);
    assert(emptyKitchenResult.find("The kitchen is empty") != std::string::npos);
    assert(emptyKitchenResult.find("Exiting kitchen planner.") != std::string::npos);


    std::istringstream cabinetInterfaceInput(
            "10 10 3\n"
            "1\n"
            "wood\n"
            "2 2 2\n"
            "2 2 1\n"
            "3\n"
            "0\n"
    );

    std::ostringstream cabinetInterfaceOutput;

    runConsoleInterface(cabinetInterfaceInput, cabinetInterfaceOutput);

    const std::string cabinetInterfaceResult = cabinetInterfaceOutput.str();

    assert(cabinetInterfaceResult.find("Kitchen cabinet added.") != std::string::npos);
    assert(cabinetInterfaceResult.find("Kitchen cabinets: 1") != std::string::npos);
    assert(cabinetInterfaceResult.find("Material: wood") != std::string::npos);
    assert(cabinetInterfaceResult.find("Size: 2 2 2") != std::string::npos);
    assert(cabinetInterfaceResult.find("Position: 2 2 1") != std::string::npos);


    std::istringstream applianceInterfaceInput(
            "10 10 3\n"
            "2\n"
            "fridge\n"
            "1 1 2\n"
            "5 5 1\n"
            "1\n"
            "2\n"
            "oven\n"
            "1 1 1\n"
            "8 8 0.5\n"
            "0\n"
            "3\n"
            "0\n"
    );

    std::ostringstream applianceInterfaceOutput;

    runConsoleInterface(applianceInterfaceInput, applianceInterfaceOutput);

    const std::string applianceInterfaceResult = applianceInterfaceOutput.str();

    assert(applianceInterfaceResult.find("Appliance added") != std::string::npos);
    assert(applianceInterfaceResult.find("Appliances: 2") != std::string::npos);
    assert(applianceInterfaceResult.find("Name: fridge") != std::string::npos);
    assert(applianceInterfaceResult.find("Name: oven") != std::string::npos);
    assert(applianceInterfaceResult.find("State: ON") != std::string::npos);
    assert(applianceInterfaceResult.find("State: OFF") != std::string::npos);


    std::istringstream validConditionsInput(
            "10 10 3\n"
            "1\n"
            "wood\n"
            "2 2 2\n"
            "2 2 1\n"
            "4\n"
            "0\n"
    );

    std::ostringstream validConditionsOutput;

    runConsoleInterface(validConditionsInput, validConditionsOutput);

    assert(validConditionsOutput.str().find(
            "Kitchen conditions are satisfied"
    ) != std::string::npos);


    std::istringstream invalidConditionsInput(
            "10 10 3\n"
            "2\n"
            "fridge\n"
            "1 1 2\n"
            "5 5 2\n"
            "0\n"
            "4\n"
            "0\n"
    );

    std::ostringstream invalidConditionsOutput;

    runConsoleInterface(invalidConditionsInput, invalidConditionsOutput);

    assert(invalidConditionsOutput.str().find(
            "Kitchen conditions are not satisfied"
    ) != std::string::npos);

    std::istringstream unknownCommandInput(
            "10 10 3\n"
            "99\n"
            "0\n"
    );

    std::ostringstream unknownCommandOutput;

    runConsoleInterface(unknownCommandInput, unknownCommandOutput);

    assert(unknownCommandOutput.str().find(
            "Unknown command."
    ) != std::string::npos);

    std::cout << "Tests passed." << std::endl;
}

int main() {
    KitchenCabinet* cabinet111;
    std::cout<<"hello0";
    try{
        std::cout<<"hello1";
        cabinet111 = new KitchenCabinet("", 2, 2, 2, -2, 2, 1);

    }
    catch(...)
    {
        std::cout<<"hello2";
    }
    std::cout<<"hello3";
    std::cout<<"--"<<"--"<<cabinet111->getPosX();
    std::cout<<"hello4";


#ifdef RUN_TESTS
    Test();
#else
    //runConsoleInterface(std::cin, std::cout);
#endif

    //printMemoryUsage();

    return 0;
}
