#pragma once
#include <string>
#include <iostream>

class zmogus{

    protected:
        std::string vardas_;
        std::string pavarde_;

    public:
        zmogus(const std::string& vardas, const std::string& pavarde)
        : vardas_(vardas), pavarde_(pavarde) {}

        zmogus() = default;

        const std::string& vardas() const {return vardas_;}
        const std::string& pavarde() const {return pavarde_;}

        virtual void spausdinti(std::ostream& out) const = 0;

        virtual ~zmogus() = default;


};