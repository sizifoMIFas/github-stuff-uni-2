#pragma once
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include "skaiciavimai.h"
#include <iostream>
#include <iomanip>
#include <sstream>

class studentas{

    private:
        std::string vardas_;
        std::string pavarde_;
        std::vector<int> ndpazymiai_;
        int egzrezultatas_;
        double rezvidurkis_;
        double rezmedian_;

    public:
    inline static int gyvu_ = 0;
        studentas(const std::string& vardas, const std::string& pavarde, const std::vector<int>& ndpazymiai, const int egzrezultatas)
        : vardas_(vardas), pavarde_(pavarde), ndpazymiai_(ndpazymiai), egzrezultatas_(egzrezultatas), rezvidurkis_(vidurkiscalc(ndpazymiai, egzrezultatas)), rezmedian_(mediancalc(ndpazymiai, egzrezultatas)) { ++gyvu_; }

        const std::string& vardas() const {return vardas_;}
        const std::string& pavarde() const {return pavarde_;}
        double rezvidurkis() const {return rezvidurkis_;}
        double rezmedian() const {return rezmedian_;}

        studentas() : egzrezultatas_(0), rezvidurkis_(0), rezmedian_(0) { ++gyvu_; }

        studentas(const studentas& copy)
            : vardas_(copy.vardas_), pavarde_(copy.pavarde_), ndpazymiai_(copy.ndpazymiai_), egzrezultatas_(copy.egzrezultatas_), rezvidurkis_(copy.rezvidurkis_), rezmedian_(copy.rezmedian_) { ++gyvu_; }

        studentas& operator=(const studentas& copy){
            if (this != &copy) {
                vardas_ = copy.vardas_;
                pavarde_ = copy.pavarde_;
                ndpazymiai_ = copy.ndpazymiai_;
                egzrezultatas_ = copy.egzrezultatas_;
                rezvidurkis_ = copy.rezvidurkis_;
                rezmedian_ = copy.rezmedian_;
            }
            return *this;

        }
        ~studentas() { --gyvu_; }

};

inline std::ostream& operator<<(std::ostream& out, const studentas& s){
    out << std::left
        << std::setw(20) << s.pavarde()
        << std::setw(20) << s.vardas()
        << std::setw(20) << s.rezvidurkis()
        << std::setw(20) << s.rezmedian() << std::endl;
    return out;
}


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
using konteineris = std::vector<studentas>;
#else
using konteineris = std::list<studentas>;
#endif // claude sugeneruota, kad galeciau atlikt greiciau benchmark'us

template <typename C, typename Cmp>
void rikiuoti(C& c, Cmp cmp){
    if constexpr (std::is_same_v<C, std::list<studentas>>){
        c.sort(cmp);
    } else {
        std::sort(c.begin(), c.end(), cmp);
    }
}