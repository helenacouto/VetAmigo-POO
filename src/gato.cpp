#include "vetamigo/gato.hpp"

#include <utility>

Gato::Gato(std::string nomeAnimal, std::string nomeTutor)
    : Animal(std::move(nomeAnimal), std::move(nomeTutor)) {}

std::string Gato::especie() const { return "Gato"; }

double Gato::valorConsulta() const { return 90.0; }
