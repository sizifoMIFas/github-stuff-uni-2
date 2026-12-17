#pragma once

/**
 * @file
 * @brief Studentų palyginimo funkcijos.
 */
#include "studentas.h"

/// @brief Lygina pagal pavardę, tada vardą.
bool lyginti(const studentas& a, const studentas& b);
/// @brief Lygina pagal vardą, tada pavardę.
bool pagalVarda(const studentas& a, const studentas& b);
/// @brief Lygina pagal pavardę, tada vardą.
bool pagalPavarde(const studentas& a, const studentas& b);
/// @brief Lygina pagal galutinį balą (vidurkio), didėjančiai.
bool pagalGalutini(const studentas& a, const studentas& b);