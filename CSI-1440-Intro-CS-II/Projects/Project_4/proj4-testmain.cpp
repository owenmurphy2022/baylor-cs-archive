/**
 * file: proj4-testmain.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 4
 * due date: 02/10/2020
 *
 * date modified:  02/03/2020
 *    - file created
 *
 * This file is for the purpose of testing functions
 */

#include "proj4-ItemInfo.hpp"
#include <cstring>
#include <fstream>


int main() {

    cout << "Program Started\n\n";

    ItemInfo item1; // Tests the default
    cout << "Default constructor: (Tested display also)\n";
    item1.displayItemInfo(cout);
    cout << endl << endl;

    cout << "Test \"SetId\" to 255\"\n\n";
    item1.setItemId("255");
    cout << "Test \"getId\": " << item1.getItemId() << endl << endl;

    cout << "Test \"SetDescription\" to Beats Studio Pros\n\n";
    item1.setDescription("Beats Studio Pros");
    cout << "Test \"getDescriptionn\": " << item1.getDescription() << endl << endl;

    cout << "Test \"SetManCost\" to $300.99\n\n";
    item1.setManCost("300.99");
    cout << "Test \"getManCost\": " << item1.getManCost() << endl << endl;

    cout << "Test \"SetSellPrice\" to 859.99\n\n";
    item1.setSellPrice("859.99");
    cout << "Test \"getSellPrice\": " << item1.getSellPrice() << endl << endl;

    cout << "Test \"toAmazonJSON\"\n";
    item1.toAmazonJSON(cout);
    cout << endl;

    cout << "Test \"calculateProfit\": ";
    cout << "Proft for item 1: " << item1.calcProfit() << endl << endl;

    cout << "Test \"stuCstToDbl\" with 88.99: " << stuCstrToDbl("88.99") << "\n\n";

    cout << "Test \"stuDblToStr\", param is 99.32"
            ": ";
    char ch[90];
    double dbl = 99.32;
    stuDblToCstr(ch, dbl);
    cout << ch << endl << endl;

    cout << "Test \"printCString\" (\"Hello\"): ";
    printCString(cout, "Hello");
    cout << endl;

    cout << "Test \"stuCstrLen\" with \"Hello\": ";
    cout << stuCstrLen("Hello") << endl;

    cout << "Test \"strCpy\" with source as \"Helo World\": ";
    char source[] = "Hello World", dest [20];
    strcpy(dest, source);
    cout << dest << endl;

    return 0;
}


