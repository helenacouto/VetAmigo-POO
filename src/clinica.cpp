#include "vetamigo/clinica.hpp"

#include <utility>

#include "vetamigo/erro.hpp"

Clinica::Clinica(std::string nomeClinica, std::size_t capacidadeMaxima)
    : nome_(std::move(nomeClinica)), capacidade_(capacidadeMaxima) {}

const std::string& Clinica::nome() const { return nome_; }
std::size_t Clinica::capacidade() const { return capacidade_; }

Clinica& Clinica::operator+=(std::unique_ptr<Animal> animal) {
    if (!animal) {
        return *this;
    }
    if (size() >= capacidade_) {
        throw ClinicaLotada(capacidade_);
    }
    push_back(std::move(animal));
    return *this;
}
