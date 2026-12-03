#pragma once

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// Registros de um mesmo tipo, na ordem em que aconteceram (pesos, vacinas...).
// A definição inteira fica aqui: quem instancia precisa enxergá-la.
template <typename T>
class Historico {
    static_assert(!std::is_pointer_v<T>,
                  "Historico<T>: um registro do prontuario e um fato, nao o endereco de um "
                  "objeto; um ponteiro ficaria pendurado quando o animal apontado deixasse "
                  "de existir");
    static_assert(std::is_copy_constructible_v<T>,
                  "Historico<T>: ultimo() entrega uma copia e o prontuario continua com o "
                  "original; um tipo que nao copia (como unique_ptr) perderia o registro "
                  "ao ser lido");

public:
    void registrar(T registro) { registros_.push_back(std::move(registro)); }

    [[nodiscard]] bool contem(const T& registro) const {
        return std::find(registros_.begin(), registros_.end(), registro) != registros_.end();
    }

    [[nodiscard]] std::size_t tamanho() const noexcept { return registros_.size(); }

    // Historico vazio não é erro: a resposta é "não há último"
    [[nodiscard]] std::optional<T> ultimo() const {
        if (registros_.empty()) {
            return std::nullopt;
        }
        return registros_.back();
    }

    // Números resumem-se pela média; textos, pela lista. A escolha é feita em
    // compilação: o ramo que não vale para o T nem chega a ser compilado.
    [[nodiscard]] std::string resumir() const {
        if (registros_.empty()) {
            return "sem registros";
        }
        std::ostringstream texto;
        texto << registros_.size() << " registro(s)";
        if constexpr (std::is_arithmetic_v<T>) {
            double soma = 0.0;
            for (const T& r : registros_) {
                soma += static_cast<double>(r);
            }
            texto << std::fixed << std::setprecision(2)
                  << ", media " << soma / static_cast<double>(registros_.size())
                  << ", ultimo " << static_cast<double>(registros_.back());
        } else {
            bool primeiro = true;
            for (const T& r : registros_) {
                if (r.empty()) {
                    continue;  // texto em branco não entra no resumo
                }
                texto << (primeiro ? ": " : ", ") << r;
                primeiro = false;
            }
        }
        return texto.str();
    }

private:
    std::vector<T> registros_;
};
