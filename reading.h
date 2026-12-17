#pragma once

/**
 * @file
 * @brief Skaitymas iš failo.
 */
#include <string>
#include "studentas.h"


/// @brief Nuskaito studentus iš failo.
/// @param file Failo pavadinimas.
/// @return Studentų konteineris (tuščias, jei failo atidaryti nepavyko).
konteineris fileread(std::string file);