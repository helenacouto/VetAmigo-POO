#include "vetamigo/erro.hpp"

std::string_view descrever(MotivoRecusa motivo) noexcept {
    switch (motivo) {
        case MotivoRecusa::LinhaVazia:
            return "linha vazia";
        case MotivoRecusa::NumeroDeCamposErrado:
            return "numero de campos errado (esperado nome;especie;tutor)";
        case MotivoRecusa::NomeOuTutorEmBranco:
            return "nome ou tutor em branco";
        case MotivoRecusa::EspecieDesconhecida:
            return "especie desconhecida";
    }
    return "motivo desconhecido";
}

namespace {

// A mensagem é montada aqui e entregue à base: a exceção não guarda nenhuma
// std::string própria (copiá-la durante o desenrolar da pilha poderia lançar).
std::string montarMensagem(MotivoRecusa motivo, std::string_view linha) {
    std::string texto = "cadastro invalido (";
    texto += descrever(motivo);
    texto += "): \"";
    texto += linha;
    texto += '"';
    return texto;
}

}  // namespace

CadastroInvalido::CadastroInvalido(MotivoRecusa motivoDaRecusa, std::string_view linha)
    : ErroVetAmigo(montarMensagem(motivoDaRecusa, linha)), motivo_(motivoDaRecusa) {}

ClinicaLotada::ClinicaLotada(std::size_t capacidadeMaxima)
    : ErroVetAmigo("clinica lotada: capacidade de " + std::to_string(capacidadeMaxima) +
                   " paciente(s) ja preenchida"),
      capacidade_(capacidadeMaxima) {}
