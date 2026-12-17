#pragma once

/**
 * @file
 * @brief Klasė studentas ir jos operatoriai.
 */
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include "skaiciavimai.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include "zmogus.h"

/// @brief Studentas: žmogus su namų darbų pažymiais, egzaminu ir galutiniais balais.
/// 
/// Paveldi iš klasės zmogus ir laikosi trijų taisyklės.
class studentas : public zmogus{

    private:
        /// @brief Namų darbų pažymiai.
        std::vector<int> ndpazymiai_;
        /// @brief Egzamino pažymys.
        int egzrezultatas_;
        /// @brief Galutinis balas pagal namų darbų vidurkį.
        double rezvidurkis_;
        /// @brief Galutinis balas pagal namų darbų medianą.
        double rezmedian_;

    public:
    /// @brief Šiuo metu egzistuojančių studento objektų skaičius.
    inline static int gyvu_ = 0;
        /// @brief Sukuria studentą ir apskaičiuoja abu galutinius balus.
        /// @param vardas Vardas.
        /// @param pavarde Pavardė.
        /// @param ndpazymiai Namų darbų pažymiai.
        /// @param egzrezultatas Egzamino pažymys.
        // konstruktorius
        studentas(const std::string& vardas, const std::string& pavarde, const std::vector<int>& ndpazymiai, const int egzrezultatas)
        : zmogus(vardas, pavarde), ndpazymiai_(ndpazymiai), egzrezultatas_(egzrezultatas), rezvidurkis_(vidurkiscalc(ndpazymiai, egzrezultatas)), rezmedian_(mediancalc(ndpazymiai, egzrezultatas)) { ++gyvu_; }

        /// @brief Grąžina galutinį balą pagal vidurkį.
        double rezvidurkis() const {return rezvidurkis_;}
        /// @brief Grąžina galutinį balą pagal medianą.
        double rezmedian() const {return rezmedian_;}

        /// @brief Numatytasis konstruktorius: tuščias studentas su nuliniais balais.
        studentas() : zmogus(), egzrezultatas_(0), rezvidurkis_(0), rezmedian_(0) { ++gyvu_; }

        /// @brief Kopijavimo konstruktorius; kopijuoja ir bazinę dalį.
        /// @param copy Kopijuojamas studentas.
        studentas(const studentas& copy)
            : zmogus(copy), ndpazymiai_(copy.ndpazymiai_), egzrezultatas_(copy.egzrezultatas_), rezvidurkis_(copy.rezvidurkis_), rezmedian_(copy.rezmedian_) { ++gyvu_; }

        /// @brief Kopijavimo priskyrimo operatorius su apsauga nuo priskyrimo sau.
        /// @param copy Priskiriamas studentas.
        /// @return Nuoroda į šį objektą.
        studentas& operator=(const studentas& copy){
            if (this != &copy) {
                zmogus::operator=(copy);
                ndpazymiai_ = copy.ndpazymiai_;
                egzrezultatas_ = copy.egzrezultatas_;
                rezvidurkis_ = copy.rezvidurkis_;
                rezmedian_ = copy.rezmedian_;
            }
            return *this;

        }

        /// @brief Destruktorius; sumažina gyvų objektų skaitiklį.
        ~studentas() { --gyvu_; }

        /// @brief Išveda pavardę, vardą ir abu galutinius balus lygiuotais stulpeliais.
        /// @param out Išvesties srautas.
        void spausdinti(std::ostream& out) const override {
        out << std::left
        << std::setw(20) << pavarde()
        << std::setw(20) << vardas()
        << std::setw(20) << rezvidurkis()
        << std::setw(20) << rezmedian() << std::endl;
        }
        
};

/// @brief Išveda studentą į srautą (ekraną ar failą).
/// @param out Išvesties srautas.
/// @param s Išvedamas studentas.
/// @return Tas pats srautas.
inline std::ostream& operator<<(std::ostream& out, const studentas& s){
    s.spausdinti(out);
    return out;
}


/// @brief Nuskaito vieną studentą iš eilutės "Pavardė Vardas nd... egzaminas".
/// 
/// Eilutės be skaičių (antraštė, tuščios) praleidžiamos. Paskutinis skaičius yra egzaminas.
/// @param in Įvesties srautas.
/// @param s Studentas, į kurį įrašoma.
/// @return Tas pats srautas.
inline std::istream& operator>>(std::istream& in, studentas& s){

    std::string eilute;

    while (std::getline(in, eilute)){

        std::stringstream ss(eilute);
        std::string pavarde, vardas;
        ss >> pavarde >> vardas;

        std::vector<int> visiSkaiciai;
        int skaicius;

        while (ss >> skaicius) {
            visiSkaiciai.push_back(skaicius);
        }

        if (visiSkaiciai.empty()) continue;

        int egzrezultatas = visiSkaiciai.back();
        visiSkaiciai.pop_back();
        s = studentas(vardas, pavarde, visiSkaiciai, egzrezultatas);
        return in;

    }

    return in;

}

#ifdef USE_VECTOR
/// @brief Studentų konteineris: vector su -DUSE_VECTOR, kitaip list.
using konteineris = std::vector<studentas>;
#else
using konteineris = std::list<studentas>;
#endif // claude sugeneruota, kad galeciau atlikt greiciau benchmark'us

/// @brief Surikiuoja konteinerį: list::sort sąrašui, std::sort kitiems.
/// @param c Konteineris.
/// @param cmp Palyginimo funkcija.
template <typename C, typename Cmp>
void rikiuoti(C& c, Cmp cmp){
    if constexpr (std::is_same_v<C, std::list<studentas>>){
        c.sort(cmp);
    } else {
        std::sort(c.begin(), c.end(), cmp);
    }
}