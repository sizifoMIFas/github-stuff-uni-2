#pragma once

/**
 * @file
 * @brief Laiko matavimas.
 */
#include <chrono>

/// @brief Grąžina dabartinį laiko momentą.
std::chrono::high_resolution_clock::time_point clockstart();
/// @brief Grąžina sekundes, praėjusias nuo pradžios momento.
double clockend(std::chrono::high_resolution_clock::time_point start);