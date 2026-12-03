#pragma once

// CRTP: a classe derivada aparece como argumento de template da própria base.
// Cada instanciação (Cachorro, Gato, Coelho) é um TIPO diferente, logo tem os
// seus próprios contadores. Em C++17, "inline static" dispensa a definição
// fora da classe.
template <typename T>
class ContadorDeInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    // Verdadeiro quando todos os objetos deste tipo já foram destruídos
    [[nodiscard]] static bool fechou() noexcept { return vivos == 0; }

protected:
    // Protegidos e NÃO virtuais: esta base não existe para ser usada por
    // ponteiro, então não paga destrutor virtual (nem o ponteiro da vtable).
    ContadorDeInstancias() noexcept {
        ++vivos;
        ++criados;
    }

    // Copiar também é nascer
    ContadorDeInstancias(const ContadorDeInstancias&) noexcept {
        ++vivos;
        ++criados;
    }

    // Atribuir não cria nem destrói ninguém
    ContadorDeInstancias& operator=(const ContadorDeInstancias&) noexcept { return *this; }

    ~ContadorDeInstancias() noexcept { --vivos; }
};
