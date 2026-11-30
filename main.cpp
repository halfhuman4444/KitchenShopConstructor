
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Appliance.h"
#include "ConsoleInterface.h"
#include "KitchenCabinet.h"
#include "KitchenObject.h"
#include "Gui.h"
#include "KitchenPlan.h"
#include "PrefixTree.h"

#include <windows.h>
#include <psapi.h>

//#define RUN_TESTS

void printMemoryUsage() {
    PROCESS_MEMORY_COUNTERS memory;

    GetProcessMemoryInfo(
            GetCurrentProcess(), &memory, sizeof(memory));

    std::cout << "Memory usage: "
              << memory.WorkingSetSize / 1024
              << " KB" << std::endl;
}

bool containsText(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

void testComparisonAndStreams() {
    KitchenCabinet cabinet("wood", 2, 2, 2, 5, 5, 1);
    KitchenCabinet sameCabinet(cabinet);
    assert(cabinet == sameCabinet);

    const KitchenObject& baseA = cabinet;
    const KitchenObject& baseB = sameCabinet;
    assert(baseA == baseB);

    KitchenCabinet otherMaterial(cabinet);
    otherMaterial.setMaterial("metal");
    assert(!(cabinet == otherMaterial));

    KitchenCabinet otherSize(cabinet);
    otherSize.setSizeX(3);
    assert(!(cabinet == otherSize));

    KitchenCabinet otherPosition(cabinet);
    otherPosition.setPos(6, 5, 1);
    assert(!(cabinet == otherPosition));

    Appliance fridge("fridge", 1, 1, 2, 8, 8, 1);
    Appliance sameFridge(fridge);
    assert(fridge == sameFridge);

    Appliance otherName(fridge);
    otherName.setName("oven");
    assert(!(fridge == otherName));

    Appliance turnedOnFridge(fridge);
    turnedOnFridge.turnOn();
    assert(!(fridge == turnedOnFridge));

    KitchenPlan plan(10, 10, 3);
    plan.addCabinet(cabinet);
    plan.addAppliance(turnedOnFridge);

    KitchenPlan samePlan(plan);
    assert(plan == samePlan);

    KitchenPlan otherSizePlan(plan);
    assert(!(plan == KitchenPlan(11, 10, 3)));
    assert(!(plan == KitchenPlan(10, 10, 3)));

    KitchenPlan otherCabinetPlan(10, 10, 3);
    otherCabinetPlan.addCabinet(otherMaterial);
    otherCabinetPlan.addAppliance(turnedOnFridge);
    assert(!(plan == otherCabinetPlan));

    KitchenPlan otherAppliancePlan(10, 10, 3);
    otherAppliancePlan.addCabinet(cabinet);
    otherAppliancePlan.addAppliance(fridge);
    assert(!(plan == otherAppliancePlan));

    std::stringstream cabinetStream;
    cabinetStream << cabinet;
    KitchenCabinet loadedCabinet;
    cabinetStream >> loadedCabinet;
    assert(cabinetStream);
    assert(loadedCabinet == cabinet);

    std::stringstream applianceStream;
    applianceStream << turnedOnFridge;
    Appliance loadedAppliance;
    applianceStream >> loadedAppliance;
    assert(applianceStream);
    assert(loadedAppliance == turnedOnFridge);
    assert(loadedAppliance.isTurnedOn());

    std::stringstream planStream;
    planStream << plan;
    KitchenPlan loadedPlan;
    planStream >> loadedPlan;
    assert(planStream);
    assert(loadedPlan == plan);

    std::istringstream badCabinet("\"\" 2 2 2 1 1 1");
    KitchenCabinet tempCabinet;
    badCabinet >> tempCabinet;
    assert(badCabinet.fail());

    std::istringstream shortCabinet("\"wood\" 2");
    shortCabinet >> tempCabinet;
    assert(shortCabinet.fail());

    std::istringstream badAppliance("\"\" 1 1 1 1 1 1 0");
    Appliance tempAppliance;
    badAppliance >> tempAppliance;
    assert(badAppliance.fail());

    std::istringstream shortAppliance("\"fridge\" 1 1");
    shortAppliance >> tempAppliance;
    assert(shortAppliance.fail());

    KitchenPlan tempPlan;

    std::istringstream emptyPlanInput("10 10 3 0 0");
    emptyPlanInput >> tempPlan;
    assert(emptyPlanInput);
    assert(tempPlan.getCabinets().empty());

    std::istringstream wrongSizePlan("0 10 3 0 0");
    wrongSizePlan >> tempPlan;
    assert(wrongSizePlan.fail());

    std::istringstream shortPlan1("10 10 abc");
    shortPlan1 >> tempPlan;
    assert(shortPlan1.fail());

    std::istringstream shortPlan2("10 10 3 1");
    shortPlan2 >> tempPlan;
    assert(shortPlan2.fail());

    std::istringstream shortPlan3("10 10 3 0");
    shortPlan3 >> tempPlan;
    assert(shortPlan3.fail());

    std::istringstream shortPlan4("10 10 3 0 1");
    shortPlan4 >> tempPlan;
    assert(shortPlan4.fail());

    std::istringstream badCabinetInPlan("10 10 3 1 \"wood\" 0 2 2 1 1 1");
    badCabinetInPlan >> tempPlan;
    assert(badCabinetInPlan.fail());

    std::istringstream badApplianceInPlan("10 10 3 0 1 \"\" 1 1 1 1 1 1 0");
    badApplianceInPlan >> tempPlan;
    assert(badApplianceInPlan.fail());
}

void testPrefixTree() {
    PrefixTree<int> tree;
    assert(tree.size() == 0);
    assert(tree.keys().empty());

    assert(tree.add("kitchen", 1));
    assert(!tree.add("kitchen", 5));
    assert(tree.size() == 1);
    assert(tree["kitchen"] == 5);

    tree << std::make_pair(std::string("kitchen2"), 2)
         << std::make_pair(std::string("loft"), 3);
    assert(tree.size() == 3);
    assert(tree.keys().size() == 3);

    assert(tree.contains("kitchen"));
    assert(!tree.contains("kit"));
    assert(!tree.contains("nothing"));
    assert(!tree.contains(""));

    tree["loft"] = 30;
    assert(tree["loft"] == 30);

    const PrefixTree<int>& constTree = tree;
    assert(constTree["kitchen2"] == 2);

    bool thrown = false;
    try {
        tree.add("", 1);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    assert(thrown);

    thrown = false;
    try {
        tree["nothing"];
    } catch (const std::out_of_range&) {
        thrown = true;
    }
    assert(thrown);

    thrown = false;
    try {
        constTree["nothing"];
    } catch (const std::out_of_range&) {
        thrown = true;
    }
    assert(thrown);

    assert(tree.remove("kitchen"));
    assert(!tree.remove("kitchen"));
    assert(!tree.remove("nothing"));
    assert(!tree.contains("kitchen"));
    assert(tree.contains("kitchen2"));
    assert(tree.size() == 2);
    assert(tree.add("kitchen", 7));
    assert(tree.size() == 3);

    PrefixTree<int> copy(tree);
    assert(copy == tree);
    copy.add("new", 9);
    assert(!tree.contains("new"));
    assert(!(copy == tree));

    copy = tree;
    assert(copy == tree);
    PrefixTree<int>& sameCopy = copy;
    copy = sameCopy;
    assert(copy == tree);

    PrefixTree<int> otherValue(tree);
    otherValue["loft"] = 1;
    assert(!(otherValue == tree));

    PrefixTree<int> a;
    PrefixTree<int> b;
    a << std::make_pair(std::string("x"), 1)
      << std::make_pair(std::string("y"), 2)
      << std::make_pair(std::string("z"), 3);
    b << std::make_pair(std::string("y"), 2)
      << std::make_pair(std::string("z"), 99)
      << std::make_pair(std::string("w"), 4);

    PrefixTree<int> common = a && b;
    assert(common.size() == 1);
    assert(common["y"] == 2);
    assert((a && PrefixTree<int>()).size() == 0);

    tree.saveToFile("test_tree.txt");
    PrefixTree<int> fromFile;
    fromFile.loadFromFile("test_tree.txt");
    assert(fromFile == tree);

    thrown = false;
    try {
        fromFile.loadFromFile("no_such_file.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);

    std::ofstream wrongFile("test_wrong.txt");
    wrongFile << "a b c\n";
    wrongFile.close();

    thrown = false;
    try {
        fromFile.loadFromFile("test_wrong.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);
    assert(fromFile == tree);

    std::ofstream brokenKeyFile("test_broken.txt");
    brokenKeyFile << "\"abc\n";
    brokenKeyFile.close();

    thrown = false;
    try {
        fromFile.loadFromFile("test_broken.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);

    thrown = false;
    try {
        tree.saveToFile("no_such_folder/file.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);

    std::remove("test_tree.txt");
    std::remove("test_wrong.txt");
    std::remove("test_broken.txt");

    tree.clear();
    assert(tree.size() == 0);
    assert(!tree.contains("kitchen2"));

    KitchenPlan plan(10, 10, 3);
    plan.addCabinet(KitchenCabinet("wood", 2, 2, 2, 5, 5, 1));
    plan.addAppliance(Appliance("fridge", 1, 1, 2, 8, 8, 1));

    PrefixTree<KitchenPlan> shop;
    shop.add("loft", plan);
    shop.add("classic", KitchenPlan(5, 5, 3));
    shop.saveToFile("test_shop.txt");

    PrefixTree<KitchenPlan> loadedShop;
    loadedShop.loadFromFile("test_shop.txt");
    assert(loadedShop == shop);
    assert(loadedShop["loft"] == plan);
    std::remove("test_shop.txt");
}

void testShopInterface() {
    std::istringstream input1(
            "1\nloft 10 10 3\n"
            "2\nloft\n"
            "1\nwood\n2 2 2\n5 5 1\n"
            "4\n3\n5\n1\n0\n"
            "2\nnope\n"
            "4\n"
            "5\nloft\n5\nnope\n"
            "3\nloft\n3\nloft\n"
            "4\n0\n"
    );
    std::ostringstream output1;
    runShopInterface(input1, output1);
    std::string text1 = output1.str();

    assert(containsText(text1, "Kitchen added."));
    assert(containsText(text1, "Kitchen cabinet added."));
    assert(containsText(text1, "Kitchen conditions are satisfied"));
    assert(containsText(text1, "Kitchen cabinet removed."));
    assert(containsText(text1, "No such kitchen."));
    assert(containsText(text1, "Kitchens: 1"));
    assert(containsText(text1, "Exists."));
    assert(containsText(text1, "Not found."));
    assert(containsText(text1, "Kitchen removed."));
    assert(containsText(text1, "Kitchens: 0"));
    assert(containsText(text1, "Bye."));

    std::istringstream input2(
            "1\nloft 10 10 3\n"
            "2\nloft\n"
            "1\nwood\n-2 2 2\n5 5 1\n"
            "2\nfridge\n1 1 2\n8 8 1\n1\n"
            "3\n"
            "6\n7\n6\n1\n6\n"
            "5\n"
            "99\n0\n0\n"
    );
    std::ostringstream output2;
    runShopInterface(input2, output2);
    std::string text2 = output2.str();

    assert(containsText(text2, "invalid cabinet"));
    assert(containsText(text2, "Appliance added"));
    assert(containsText(text2, "State: ON"));
    assert(containsText(text2, "Invalid appliance number."));
    assert(containsText(text2, "Appliance removed."));
    assert(containsText(text2, "There are no appliances to remove."));
    assert(containsText(text2, "There are no kitchen cabinets to remove."));
    assert(containsText(text2, "Unknown command."));

    std::istringstream input3(
            "1\nloft 10 10 3\n"
            "1\nbad 0 5 5\n"
            "7\nshop_test.txt\n"
            "6\n4\n"
            "8\nshop_test.txt\n4\n"
            "9\nshop_test.txt\n"
            "8\nno_such_file.txt\n"
            "99\n0\n"
    );
    std::ostringstream output3;
    runShopInterface(input3, output3);
    std::string text3 = output3.str();
    std::remove("shop_test.txt");

    assert(containsText(text3, "wrong size(s)"));
    assert(containsText(text3, "cannot open file"));
    assert(containsText(text3, "Saved."));
    assert(containsText(text3, "All kitchens removed."));
    assert(containsText(text3, "Kitchens: 0"));
    assert(containsText(text3, "Loaded."));
    assert(containsText(text3, "Kitchens: 1"));
    assert(containsText(text3, "Common kitchens: 1"));
    assert(containsText(text3, "Unknown command."));

    const char* brokenInputs[] = {
            "x", "1\n", "1\nloft 10", "2\n", "3\n", "5\n",
            "7\n", "8\n", "9\n"
    };
    for (const char* brokenInput : brokenInputs) {
        std::istringstream input(brokenInput);
        std::ostringstream output;
        runShopInterface(input, output);
        assert(containsText(output.str(), "Kitchen shop"));
    }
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

    testComparisonAndStreams();
    testPrefixTree();
    testShopInterface();

    std::cout << "Tests passed." << std::endl;
}

int main(int argc, char* argv[]) {
#ifdef RUN_TESTS
    Test();
#else
    std::string mode = "console";
    if (argc > 1) {
        mode = argv[1];
    }

    if (mode == "gui") {
        runGui(argc, argv);
    } else if (mode == "kitchen") {
        runConsoleInterface(std::cin, std::cout);
    } else {
        runShopInterface(std::cin, std::cout);
    }
#endif

    printMemoryUsage();

    return 0;
}

//int main() {
//    KitchenCabinet* cabinet111;
//    std::cout<<"hello0";
//    try{
//        std::cout<<"hello1";
//        cabinet111 = new KitchenCabinet("", 2, 2, 2, -2, 2, 1);
//
//    }
//    catch(...)
//    {
//        std::cout<<"hello2";
//    }
//    std::cout<<"hello3";
//    std::cout<<"--"<<"--"<<cabinet111->getPosX();
//    std::cout<<"hello4";
//
//
//#ifdef RUN_TESTS
//    Test();
//#else
//    //runConsoleInterface(std::cin, std::cout);
//#endif
//
//    //printMemoryUsage();
//
//    return 0;
//}
