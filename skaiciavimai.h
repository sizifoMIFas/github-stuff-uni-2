#pragma once

/**
 * @file
 * @brief Galutinio balo skaičiavimai.
 */
#include <vector>


/// @brief Galutinis balas: 0.4 * namų darbai + 0.6 * egzaminas.
double galutinis(double vidurkis_or_median, double egzas);
/// @brief Galutinis balas pagal namų darbų vidurkį (be pažymių namų darbai lygūs 0).
double vidurkiscalc(std::vector<int> ndvektorius, int examgrade);
/// @brief Galutinis balas pagal namų darbų medianą (be pažymių namų darbai lygūs 0).
double mediancalc(std::vector<int> ndvektorius, int examgrade);