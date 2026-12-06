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
#include "ROT.h"
using namespace std;


int main(){

    // studentas a0("Adomas", "Ramanauskas", {8, 9, 10}, 9);
    // a0.~studentas();
    // cout << a0 << endl;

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

    while (pasirinkimas != 7){

        cout << "\n1. Vardo, pavardes ivedimas" << endl;
        cout << "2. Rezultatai" << endl;
        cout << "3. Skaitymas is failo" << endl;
        cout << "4. Failu generavimas" << endl;
        cout << "5. Isvalyti sarasa" << endl;
        cout << "6. Rule of three demonstracija" << endl;
        cout << "7. Isejimas is programos" << endl;
        cout << "Pasirinkimas: ";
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
            cout << visistudentai.back();
            cout << "saugojimo adresas atmintyje: " << &visistudentai.back() << endl;
        }

        else if (pasirinkimas == 2){

            string choice;

            rikiuoti(visistudentai, lyginti);
            ofstream output("rezultatai.txt");
            printHeader(output);
            for (const auto& s : visistudentai) {
                output << s;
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

        else if (pasirinkimas == 6){
            demonstracija();
        }

        else if (pasirinkimas != 7){
            cout << "" << endl;
            cout << "error! bandyk vel" << endl;
        }
    }

    return 0;

}

