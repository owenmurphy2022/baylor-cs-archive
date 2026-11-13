#include <iostream>
#include <fstream>

using namespace std;

int hash_string_1(const string &key, int tableSize) {
    return (key.size() * key.size() * 4) % tableSize;
}

int hash_string_2(const string &key, int tableSize) {
    return (key[0] + 27 * key[1] + 729 * key[2]) % tableSize;
}

int hash_string_3(const string &key, int tableSize) {
    int hashNum = 0;

    unsigned int len = 1315423911;
    unsigned int temp;
    unsigned int a = 9973;
    unsigned int b = 8231;


    for (int i = 0; i < key.length(); i++) {
        len ^= ((len << 5) + key[i] + (len >> 2));
    }

    len = (len & 0x7FFFFFFF) % tableSize;

    hashNum = len;

    return hashNum;
}

int main() {

    string line;
    ifstream file;
    string *table1, *table2, *table3, *table4, *table5, *table6;
    int index1, index2, index3, index4, index5, index6;
    int offset1, offset2, offset3, TS;
    unsigned long long int numLinProbes1, numQuadProbes1,
                           numLinProbes2, numQuadProbes2,
                           numLinProbes3,
                           numQuadProbes3;

    {
        /*TS = 1753;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;

            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 2039;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 1786;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;

            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 2039;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 2036;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;
    }

    {
        TS = 2039;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 2048;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 3067;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;


        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 3072;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;
            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 4093;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 4096;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 5119;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 5120;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 8191;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

            while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }

    {
        /*TS = 8192;
        table1 = new string[TS];
        table2 = new string[TS];
        table3 = new string[TS];
        table4 = new string[TS];
        table5 = new string[TS];
        table6 = new string[TS];
        numLinProbes1 = numQuadProbes1 = numLinProbes2 = numQuadProbes2
                = numLinProbes3 = numQuadProbes3 = 0;

        for (int i = 0; i < TS; i++) {
            table1[i].clear();
            table2[i].clear();
            table3[i].clear();
            table4[i].clear();
            table5[i].clear();
            table6[i].clear();
        }

        file.open("dictionary.txt");

        // Test hash_string_1
        while (file) {
            getline(file, line);
            index1 = hash_string_1(line, TS);
            index2 = hash_string_1(line, TS);
            index3 = hash_string_2(line, TS);
            index4 = hash_string_2(line, TS);
            index5 = hash_string_3(line, TS);
            index6 = hash_string_3(line, TS);
            numLinProbes1++;
            numLinProbes2++;
            numLinProbes3++;
            numQuadProbes1++;
            numQuadProbes2++;
            numQuadProbes3++;


            while (!table1[index1].empty()) {
                index1++;
                index1 = index1 % TS;
                numLinProbes1++;
            }
            table1[index1] = line;

            offset1 = 1;
            while (!table2[index2].empty()) {
                index2 += (offset1 * offset1);
                offset1++;
                index2 = index2 % TS;
                numQuadProbes1++;
            }
            table2[index2] = line;

            while (!table3[index3].empty()) {
                index3++;
                index3 = index3 % TS;
                numLinProbes2++;
            }
            table3[index3] = line;

            offset1 = 1;
            while (!table4[index4].empty()) {
                index4 += (offset1 * offset1);
                offset1++;
                index4 = index4 % TS;
                numQuadProbes2++;
            }
            table4[index4] = line;

         while (!table5[index5].empty()) {
                index5++;
                index5 = index5 % TS;
                numLinProbes3++;
            }
            table5[index5] = line;

            offset1 = 1;
            while (!table6[index6].empty()) {
                index6 += (offset1 * offset1);
                offset1++;
                index6 = index6 % TS;
                numQuadProbes3++;
            }
            table6[index6] = line;
        }

        file.close();

        cout << "NumLinProbes: " << numLinProbes1 << endl;
        cout << "NumQuadProbes: " << numQuadProbes1 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes2 << endl;
        cout << "NumQuadProbes: " << numQuadProbes2 << endl << endl;

        cout << "NumLinProbes: " << numLinProbes3 << endl;
        cout << "NumQuadProbes: " << numQuadProbes3 << endl;*/
    }


    /*
     * These hash function are all performing differently on the string.
     *
     * Hash_string1 is not doing anything particularly unique. Hash_string2 is
     * taking the sum of the ascii decimal values of first letter,
     * 2nd letter * 3^3, and 3rd letter * 3^6. This is better than the first
     * hash_string but can be improved. The last one is taking
     */
    return 0;
}
