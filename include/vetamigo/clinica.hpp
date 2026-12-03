#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "vetamigo/animal.hpp"

// A clinica e feita com um vector, nao e um vector (heranca privada)
class Clinica : private std::vector<std::unique_ptr<Animal>> {
    using Base = std::vector<std::unique_ptr<Animal>>;

public:
    // So o que faz sentido para a clinica fica visivel
    using Base::begin;
    using Base::end;
    using Base::empty;
    using Base::size;

    explicit Clinica(std::string nomeClinica, std::size_t capacidadeMaxima = 10);

    const std::string& nome() const;
    std::size_t capacidade() const;

    // Unica porta de entrada: cadastrar um paciente
    Clinica& operator+=(std::unique_ptr<Animal> animal);

private:
    std::string nome_;
    std::size_t capacidade_;
};
