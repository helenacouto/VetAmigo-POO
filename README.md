# VetAmigo

Trabalho prático das Unidades II e III de Programação Orientada a Objetos (UFPB, 2026.2), em C++17.

## O tema

A VetAmigo é uma clínica veterinária de bairro que quer sair do caderninho de papel. Cada paciente é um animal de uma espécie (cachorro, gato ou coelho), com um tutor, um prontuário (pesos e vacinas) e um valor de consulta que depende da espécie. A clínica guarda os seus pacientes, tem um limite de vagas e é responsável por eles: quando ela fecha, os registros vão junto.

Alguns animais cumprem um contrato do domínio, o de poder receber vacina. O sistema também prova que nenhum registro ficou para trás: cada espécie conta quantos objetos foram criados e quantos continuam vivos. As linhas do caderninho ("nome;especie;tutor") viram pacientes pelo cadastro.

## Como compilar e rodar

Requisitos: CMake 3.16 ou superior e um compilador com suporte a C++17 (GCC ou Clang).

```
make            # configura e compila
make roda       # compila e executa a demonstração
make verifica   # compila com -Werror, roda e confere que a última linha é vivos=0
make limpa      # apaga a pasta build/
```

## Unidade II: as classes

| Classe | Papel | Forma de herança |
|---|---|---|
| `Animal` | base abstrata, com `especie()` e `valorConsulta()` puras e `ficha()` não virtual | nenhuma |
| `Vacinavel` | interface pura, o contrato "pode receber vacina" | nenhuma |
| `Cachorro` | concreta `final` | pública de `Animal` e de `Vacinavel` (múltipla) |
| `Gato` e `Coelho` | concretas `final` | pública de `Animal` |
| `Clinica` | coleção dos pacientes, com `operator+=` | privada de `std::vector<std::unique_ptr<Animal>>` |

## Unidade III: o que mudou

| Peça | Arquivo | O que faz |
|---|---|---|
| `Historico<T>` | `historico.hpp` | template de classe (só cabeçalho): prontuário de pesos (`double`) e de vacinas (`std::string`), com 2 `static_assert`, `ultimo()` devolvendo `std::optional<T>` e `resumir()` com `if constexpr` |
| `ContadorDeInstancias<T>` | `contador.hpp` | CRTP: contadores `vivos` e `criados` separados por tipo, sem virtual e sem custo por objeto |
| `ErroVetAmigo` | `erro.hpp` | raiz das exceções, deriva de `std::runtime_error` |
| `CadastroInvalido` | `erro.hpp` | folha de conteúdo: a linha existe e não serve (guarda o `MotivoRecusa`) |
| `ClinicaLotada` | `erro.hpp` | folha de indisponibilidade: não há vaga (guarda a capacidade) |
| `MotivoRecusa` e `descrever` | `erro.hpp`, `erro.cpp` | `enum class` com 4 motivos e `switch` que o compilador cobra |
| `interpretarPaciente` e `exigirPaciente` | `cadastro.hpp`, `cadastro.cpp` | o par de promessas: uma responde com `std::variant`, a outra devolve ou lança |

As decisões de projeto e as três quebras deliberadas estão no `DECISAO.md`.

## Saída de `make roda`

```
=== 1. o acervo polimorfico ===
Thor (Cachorro), tutor: Helena, consulta: R$ 120.00
Mia (Gato), tutor: Helena, consulta: R$ 90.00
Pipo (Coelho), tutor: Carlos, consulta: R$ 70.00
=== 2. os operadores ===
Thor (Cachorro), tutor: Helena, consulta: R$ 120.00
Mia (Gato), tutor: Helena, consulta: R$ 90.00
Pipo (Coelho), tutor: Carlos, consulta: R$ 70.00
pacientes em VetAmigo: 3
depois de += encadeado: 5
vacinas de Rex: 1 (repetida aceita? nao)
=== 3. os contadores ===
dentro do escopo: pacientes=3 vivos=3 criados=9
depois do escopo: vivos=0 criados=9
=== 4. os templates ===
pesos de Rex   : 3 registro(s), media 28.93, ultimo 29.50
vacinas de Rex : 2 registro(s): antirrabica, v10
contadores: Cachorro vivos=2 criados=6 | Gato vivos=1 criados=4 | Coelho vivos=0 criados=2
ao sair do escopo: Cachorro::fechou()=sim Gato::fechou()=sim
=== 5. os erros ===
interpretar "Bidu;Cachorro;Rita" -> ok: Bidu (Cachorro), tutor: Rita, consulta: R$ 120.00
interpretar "" -> recusado: linha vazia
interpretar "Mel;Cavalo;Rita" -> recusado: especie desconhecida
interpretar "Zeca;Gato" -> recusado: numero de campos errado (esperado nome;especie;tutor)
ultimo peso de Nina: nullopt
ultimo peso de Nina: 4.2 kg
mesma entrada "Mel;Cavalo;Rita":
  interpretarPaciente -> recusado: especie desconhecida
  exigirPaciente      -> lancou: cadastro invalido (especie desconhecida): "Mel;Cavalo;Rita"
  (quem trata consulta o motivo ao lado, sem reanalisar o texto)
cadastrar em clinica cheia -> lancou: clinica lotada: capacidade de 1 paciente(s) ja preenchida
pacientes em Mini: 1
vivos=0
```
