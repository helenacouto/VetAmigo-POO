# Decisões de projeto

## 1. Por que a base é abstrata?

Não existe "animal genérico" atendido na clínica: a base não sabe qual é a espécie nem quanto custa a consulta, então `especie()` e `valorConsulta()` não fazem sentido nela. Se tivessem corpo padrão, uma espécie nova que esquecesse de sobrescrever herdaria um valor errado em silêncio. Sendo puras, o compilador obriga cada derivada a responder.

## 2. Por que cada herança é da forma que é?

- Pública (`Cachorro`, `Gato` e `Coelho` de `Animal`): cada um é um animal e precisa poder ser usado onde um animal é esperado, como no acervo polimórfico da clínica.
- Múltipla (`Cachorro` de `Animal` e `Vacinavel`): o cachorro é um animal e também cumpre o contrato de poder receber vacina. A interface não tem dado nenhum, então não há estado duplicado nem ambiguidade.
- Privada (`Clinica` de `std::vector`): a clínica é feita com um vector, mas não é um vector. Reexpus só `begin`, `end`, `size` e `empty`. Deixei de expor `push_back`, `insert`, `erase`, `clear` e `operator[]`, porque ninguém de fora deve inserir no meio da lista, apagar um prontuário ou trocar um paciente. O cadastro só entra pelo `+=`.

## 3. Quem é dono de quê?

A `Clinica` é dona dos animais: eles ficam em `std::unique_ptr<Animal>` dentro do vector, e quando a clínica é destruída ela destrói todos. Isso está no tipo, e o `+=` recebe `std::unique_ptr<Animal>` por valor, o que transfere a posse para a clínica no momento do cadastro. Nenhum objeto é criado com `new` nem destruído com `delete`; tudo nasce com `std::make_unique`.

## 4. Por que cada operador é membro ou livre?

O `operator<<` é livre porque o operando da esquerda é o `ostream`, que não é uma classe minha, então não tenho como acrescentar um membro nele. O `operator+=` é membro porque o operando da esquerda é a própria `Clinica`, que é quem muda quando um paciente é cadastrado, e ele devolve `Clinica&`, como o `+=` embutido faz.

## 5. Por que a sua classe virou um template?

Sem o `Historico<T>` eu teria uma classe para a lista de vacinas (texto, com "já aplicada?") e outra igual para o histórico de pesos (número, com "último" e resumo), iguais em tudo menos no tipo guardado, e uma terceira cópia quando surgisse o próximo registro do prontuário (diagnósticos, por exemplo). O contador de instâncias seguiu o mesmo caminho: eram três cópias à mão em `Cachorro`, `Gato` e `Coelho`, e agora é uma só, `ContadorDeInstancias<T>`.

## 6. Qual a razão de domínio de cada restrição?

- `!std::is_pointer_v<T>`: um registro do prontuário é um fato sobre o animal. Um `Historico<Animal*>` guardaria só o endereço, e quando a clínica fechasse e os animais fossem destruídos o prontuário ficaria apontando para um paciente que não existe mais.
- `std::is_copy_constructible_v<T>`: `ultimo()` entrega uma cópia e o prontuário continua com o original. Com um tipo que só se move, como `std::unique_ptr`, ler o último registro o tiraria do histórico (ou nem compilaria, com um erro vindo de dentro da biblioteca).

## 7. Por que cada operação de erro tem a forma que tem?

- `std::optional` em `Historico::ultimo()`: quem chama só quer saber se existe um registro. Animal sem pesagem não é falha, é a resposta "não há", e quem chama segue sem o valor e sem precisar de motivo (não há motivo nenhum, só está vazio).
- `std::variant<std::unique_ptr<Animal>, MotivoRecusa>` em `interpretarPaciente`: quem lê o caderninho precisa saber por que a linha foi recusada para escolher o caminho (linha vazia, faltou campo, espécie desconhecida pedem correções diferentes). O motivo é um `enum class` para o `switch` de `descrever` avisar quando aparecer um motivo novo.
- Exceção em `exigirPaciente` e no `operator+=` da clínica: quem chama exigiu o paciente (ou o cadastro), e sem ele não há caminho a escolher. Quem promete devolver e não pode cumprir não tem o que retornar, então desenrolar a pilha é a resposta certa (no +=, o animal que estava sendo cadastrado é destruído sozinho durante o desenrolar; no exigirPaciente nem chega a ser criado, porque a validação vem antes). A mesma linha ruim dá uma resposta numa função e uma exceção na outra, porque a forma do erro segue a promessa da assinatura.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

Ela não é uma base polimórfica: ninguém usa um `ContadorDeInstancias<Gato>*` para apagar ou chamar nada, ela só existe para contar. Por isso não paga destrutor virtual, o que evita pôr um ponteiro de vtable (8 bytes) dentro de cada `Cachorro`, `Gato` e `Coelho` e deixa o objeto do mesmo tamanho de antes (o `contrato.hpp` confere). O construtor, a cópia e o destrutor são protegidos porque um contador solto criaria um "vivo" sem animal nenhum: só as classes derivadas devem poder nascer e morrer com ele.

# O que o compilador disse

Mensagens reais, copiadas do terminal (g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0, `-std=c++17` com o portão da Unidade I). As três quebras foram desfeitas depois.

## Quebra 1: instanciar o template com um T proibido

Em `main`, acrescentei `Historico<int*> quebra;`. Disparou o primeiro `static_assert` (o que proíbe ponteiro); o segundo não disparou, porque `int*` copia normalmente.

```
include/vetamigo/historico.hpp: In instantiation of 'class Historico<int*>':
src/main.cpp:148:21:   required from here
include/vetamigo/historico.hpp:17:25: error: static assertion failed: Historico<T>: um registro do prontuario e um fato, nao o endereco de um objeto; um ponteiro ficaria pendurado quando o animal apontado deixasse de existir
   17 |     static_assert(!std::is_pointer_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~
include/vetamigo/historico.hpp:17:25: note: '!(bool)std::is_pointer_v<int*>' evaluates to false
```

## Quebra 2: trocar `if constexpr` por `if` em `Historico::resumir()`

Com `if` comum os dois ramos precisam compilar para todo `T`. O ramo dos números deixou de valer para `T = std::string` (não existe `static_cast` de texto para `double`), e o ramo dos textos deixou de valer para `T = double` (um `double` não tem `empty()`).

```
include/vetamigo/historico.hpp: In instantiation of 'std::string Historico<T>::resumir() const [with T = double; ...]':
src/main.cpp:89:58:   required from here
include/vetamigo/historico.hpp:62:23: error: request for member 'empty' in 'r', which is of non-class type 'const double'
include/vetamigo/historico.hpp: In instantiation of 'std::string Historico<T>::resumir() const [with T = std::__cxx11::basic_string<char>; ...]':
src/main.cpp:90:60:   required from here
include/vetamigo/historico.hpp:54:25: error: invalid 'static_cast' from type 'const std::__cxx11::basic_string<char>' to type 'double'
```

## Quebra 3: acrescentar um valor ao `enum class MotivoRecusa` sem tratá-lo no `switch`

Acrescentei `NomeRepetido` ao enumerado e compilei antes de tratar o caso novo em `descrever`. Com o `-Werror` do portão o aviso vira erro; sem ele, é o `warning ... [-Wswitch]`.

```
src/erro.cpp: In function 'std::string_view descrever(MotivoRecusa)':
src/erro.cpp:4:12: error: enumeration value 'NomeRepetido' not handled in switch [-Werror=switch]
    4 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

# Uso de assistente de IA
Usei o Claude (Sonnet 5.5) como guia do projeto: ele escreveu rascunhos da estrutura geral do projeto, do README e do DECISAO.md e tirou minhas dúvidas, e eu revisei e testei tudo com `make verifica`. O único erro que identifiquei foi uma contagem na explicação dele, que citou 13 asserções no `contrato.hpp` quando são 12, sem nenhum efeito no código.