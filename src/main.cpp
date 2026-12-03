#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <variant>

#include "vetamigo/cachorro.hpp"
#include "vetamigo/cadastro.hpp"
#include "vetamigo/clinica.hpp"
#include "vetamigo/coelho.hpp"
#include "vetamigo/contrato.hpp"
#include "vetamigo/erro.hpp"
#include "vetamigo/gato.hpp"
#include "vetamigo/historico.hpp"
#include "vetamigo/vacinavel.hpp"

namespace {

int totalVivos() { return Cachorro::vivos + Gato::vivos + Coelho::vivos; }
int totalCriados() { return Cachorro::criados + Gato::criados + Coelho::criados; }

void mostrarUltimoPeso(const Animal& animal) {
    std::cout << "ultimo peso de " << animal.nome() << ": ";
    if (const auto ultimo = animal.pesos().ultimo()) {
        std::cout << *ultimo << " kg\n";
    } else {
        std::cout << "nullopt\n";
    }
}

}  // namespace

int main() {
    {
        Clinica clinica("VetAmigo");
        clinica += std::make_unique<Cachorro>("Thor", "Helena");
        clinica += std::make_unique<Gato>("Mia", "Helena");
        clinica += std::make_unique<Coelho>("Pipo", "Carlos");

        std::cout << "=== 1. o acervo polimorfico ===\n";
        for (const auto& animal : clinica) {
            std::cout << animal->ficha() << '\n';
        }

        std::cout << "=== 2. os operadores ===\n";
        for (const auto& animal : clinica) {
            std::cout << *animal << '\n';
        }
        std::cout << "pacientes em " << clinica.nome() << ": " << clinica.size() << '\n';
        (clinica += std::make_unique<Cachorro>("Luna", "Carlos"))
            += std::make_unique<Gato>("Tom", "Carlos");
        std::cout << "depois de += encadeado: " << clinica.size() << '\n';

        auto rex = std::make_unique<Cachorro>("Rex", "Ana");
        Vacinavel& paciente = *rex;
        paciente.aplicarVacina("antirrabica");
        bool repetida = paciente.aplicarVacina("antirrabica");
        std::cout << "vacinas de " << rex->nome() << ": " << paciente.totalVacinas()
                  << " (repetida aceita? " << (repetida ? "sim" : "nao") << ")\n";
    }

    std::cout << "=== 3. os contadores ===\n";
    {
        Clinica plantao("Plantao");
        plantao += std::make_unique<Cachorro>("Bidu", "Rita");
        plantao += std::make_unique<Gato>("Felix", "Rita");
        plantao += std::make_unique<Coelho>("Bolinha", "Rita");
        std::cout << "dentro do escopo: pacientes=" << plantao.size()
                  << " vivos=" << totalVivos() << " criados=" << totalCriados() << '\n';
    }
    std::cout << "depois do escopo: vivos=" << totalVivos()
              << " criados=" << totalCriados() << '\n';

    std::cout << "=== 4. os templates ===\n";
    {
        Cachorro rex("Rex", "Ana");
        Cachorro mel("Mel", "Ana");
        Gato lua("Lua", "Ana");

        rex.registrarPeso(28.4);
        rex.registrarPeso(28.9);
        rex.registrarPeso(29.5);
        rex.aplicarVacina("antirrabica");
        rex.aplicarVacina("v10");

        // Dois tipos distintos, sem parentesco: Historico<double> e Historico<std::string>
        const Historico<double>& pesos = rex.pesos();
        const Historico<std::string>& vacinas = rex.vacinas();
        std::cout << "pesos de Rex   : " << pesos.resumir() << '\n';
        std::cout << "vacinas de Rex : " << vacinas.resumir() << '\n';

        // Cada tipo da CRTP tem o seu contador
        std::cout << "contadores: Cachorro vivos=" << Cachorro::vivos
                  << " criados=" << Cachorro::criados
                  << " | Gato vivos=" << Gato::vivos << " criados=" << Gato::criados
                  << " | Coelho vivos=" << Coelho::vivos << " criados=" << Coelho::criados << '\n';
    }
    std::cout << "ao sair do escopo: Cachorro::fechou()=" << (Cachorro::fechou() ? "sim" : "nao")
              << " Gato::fechou()=" << (Gato::fechou() ? "sim" : "nao") << '\n';

    std::cout << "=== 5. os erros ===\n";
    {
        // E3: interpretarPaciente RESPONDE com o paciente ou com o motivo
        const std::string_view linhas[] = {"Bidu;Cachorro;Rita", "", "Mel;Cavalo;Rita", "Zeca;Gato"};
        for (const std::string_view linha : linhas) {
            const ResultadoCadastro resposta = interpretarPaciente(linha);
            std::cout << "interpretar \"" << linha << "\" -> ";
            if (const auto* paciente = std::get_if<std::unique_ptr<Animal>>(&resposta)) {
                std::cout << "ok: " << (*paciente)->ficha() << '\n';
            } else {
                std::cout << "recusado: " << descrever(std::get<MotivoRecusa>(resposta)) << '\n';
            }
        }

        // E2: ausencia e resposta, nao erro
        Gato nina("Nina", "Ana");
        mostrarUltimoPeso(nina);
        nina.registrarPeso(4.2);
        mostrarUltimoPeso(nina);

        // E4: a MESMA entrada que falha, duas promessas
        const std::string_view ruim = "Mel;Cavalo;Rita";
        std::cout << "mesma entrada \"" << ruim << "\":\n";
        const ResultadoCadastro resposta = interpretarPaciente(ruim);
        std::cout << "  interpretarPaciente -> recusado: "
                  << descrever(std::get<MotivoRecusa>(resposta)) << '\n';
        try {
            const auto paciente = exigirPaciente(ruim);
            std::cout << "  exigirPaciente      -> " << paciente->ficha() << '\n';
        } catch (const CadastroInvalido& e) {
            std::cout << "  exigirPaciente      -> lancou: " << e.what() << '\n';
            if (e.motivo() == MotivoRecusa::EspecieDesconhecida) {
                std::cout << "  (quem trata consulta o motivo ao lado, sem reanalisar o texto)\n";
            }
        }

        // Folha de indisponibilidade: a clinica cheia
        Clinica pequena("Mini", 1);
        pequena += std::make_unique<Gato>("Fofo", "Rita");
        try {
            pequena += std::make_unique<Coelho>("Pipoca", "Rita");
        } catch (const ErroVetAmigo& e) {
            std::cout << "cadastrar em clinica cheia -> lancou: " << e.what() << '\n';
        }
        std::cout << "pacientes em " << pequena.nome() << ": " << pequena.size() << '\n';
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
