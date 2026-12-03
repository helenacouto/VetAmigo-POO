#pragma once

#include <memory>
#include <string_view>
#include <variant>

#include "vetamigo/animal.hpp"
#include "vetamigo/erro.hpp"

// Ou o paciente, ou o motivo da recusa
using ResultadoCadastro = std::variant<std::unique_ptr<Animal>, MotivoRecusa>;

// Linha do caderninho: "nome;especie;tutor".
// Promete RESPONDER: quem chama decide o que fazer com cada motivo.
[[nodiscard]] ResultadoCadastro interpretarPaciente(std::string_view linha);

// Promete DEVOLVER o paciente. Reaproveita interpretarPaciente (valida uma
// vez só) e converte a recusa em CadastroInvalido.
[[nodiscard]] std::unique_ptr<Animal> exigirPaciente(std::string_view linha);
