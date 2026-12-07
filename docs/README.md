# Operações com Vetores em C

## Sobre o projeto

Este projeto foi desenvolvido como atividade acadêmica da disciplina de **Gerência de Configuração (GC)**, com foco na utilização do **Jenkins** para automação do processo de integração contínua (CI).

A proposta consiste em aplicar conhecimentos da disciplina por meio da integração de ferramentas e práticas de engenharia de software, como versionamento, conteinerização, automação de builds, análise estática e testes automatizados. Além dos requisitos da atividade, foram incorporadas outras tecnologias com o objetivo de ampliar a experiência prática.

Para a implementação e validação dessas práticas, foi desenvolvido um programa em **C** que solicita o tamanho de dois vetores, realiza a leitura dos respectivos elementos e calcula a soma e a subtração entre eles.

O programa possui um limite máximo de 50 elementos por vetor. Caso o tamanho informado seja menor ou igual a zero ou seja maior que esse limite, o sistema informa que o tamanho é inválido e encerra a execução.

## Operações implementadas

### Soma de vetores

A soma combina os elementos correspondentes dos vetores A e B e gera um novo vetor contendo o resultado de cada adição.

**Exemplo:**

- Vetor A: `1 2 3`
- Vetor B: `3 2 1`
- Soma: `4 4 4`

### Subtração de vetores

A subtração calcula a diferença entre os elementos correspondentes dos vetores A e B.

**Exemplo:**

- Vetor A: `1 2 3`
- Vetor B: `3 2 1`
- Subtração: `-2 0 2`

**Complexidade:**

- Tempo: \(O(n)\)
- Espaço: \(O(n)\)

Em que `n` representa o tamanho informado para os vetores.

## Tecnologias e ferramentas

| Tecnologia | Finalidade |
|---|---|
| **C** | Linguagem utilizada na implementação das operações com vetores. |
| **GCC** | Compilação do código-fonte e instrumentação para análise de cobertura. |
| **CMake** | Configuração e gerenciamento do processo de build. |
| **Make** | Execução das instruções de compilação geradas pelo CMake. |
| **CTest** | Execução e gerenciamento dos testes automatizados. |
| **Cppcheck** | Análise estática do código-fonte. |
| **gcov** | Coleta de dados de cobertura durante a execução do programa instrumentado. |
| **gcovr** | Processamento dos dados de cobertura e geração de relatórios. |
| **Git** | Controle de versão do projeto. |
| **GitHub** | Hospedagem do repositório e gerenciamento do código-fonte. |
| **Jenkins** | Automação do processo de integração contínua (CI). |
| **Docker** | Conteinerização e padronização do ambiente de execução. |

## Gerência de Configuração

O desenvolvimento contempla a aplicação de práticas de Gerência de Configuração, com foco na organização, rastreabilidade e qualidade do software.

Entre as práticas adotadas estão:

- **Versionamento:** utilização do Git e GitHub para registrar e acompanhar as alterações do projeto.
- **Conteinerização:** utilização do Docker para padronizar o ambiente de desenvolvimento e execução.
- **Integração contínua:** utilização do Jenkins para automatizar as etapas de obtenção do código-fonte, análise estática, compilação e execução de testes.
- **Testes automatizados:** utilização do CTest para verificar o comportamento da implementação.
- **Análise estática:** utilização do Cppcheck para auxiliar na identificação de possíveis problemas no código-fonte.
- **Cobertura de código:** utilização do gcov e gcovr para medir a execução de linhas, funções e ramificações durante os testes automatizados, disponibilizando os resultados no Jenkins.

## Como compilar e executar

O projeto oferece duas formas de compilação e execução: automatizada, por meio do Jenkins, e manual, utilizando CMake e Make.

### Pré-requisitos

Para compilar e executar o projeto manualmente, são necessárias as seguintes ferramentas:

- GCC
- CMake
- Make

Para executar as verificações de qualidade, também são utilizadas:

- CTest
- Cppcheck

Para gerar relatórios de cobertura de código:

- gcov
- gcovr

Docker e Jenkins são utilizados nos processos automatizados e na padronização do ambiente.

### Execução automática (Jenkins)

O Jenkins é utilizado para automatizar o processo de integração contínua (CI), por meio de um pipeline definido no arquivo `Jenkinsfile`.

O pipeline está organizado em cinco etapas:

1. **Checkout:** obtém o código-fonte do repositório por meio do comando `checkout scm`.
2. **Análise estática:** executa o Cppcheck para identificar possíveis problemas no código-fonte localizado nos diretórios `src/` e `include/`.
3. **Build:** configura o projeto com CMake, habilitando a instrumentação de cobertura por meio da opção `ENABLE_COVERAGE`, e realiza a compilação dos arquivos.
4. **Test:** remove os dados de cobertura de execuções anteriores e executa os testes automatizados configurados no CTest.
5. **Code Coverage:** utiliza o gcovr para processar os dados gerados durante os testes, apresentar os percentuais de cobertura no console e gerar um relatório HTML detalhado, armazenado como artefato do build no Jenkins.

Para padronizar o ambiente dessas etapas, os stages executam serviços isolados por Docker Compose. Os arquivos em `compose/` definem os containers de checkout, análise estática, build, testes e cobertura, enquanto um volume Docker compartilhado preserva o workspace e os resultados entre as etapas.

A geração do relatório de cobertura ocorre somente quando os testes são executados com sucesso. Dessa forma, o percentual apresentado corresponde aos dados coletados na execução atual do conjunto de testes.

A execução do pipeline permite verificar automaticamente a qualidade e a integridade do código durante o desenvolvimento, além de fornecer métricas para avaliar a abrangência dos testes automatizados.

### Execução manual

Para compilar e executar o projeto manualmente, siga os passos abaixo a partir da raiz do repositório.

**1. Crie a pasta `build` e configure o projeto:**

```bash
cmake -S . -B build
```

**2. Compile o código-fonte:**

```bash
cmake --build build
```

**3. Execute o programa:**

```bash
./build/op-vetores
```

O programa solicitará nesta ordem:

- o tamanho dos vetores;
- os elementos do vetor A;
- os elementos do vetor B.

O tamanho máximo aceito é 50.

### Execução dos testes

Após configurar e compilar o projeto, execute os testes automatizados utilizando:

```bash
ctest --test-dir build --output-on-failure
```

Os testes são definidos no `CMakeLists.txt` e executados por meio do script `tests/executa_testes.sh`, que compara a saída do programa com os resultados esperados.

Atualmente, estão configurados quatro casos de teste:

- `teste_1`: vetores pequenos com valores positivos
- `teste_2`: tamanho inválido acima do limite máximo
- `teste_3`: valores negativos, positivos e zero
- `teste_4`: vetores maiores com 45 elementos

### Análise estática

Para realizar a análise estática do código-fonte com Cppcheck, execute na raiz do projeto:

```bash
cppcheck --enable=all --inconclusive --std=c11 -I include src/ include/
```

### Cobertura de código

Durante os testes, o código é instrumentado pelo GCC por meio da opção `ENABLE_COVERAGE`. Ao final da execução, o gcovr gera um relatório HTML e apresenta no Jenkins a cobertura de linhas, funções e ramificações.

Esse relatório permite identificar os trechos do código já exercitados pelos testes e os que ainda precisam de novos casos de validação.

## Objetivos de aprendizagem

O desenvolvimento deste projeto busca consolidar conhecimentos em:

**Gerência de Configuração (GC)**

- Aplicação de versionamento.
- Automatização do processo de build e testes.
- Utilização de Docker para padronização de ambientes.
- Configuração de pipelines de integração contínua com Jenkins.
- Integração de ferramentas de análise estática e testes automatizados.
- Avaliação da cobertura de código para acompanhar a abrangência dos testes.

## Status do projeto

- **Versão atual:** soma e subtração de vetores implementadas e funcionais.

## Autor

**Sarah Lima**

Graduanda em Engenharia de Software pela Universidade Federal do Amazonas (UFAM).

Projeto desenvolvido como atividade acadêmica da disciplina de Gerência de Configuração (GC), integrando conhecimentos de engenharia de software, automação e desenvolvimento de programas em C.
