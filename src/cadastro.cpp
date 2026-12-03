#include "vetamigo/cadastro.hpp"

#include <array>
#include <cstddef>
#include <string>
#include <utility>

#include "vetamigo/cachorro.hpp"
#include "vetamigo/coelho.hpp"
#include "vetamigo/gato.hpp"

namespace {

bool emBranco(std::string_view texto) {
    return texto.find_first_not_of(" \t") == std::string_view::npos;
}

template <typename A>
std::unique_ptr<Animal> novo(std::string_view nome, std::string_view tutor) {
    return std::make_unique<A>(std::string(nome), std::string(tutor));
}

// Só aloca depois de saber que a espécie existe
std::unique_ptr<Animal> criar(std::string_view especie, std::string_view nome,
                              std::string_view tutor) {
    if (especie == "Cachorro") return novo<Cachorro>(nome, tutor);
    if (especie == "Gato") return novo<Gato>(nome, tutor);
    if (especie == "Coelho") return novo<Coelho>(nome, tutor);
    return nullptr;
}

}  // namespace

ResultadoCadastro interpretarPaciente(std::string_view linha) {
    // Toda a validação acontece ANTES de construir qualquer Animal.
    if (linha.empty()) {
        return MotivoRecusa::LinhaVazia;
    }

    std::array<std::string_view, 3> campos;
    std::size_t quantos = 0;
    std::size_t inicio = 0;
    while (true) {
        const std::size_t fim = linha.find(';', inicio);
        if (quantos == campos.size()) {
            return MotivoRecusa::NumeroDeCamposErrado;  // sobrou campo
        }
        campos[quantos++] = linha.substr(inicio, fim == std::string_view::npos
                                                     ? std::string_view::npos
                                                     : fim - inicio);
        if (fim == std::string_view::npos) {
            break;
        }
        inicio = fim + 1;
    }
    if (quantos != campos.size()) {
        return MotivoRecusa::NumeroDeCamposErrado;  // faltou campo
    }
    if (emBranco(campos[0]) || emBranco(campos[2])) {
        return MotivoRecusa::NomeOuTutorEmBranco;
    }

    std::unique_ptr<Animal> paciente = criar(campos[1], campos[0], campos[2]);
    if (!paciente) {
        return MotivoRecusa::EspecieDesconhecida;
    }
    return ResultadoCadastro{std::move(paciente)};
}

std::unique_ptr<Animal> exigirPaciente(std::string_view linha) {
    ResultadoCadastro resposta = interpretarPaciente(linha);
    if (const MotivoRecusa* motivo = std::get_if<MotivoRecusa>(&resposta)) {
        throw CadastroInvalido(*motivo, linha);
    }
    return std::move(std::get<std::unique_ptr<Animal>>(resposta));
}
