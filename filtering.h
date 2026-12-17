#pragma once

/**
 * @file
 * @brief Skirstymas į dvi grupes.
 */
#include <string>
#include <vector>
#include <utility>
#include "studentas.h"

/// @brief 1 strategija: kopijuoja studentus į du naujus konteinerius.
/// @return Pora: išlaikę (>= 5) ir neišlaikę (< 5).
std::pair<konteineris, konteineris> studentsplit(const konteineris& visistudentai);
/// @brief 2 strategija: neišlaikę perkeliami į naują konteinerį ir ištrinami iš pradinio.
/// @return Neišlaikę studentai.
konteineris studentsplit2(konteineris& visistudentai);
/// @brief 3 strategija: std::stable_partition ir vienas erase.
/// @return Neišlaikę studentai.
konteineris studentsplit3(konteineris& visistudentai);
/// @brief Įrašo abi grupes į failus nerdai_* ir nelaimingi_*.
void gradedfiles(const konteineris& nerdai, const konteineris& nelaimingi, std::string pavadinimas);
/// @brief Suskirsto, surikiuoja ir įrašo studentus, išvesdamas kiekvieno žingsnio laiką.
void rusiavimoinfo(int rusiavimas, std::string paskutinisfailas, konteineris& visistudentai, int strategija);