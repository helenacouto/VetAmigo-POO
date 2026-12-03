#pragma once

#include <iosfwd>
#include <string>

#include "vetamigo/historico.hpp"

class Animal {
public:
    Animal(std::string nomeAnimal, std::string nomeTutor);
    virtual ~Animal() = default;

    // Base polimorfica nao se copia por valor
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;

    const std::string& nome() const;
    const std::string& tutor() const;

    // Prontuário: cada pesagem (em kg) entra no histórico
    void registrarPeso(double kg);
    const Historico<double>& pesos() const;

    // Operacoes que cada especie responde a sua maneira
    virtual std::string especie() const = 0;
    virtual double valorConsulta() const = 0;

    // A moldura e da base; o conteudo vem das puras
    std::string ficha() const;

private:
    std::string nome_;
    std::string tutor_;
    Historico<double> pesos_;
};

std::ostream& operator<<(std::ostream& saida, const Animal& animal);
