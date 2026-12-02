#include <fstream>
#include <iostream>
#include <sstream>
#include "skaiciavimai.h"
#include "studentas.h"
#include "reading.h"

using namespace std;

konteineris fileread(std::string file){

    ifstream failas(file);
    konteineris sarasas;

    if (!failas.is_open()){
        cout << "nepavyko atidaryti failo. galbut uzmirsai sugeneruot failus." << endl;
        return sarasas;
    }

    studentas s;
    while (failas >> s){
        sarasas.push_back(s);
    }

    failas.close();
    return sarasas;

}