#include "vetamigo/coelho.hpp"

#include <utility>

Coelho::Coelho(std::string nomeAnimal, std::string nomeTutor)
    : Animal(std::move(nomeAnimal), std::move(nomeTutor)) {}

std::string Coelho::especie() const { return "Coelho"; }

double Coelho::valorConsulta() const { return 70.0; }
