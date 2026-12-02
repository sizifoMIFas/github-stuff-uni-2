#include <iostream>
#include <random>
#include <iomanip>
#include <fstream>
#include "studentas.h"
#include "clock.h"
#include "skaiciavimai.h"
#include "rikiavimas.h"
#include "menu.h"
#include "grades.h"
#include "generators.h"
#include "reading.h"
#include "filtering.h"
using namespace std;


void demonstracija(){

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
    cout << "ivesk pavarde, varda, nd ir egz rezultata: ";
    cin >> t;
    cout << t;

}


int main(){

    demonstracija();
    srand(time(0));
    cout << fixed << setprecision(5);
    konteineris visistudentai;
    string vardas;
    string pavarde;
    string aware;
    random_device rd;
    int egzrezultatas;
    int pasirinkimas = 0;
    string paskutinisfailas;

    while (pasirinkimas != 6){

        cout << "\n1. vardo, pavardes ivedimas" << endl;
        cout << "2. rezultatai" << endl;
        cout << "3. skaitymas is failo" << endl;
        cout << "4. failu generavimas" << endl;
        cout << "5. isvalyti sarasa" << endl;
        cout << "6. isejimas is programos" << endl;
        cout << "pasirinkimas: ";
        cin >> pasirinkimas;
        cin.ignore();

        if (pasirinkimas == 1){

            cout << "" << endl;
            cout << "ivesk savo varda:" << endl;
            cin >> vardas;
            cout << "ivesk savo pavarde:" << endl;
            cin >> pavarde;
            cin.ignore();
            cout << "ar zinai savo nd ir egzo rezultatus? jei ne, galima atsitiktinai sugeneruot (Y/N)" << endl;
            cin >> aware;
            cin.ignore();

            vector<int> ndpazymiai;

            if (aware == "Y") {
                ndpazymiai = ndloop();
                cout << "kiek gavai is egzamino?:" << endl;
                cin >> egzrezultatas;
            } else {
                ndpazymiai = randomgrades();
                egzrezultatas = 1 + (rd() % 10);
            }

            visistudentai.push_back(studentas(vardas, pavarde, ndpazymiai, egzrezultatas));
            results(visistudentai.back());
            cout << "saugojimo adresas atmintyje: " << &visistudentai.back() << endl;
        }

        else if (pasirinkimas == 2){

            string choice;

            rikiuoti(visistudentai, lyginti);
            ofstream output("rezultatai.txt");
            printHeader(output);
            for (const auto& s : visistudentai) {
                results(s, output);
            }
            output.close();
            cout << "" << endl;
            cout << "rezultatai irasyti i rezultatai.txt" << endl;
            

            while (choice != "Y" && choice != "N"){
                cout << "" << endl;
                cout << "ar suskirstyti mokinius pagal rezultatus (0-5; 5-10)? (Y/N)" << endl;
                cout << "(bus sugeneruoti du failai)" << endl;
                cout << "pasirinkimas:" << endl;
                cin >> choice;
            
                if (choice == "Y"){
                auto [rusiavimas, strategija] = rusiavimomenu();
                rusiavimoinfo(rusiavimas, paskutinisfailas, visistudentai, strategija);
                }

                else if (choice != "N"){               
                    cout << "error" << endl;
                }
            }
            visistudentai.clear();
        }

        else if (pasirinkimas == 3){

            string file = filechoice();
            paskutinisfailas = file;
            
            auto t = clockstart();
            konteineris failoStudentai = fileread(file);
            cout << "" << endl;
            cout << "failas nuskaitytas per: " << clockend(t) << " sekundes" << endl;
            for (auto s : failoStudentai) {
                visistudentai.push_back(s);
            }
        }

        else if (pasirinkimas == 4){

            cout << "" << endl;
            cout << "generuojami failai..." << endl;
            auto t = clockstart();
            filegenerator();
            cout << "failai sugeneruoti per: " << clockend(t) << " sekundes" << endl;
        }

        else if (pasirinkimas == 5){
            visistudentai.clear();
            cout << "sarasas isvalytas" << endl;
        }

        else if (pasirinkimas != 6){
            cout << "" << endl;
            cout << "error! bandyk vel" << endl;
        }
    }

    return 0;

}

