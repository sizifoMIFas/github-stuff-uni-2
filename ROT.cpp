#include <iostream>
#include "studentas.h"
#include "ROT.h"

using namespace std;

void demonstracija(){

    // abstrakti klase: zmogaus objekto sukurti negalima.
    // Atkomentavus eilute, programa nebesikompiliuoja:
    // zmogus z("Jonas", "Jonaitis");
    // ```
    // ROT.cpp:11:12: error: variable type 'zmogus' is an abstract class
    // ./zmogus.h:20:22: note: unimplemented pure virtual method 'spausdinti' in 'zmogus'
    // ```

    cout << "" << endl;
    cout << "pradzioje: " << studentas::gyvu_ << endl;

    {
        studentas a("Jonas", "Jonaitis", {8, 9}, 10);
        studentas b = a;
        cout << b;
        studentas c;
        c = a;
        cout << c;
        cout << "bloko viduje: " << studentas::gyvu_ << endl;
    }

    cout << "po bloko: " << studentas::gyvu_ << endl;
    
    studentas t;
    cout << "" << endl;
    cout << "ivesk pavarde, varda, nd ir egz rezultata: ";
    cin >> t;
    cout << t;

}