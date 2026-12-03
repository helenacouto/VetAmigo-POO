#pragma once

#include <string>

#include "vetamigo/animal.hpp"
#include "vetamigo/contador.hpp"

class Coelho final : public Animal, public ContadorDeInstancias<Coelho> {
public:
    Coelho(std::string nomeAnimal, std::string nomeTutor);
    ~Coelho() override = default;

    std::string especie() const override;
    double valorConsulta() const override;
};
