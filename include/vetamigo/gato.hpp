#pragma once

#include <string>

#include "vetamigo/animal.hpp"
#include "vetamigo/contador.hpp"

class Gato final : public Animal, public ContadorDeInstancias<Gato> {
public:
    Gato(std::string nomeAnimal, std::string nomeTutor);
    ~Gato() override = default;

    std::string especie() const override;
    double valorConsulta() const override;
};
