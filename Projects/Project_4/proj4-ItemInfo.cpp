/**
 * file: proj4-ItemInfo.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 4
 * due date: 02/10/2020
 *
 * date modified:  02/03/2020
 *    - file created
 *
 * file to implement each function prototype
 */

#include "proj4-ItemInfo.hpp"

/*
 * class ItemInfo member function implementation!!
 */

void ItemInfo::setItemId(const char *num) {

    this->itemId = *num - '0';
    num++;
    while (*num != '\0') {
        this->itemId *= 10;
        this->itemId += *num - '0';
        num++;
    }
}

void ItemInfo::setDescription(const char *cstr) {
    int i = 0;

    while (*cstr != '\0') {
        this->description[i] = *cstr++;
        i++;
    }
    this->description[i] = '\0';

}

void ItemInfo::setManCost(const char *num) {
    this->manCost = stuCstrToDbl(num);
}

void ItemInfo::setSellPrice(const char *num) {
    this->sellPrice = stuCstrToDbl(num);
}

int ItemInfo::getItemId() {
    return this->itemId;
}

const char * ItemInfo::getDescription() {
    return this->description;
}

double ItemInfo::getManCost() {
    return this->manCost;
}

double ItemInfo::getSellPrice() {
    return this->sellPrice;
}

void ItemInfo::toAmazonJSON(ostream &out) {
    out << "\t\t\t\"itemId\": " << getItemId();
    out << ",\n\t\t\t\"description\": " << "\"" << getDescription() << "\"";
    out << fixed << setprecision(2);
    out << ",\n\t\t\t\"manPrice\": " << getManCost();
    out << ",\n\t\t\t\"sellPrice\": " << getSellPrice() << endl;
}

void ItemInfo::displayItemInfo(ostream &out) {
    out << "itemId: " << this->itemId;
    out << "\ndescription: " << this->description;
    out << fixed << setprecision(2);
    out << "\nmanCost: " << this->manCost;
    out << "\nsellPrice: " << this->sellPrice;
    out << "\ncalculatedProfit: " << this->calcProfit() << endl;
}

double ItemInfo::calcProfit() {
    return this->sellPrice - this->manCost;
}

/*
 * Helper function implementation
 */

double stuCstrToDbl(const char *num) {
    double val = 0;
    while (*num != '.') {
        val *= 10;
        val += (*num - '0');
        num++;
    }
    num++;
    while (*num != '\0') {
        val *= 10;
        val += *num - '0';
        num++;
    }
    val /= 100;
    return val;
}

void stuDblToCstr(char *cstr, double num) {
    int index = 0, left = num;
    double right = num - left;
    right += 0.001;
    right *= 100;
    while (left > 0) {
        int i = left % 10;
        cstr[index] = i + '0';
        left /= 10;
        index++;
    }
    // Swapping variables
    for(int i = 0; i < index / 2; i++) {
        char temp = cstr[i];
        cstr[i] = cstr[index - i - 1];
        cstr[index - 1] = temp;
    }
    int rightInt = right;
    cstr[index++] = '.';
    cstr[index++] = (rightInt / 10) + '0';
    cstr[index++] = (rightInt % 10) + '0';
    cstr[index] = '\0';
}

ostream& printCString(ostream &out, const char *src) {
    out << src << endl;

    return out;
}

int stuCstrLen(const char *src) {
    int length = 0;

    while (src[length] != '\0') {
        length++;
    }
    return length;
}

void stuCstrCpy(char *dest, const char *src) {
    while (*src != '\0') {
        *dest++ = *src++;
    }
    *dest = '\0';
}
