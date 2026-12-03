#include "vetamigo/cachorro.hpp"

#include <utility>

Cachorro::Cachorro(std::string nomeAnimal, std::string nomeTutor)
    : Animal(std::move(nomeAnimal), std::move(nomeTutor)) {}

std::string Cachorro::especie() const { return "Cachorro"; }

double Cachorro::valorConsulta() const { return 120.0; }

bool Cachorro::aplicarVacina(const std::string& vacina) {
    if (vacinas_.contem(vacina)) {
        return false;  // já aplicada
    }
    vacinas_.registrar(vacina);
    return true;
}

int Cachorro::totalVacinas() const { return static_cast<int>(vacinas_.tamanho()); }

const Historico<std::string>& Cachorro::vacinas() const { return vacinas_; }
