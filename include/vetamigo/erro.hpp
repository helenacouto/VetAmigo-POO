#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

// Por que uma linha do caderninho foi recusada
enum class MotivoRecusa {
    LinhaVazia,
    NumeroDeCamposErrado,
    NomeOuTutorEmBranco,
    EspecieDesconhecida
};

// Literais, sem alocar. O switch cobre todos os valores: se um motivo novo
// aparecer sem tratamento, o compilador avisa.
[[nodiscard]] std::string_view descrever(MotivoRecusa motivo) noexcept;

// Raiz do projeto. Deriva de runtime_error, que já guarda a mensagem e
// resolve o what().
class ErroVetAmigo : public std::runtime_error {
public:
    explicit ErroVetAmigo(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

// Folha de CONTEUDO: a linha existe, mas não serve.
class CadastroInvalido final : public ErroVetAmigo {
public:
    CadastroInvalido(MotivoRecusa motivoDaRecusa, std::string_view linha);

    [[nodiscard]] MotivoRecusa motivo() const noexcept { return motivo_; }

private:
    MotivoRecusa motivo_;  // dado estruturado, pequeno e seguro de copiar
};

// Folha de INDISPONIBILIDADE: o paciente está certo, é a clínica que não
// tem vaga.
class ClinicaLotada final : public ErroVetAmigo {
public:
    explicit ClinicaLotada(std::size_t capacidadeMaxima);

    [[nodiscard]] std::size_t capacidade() const noexcept { return capacidade_; }

private:
    std::size_t capacidade_;
};
