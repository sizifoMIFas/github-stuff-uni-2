/**
 * @file
 * @brief Klasių zmogus ir studentas unit testai (doctest).
 */
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <sstream>
#include <type_traits>

#include "../studentas.h"
#include "../skaiciavimai.h"
#include "../rikiavimas.h"
#include "../filtering.h"

TEST_CASE("galutinis balas pagal vidurki ir mediana") {
    studentas s("Jonas", "Jonaitis", {10, 2, 9}, 5);

    CHECK(s.rezvidurkis() == doctest::Approx(5.8)); // 0.4 * 7 + 0.6 * 5
    CHECK(s.rezmedian() == doctest::Approx(6.6));   // 0.4 * 9 + 0.6 * 5
}

TEST_CASE("mediana, kai pazymiu skaicius lyginis") {
    CHECK(mediancalc({10, 1, 9, 2}, 5) == doctest::Approx(5.2)); // 0.4 * 5.5 + 3
}

TEST_CASE("be namu darbu lieka tik egzaminas") {
    studentas s("Jonas", "Jonaitis", {}, 10);

    CHECK(s.rezvidurkis() == doctest::Approx(6.0));
    CHECK(s.rezmedian() == doctest::Approx(6.0));
}

TEST_CASE("zmogus yra abstrakti bazine klase") {
    CHECK(std::is_abstract_v<zmogus>);
    CHECK((std::is_base_of_v<zmogus, studentas>));
    CHECK(std::has_virtual_destructor_v<zmogus>);
}

TEST_CASE("kopijavimo konstruktorius nukopijuoja ir bazine dali") {
    studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    studentas b = a;

    CHECK(b.vardas() == "Jonas");
    CHECK(b.pavarde() == "Jonaitis");
    CHECK(b.rezvidurkis() == doctest::Approx(a.rezvidurkis()));
    CHECK(b.rezmedian() == doctest::Approx(a.rezmedian()));
}

TEST_CASE("priskyrimo operatorius, taip pat priskiriant sau") {
    studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    studentas c;
    c = a;
    CHECK(c.pavarde() == "Jonaitis");
    CHECK(c.rezvidurkis() == doctest::Approx(9.4));

    studentas& tas_pats = c;
    c = tas_pats;
    CHECK(c.vardas() == "Jonas");
    CHECK(c.rezvidurkis() == doctest::Approx(9.4));
}

TEST_CASE("destruktorius sumazina gyvu objektu skaiciu") {
    const int pries = studentas::gyvu_;
    {
        studentas a;
        studentas b = a;
        CHECK(studentas::gyvu_ == pries + 2);
    }
    CHECK(studentas::gyvu_ == pries);
}

TEST_CASE("operator>> praleidzia antraste ir paskutini skaiciu ima kaip egzamina") {
    std::istringstream in("Pavarde Vardas ND1 ND2 Egz.\nJonaitis Jonas 8 9 10\n");
    studentas s;

    CHECK(static_cast<bool>(in >> s));
    CHECK(s.pavarde() == "Jonaitis");
    CHECK(s.vardas() == "Jonas");
    CHECK(s.rezvidurkis() == doctest::Approx(9.4));
    CHECK_FALSE(static_cast<bool>(in >> s)); // daugiau studentu nera
}

TEST_CASE("operator<< isveda pavarde pries varda") {
    std::ostringstream out;
    out << studentas("Jonas", "Jonaitis", {8, 9}, 10);
    const std::string eilute = out.str();

    CHECK(eilute.find("Jonaitis") != std::string::npos);
    CHECK(eilute.find("Jonaitis") < eilute.find("Jonas "));
}

TEST_CASE("rikiavimas pagal pavarde ir galutini bala") {
    studentas a("Zigmas", "Antanaitis", {10}, 10);
    studentas b("Antanas", "Zigmaitis", {2}, 2);

    CHECK(pagalPavarde(a, b));
    CHECK(pagalVarda(b, a));
    CHECK(pagalGalutini(b, a));
}

TEST_CASE("visos trys skirstymo strategijos duoda tas pacias grupes") {
    konteineris visi;
    visi.push_back(studentas("A", "A", {10}, 10)); // 10.0
    visi.push_back(studentas("B", "B", {2}, 2));   // 2.0
    visi.push_back(studentas("C", "C", {5}, 5));   // 5.0, riba: islaike

    auto [nerdai, nelaimingi] = studentsplit(visi);
    CHECK(nerdai.size() == 2);
    CHECK(nelaimingi.size() == 1);

    konteineris antra = visi;
    CHECK(studentsplit2(antra).size() == 1);
    CHECK(antra.size() == 2);

    konteineris trecia = visi;
    CHECK(studentsplit3(trecia).size() == 1);
    CHECK(trecia.size() == 2);
}
