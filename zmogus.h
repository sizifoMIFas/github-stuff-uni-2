#pragma once

/**
 * @file
 * @brief Abstrakti klasė zmogus.
 */
#include <string>
#include <iostream>

/// @brief Abstrakti bazinė klasė, aprašanti žmogų (vardą ir pavardę).
/// 
/// Tiesioginių objektų sukurti negalima, nes spausdinti() yra grynai virtuali.
class zmogus{

    protected:
        /// @brief Žmogaus vardas.
        std::string vardas_;
        /// @brief Žmogaus pavardė.
        std::string pavarde_;

    public:
        /// @brief Sukuria žmogų su vardu ir pavarde.
        /// @param vardas Vardas.
        /// @param pavarde Pavardė.
        zmogus(const std::string& vardas, const std::string& pavarde)
        : vardas_(vardas), pavarde_(pavarde) {}

        /// @brief Sukuria žmogų su tuščiu vardu ir pavarde.
        zmogus() = default;

        /// @brief Grąžina vardą.
        const std::string& vardas() const {return vardas_;}
        /// @brief Grąžina pavardę.
        const std::string& pavarde() const {return pavarde_;}

        /// @brief Išveda objekto duomenis į srautą; privalo realizuoti išvestinė klasė.
        /// @param out Išvesties srautas.
        virtual void spausdinti(std::ostream& out) const = 0;

        /// @brief Virtualus destruktorius, kad naikinant per bazinę rodyklę būtų sunaikinta visa išvestinė dalis.
        virtual ~zmogus() = default;


};