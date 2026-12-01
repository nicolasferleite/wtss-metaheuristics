# WTSS-Metaheuristics (BRKGA)

Implementação preliminar de um **Biased Random-Key Genetic Algorithm (BRKGA)** para o problema **Weighted Target Set Selection (WTSS)**, desenvolvida em C++20 como parte do Trabalho de Conclusão de Curso (TCC 1).

O decodificador construtivo utilizado nesta implementação segue a abordagem de três casos proposta por Ramirez et al., avaliando cromossomos representados por chaves aleatórias no intervalo $[0, 1)$ e validando a viabilidade do conjunto alvo resultante.

---

## Estrutura do Repositório

```text
wtss-metaheuristics/
├── build/                 # Executáveis compilados (ex.: brkga.exe)
├── data/                  # Instâncias de teste (.txt)
├── lib/                   # Framework BRKGA (BRKGA.h, Population.h, Population.cpp, MTRand.h)
├── results/               # Saídas e registros dos experimentos preliminares
├── decoder.cpp / .h       # Decodificador do WTSS baseado na heurística de 3 casos
├── graph.cpp / .h         # Estrutura de dados e leitura do grafo ponderado
└── main.cpp               # Ponto de entrada, configuração de parâmetros e loop evolutivo
```

---

## Pré-requisitos

* **Compilador C++20** com suporte a **OpenMP** (ex.: `g++` via MSYS2 UCRT64 no Windows ou GCC/Clang no Linux).
* No Windows (MSYS2 UCRT64), certifique-se de ter os pacotes `mingw-w64-ucrt-x86_64-gcc` e `mingw-w64-ucrt-x86_64-gcc-libs` instalados para habilitação da flag `-fopenmp`.

---

## Como Compilar e Executar

### 1. Compilação

Na raiz do projeto, crie a pasta `build` (caso ainda não exista) e compile com otimização `-O3` e paralelismo via `-fopenmp`:

```bash
mkdir -p build
g++ -O3 -fopenmp -std=c++20 -Ilib main.cpp decoder.cpp graph.cpp lib/Population.cpp -o build/brkga.exe
```

*(Caso queira compilar sem paralelismo OpenMP, basta remover a flag `-fopenmp`.)*

### 2. Execução de uma Instância Individual

```bash
./build/brkga.exe <caminho_instancia> <semente> <max_geracoes> <max_estagnacao>
```

**Exemplo:**

```bash
./build/brkga.exe data/200watts_strogatz_k6p3_0.txt 12345 1000 300
```

### 3. Execução em Lote (Windows PowerShell)

Para executar todas as instâncias da pasta `data/` e salvar os resultados em `results/preliminares.txt`:

```powershell
Get-ChildItem data/*.txt | ForEach-Object {
  ./build/brkga.exe $_.FullName 12345 1000 300
} | Tee-Object -FilePath results/preliminares.txt
```

---

## Configuração Experimental Preliminar (TCC 1)

Os experimentos preliminares foram executados com paralelismo em **12 threads** via OpenMP, semente fixa `12345` e os seguintes parâmetros do BRKGA:

| Parâmetro | Símbolo | Valor |
| :--- | :---: | :---: |
| Tamanho da população | $p$ | `200` *(ou proporcional a $n$, conforme `main.cpp`)* |
| Fração de elite | $p_e$ | `0,20` |
| Fração de mutantes | $p_m$ | `0,10` |
| Probabilidade de herança do pai elite | $\rho_e$ | `0,70` |
| Número de populações | $K$ | `1` |
| Intervalo de troca de elite | $X_{\text{intvl}}$ | Não aplicável ($K = 1$) |
| Número de elites trocados | $X_{\text{number}}$ | Não aplicável ($K = 1$) |
| Número máximo de gerações | — | `1000` |
| Máximo de gerações sem melhoria | — | `300` |

> **Nota:** Nesta etapa preliminar adotou-se população única ($K = 1$) para manter o tempo de execução viável nas instâncias maiores. A exploração com múltiplas populações ($K \ge 2$), troca de elites ($X_{\text{intvl}}$, $X_{\text{number}}$) e sintonia automática via `irace` será realizada na próxima etapa (TCC 2).

---

## Resultados Preliminares

A tabela abaixo apresenta os resultados obtidos nas instâncias avaliadas (todas as soluções retornadas foram verificadas como **viáveis**):

| Instância | Vértices ($n$) | Melhor Custo | Tamanho do Conjunto Alvo | Viável | Tempo (s) |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `200watts_strogatz_k6p3_0.txt` | 200 | 609 | 20 | Sim | 4,15 |
| `200watts_strogatz_k12p3_0.txt` | 200 | 643 | 23 | Sim | 10,97 |
| `hamster_0.txt` | 1.788 | 2.532 | 92 | Sim | 365,14 |
| `2500_16WTSSwatts_strogatz_graph_0.txt` | 2.500 | 4.086 | 156 | Sim | 1.592,68 |
| `facebook-NIPS_0.txt` | 2.888 | 330 | 9 | Sim | 168,63 |
| `bitcoin_alpha_0.txt` | 3.775 | 6.748 | 222 | Sim | 2.296,22 |
| `5000_8WTSSwatts_strogatz_graph_0.txt` | 5.000 | 13.162 | 456 | Sim | 10.258,20 |
| `p2p-Gnutella08_0.txt` | 6.301 | 17.432 | 6299 | Sim | 9.004,69 |

---

## Próximos Passos (TCC 2)

* Sintonia automática de hiperparâmetros utilizando o pacote **irace** (incluindo múltiplas populações $K \ge 2$ e migração de elites).
* Execução com múltiplas sementes (15 execuções por instância) para análise estatística (melhor custo, média, desvio-padrão e tempo médio).
* Comparação de desempenho com outras meta-heurísticas e resultados da literatura para o WTSS.