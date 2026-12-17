#pragma once

/**
 * @file
 * @brief Meniu ir išvedimas.
 */
#include "studentas.h"
#include <string> 
#include <utility>
#include <iostream>


/// @brief Išveda lentelės antraštę.
void printHeader(std::ostream& out = std::cout);
/// @brief Išveda vieno studento rezultatų eilutę.
void results(studentas s, std::ostream& out = std::cout);
/// @brief Paklausia, kurį failą skaityti.
/// @return Failo pavadinimas arba tuščia eilutė grįžtant.
std::string filechoice();
/// @brief Paklausia rikiavimo būdo ir skirstymo strategijos.
/// @return Pora: rikiavimas, strategija.
std::pair<int, int> rusiavimomenu();