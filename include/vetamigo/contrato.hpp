#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "vetamigo/animal.hpp"
#include "vetamigo/cachorro.hpp"
#include "vetamigo/clinica.hpp"
#include "vetamigo/gato.hpp"
#include "vetamigo/historico.hpp"
#include "vetamigo/coelho.hpp"
#include "vetamigo/contador.hpp"
#include "vetamigo/erro.hpp"
#include "vetamigo/vacinavel.hpp"

// R5: a base
static_assert(std::is_abstract_v<Animal>,
              "Animal deve ser abstrata (tem funcoes puramente virtuais)");
static_assert(std::has_virtual_destructor_v<Animal>,
              "Animal deve ter destrutor virtual");
static_assert(!std::is_copy_constructible_v<Animal>,
              "Animal nao pode ser copiavel (base polimorfica)");

// R6: a interface
static_assert(sizeof(Vacinavel) == sizeof(void*),
              "Vacinavel so pode ter o ponteiro da vtable, nenhum dado");

// R7: as concretas
static_assert(!std::is_abstract_v<Cachorro> && std::is_final_v<Cachorro>,
              "Cachorro deve ser concreta e final");
static_assert(!std::is_abstract_v<Gato> && std::is_final_v<Gato>,
              "Gato deve ser concreta e final");
static_assert(!std::is_abstract_v<Coelho> && std::is_final_v<Coelho>,
              "Coelho deve ser concreta e final");
static_assert(std::is_convertible_v<Cachorro*, Animal*>,
              "Cachorro deve converter para Animal (heranca publica)");

// R8: heranca multipla
static_assert(std::is_base_of_v<Animal, Cachorro>,
              "Cachorro deve derivar de Animal");
static_assert(std::is_base_of_v<Vacinavel, Cachorro>,
              "Cachorro deve derivar de Vacinavel");

// R9: heranca privada (deriva, mas nao substitui)
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<Animal>>, Clinica>,
              "Clinica deve derivar do vector (e feita com ele)");
static_assert(!std::is_convertible_v<Clinica*, std::vector<std::unique_ptr<Animal>>*>,
              "Clinica nao pode converter para o vector (heranca privada)");

// T1: dois tipos distintos, sem parentesco nenhum
static_assert(!std::is_same_v<Historico<double>, Historico<std::string>>,
              "Historico<double> e Historico<std::string> sao tipos distintos");
static_assert(!std::is_convertible_v<Historico<double>, Historico<std::string>>,
              "um Historico nao converte para o outro: nao ha hierarquia entre eles");

// T4: CRTP, um contador por tipo, base sem virtual e sem custo por objeto
static_assert(std::is_base_of_v<ContadorDeInstancias<Cachorro>, Cachorro>,
              "Cachorro deve derivar do seu proprio contador");
static_assert(!std::is_base_of_v<ContadorDeInstancias<Cachorro>, Gato>,
              "Gato nao pode compartilhar o contador do Cachorro");
static_assert(!std::has_virtual_destructor_v<ContadorDeInstancias<Gato>>,
              "a base do CRTP nao e virtual");
static_assert(sizeof(Gato) == sizeof(Animal),
              "o CRTP nao aumenta o objeto");

// E1: a raiz herda de runtime_error; as duas folhas sao irmas
static_assert(std::is_base_of_v<std::runtime_error, ErroVetAmigo>,
              "a raiz deve derivar de std::runtime_error");
static_assert(std::is_base_of_v<ErroVetAmigo, CadastroInvalido> &&
                  std::is_base_of_v<ErroVetAmigo, ClinicaLotada>,
              "as duas folhas devem derivar da raiz");
static_assert(!std::is_base_of_v<CadastroInvalido, ClinicaLotada>,
              "as folhas sao irmas, uma nao e a outra");
static_assert(std::is_nothrow_copy_constructible_v<CadastroInvalido> &&
                  std::is_nothrow_copy_constructible_v<ClinicaLotada>,
              "copiar a excecao nao pode lancar (nenhuma std::string propria)");
