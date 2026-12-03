#pragma once

#include <string>

#include "vetamigo/animal.hpp"
#include "vetamigo/contador.hpp"
#include "vetamigo/historico.hpp"
#include "vetamigo/vacinavel.hpp"

// E um Animal e cumpre o contrato Vacinavel (heranca multipla)
class Cachorro final : public Animal,
                       public Vacinavel,
                       public ContadorDeInstancias<Cachorro> {
public:
    Cachorro(std::string nomeAnimal, std::string nomeTutor);
    ~Cachorro() override = default;

    std::string especie() const override;
    double valorConsulta() const override;

    bool aplicarVacina(const std::string& vacina) override;
    int totalVacinas() const override;
    const Historico<std::string>& vacinas() const;

private:
    Historico<std::string> vacinas_;
};
