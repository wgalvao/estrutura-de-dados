# Estrutura de Dados — UNITINS

Repositório com os códigos desenvolvidos na disciplina de **Estrutura de Dados** do curso de Tecnologia em Análise e Desenvolvimento de Sistemas da UNITINS.

Todos os programas estão escritos em **C** e organizados por aula.

---

## 📂 Estrutura do Repositório

```
.
├── Aula 03/
│   └── fibRecursivo.c          # Fibonacci recursivo e iterativo
├── Aula 04/
│   └── listaSequencial.c       # Busca sequencial e com sentinela
├── Aula 05/
│   ├── bubbleSort.c / .h       # Ordenação por bolha (otimizado)
│   ├── insertionSort.c / .h    # Ordenação por inserção
│   ├── selectionSort.c / .h    # Ordenação por seleção
│   └── listaOrdenada.c         # Lista com inserção ordenada
├── Aula 06/
│   └── listaEncadeada.c        # Lista encadeada simples (dinâmica)
├── Aula 07/
│   ├── listaCircular.c         # Lista circular duplamente encadeada
│   ├── listaDupla.c            # Lista duplamente encadeada
│   └── listaDuplaSemDescritor.c
├── Aula 08/
│   ├── pilhaDinamica.c         # Pilha com alocação dinâmica
│   └── pilhaEstatica.c         # Pilha com alocação estática
└── Aula 11/
    ├── filaDinamica.c          # Fila com alocação dinâmica (lista encadeada)
    └── filaEstatica.c          # Fila com alocação estática (vetor circular)
```

---

## 📚 Conteúdo por Aula

### Aula 03 — Recursividade
Implementação das versões **recursiva** e **iterativa** da sequência de Fibonacci, com comparação de desempenho entre as duas abordagens.

### Aula 04 — Lista Sequencial
Busca em listas sequenciais com dois algoritmos:
- **Busca sequencial simples** — percorre o vetor do início ao fim.
- **Busca com sentinela** — elimina a verificação de limite a cada iteração, reduzindo o número de comparações.

### Aula 05 — Algoritmos de Ordenação
Três algoritmos clássicos de ordenação por comparação com complexidade O(n²):

| Algoritmo | Melhor caso | Pior caso | Estável |
|-----------|-------------|-----------|---------|
| Bubble Sort | O(n) | O(n²) | Sim |
| Insertion Sort | O(n) | O(n²) | Sim |
| Selection Sort | O(n²) | O(n²) | Não |

Inclui também uma implementação de **lista com inserção em posição ordenada**.

### Aula 06 — Lista Encadeada Simples
Lista encadeada com alocação dinâmica de memória. Operações implementadas: inserção no início, no final e em posição específica; busca, remoção e liberação de memória.

### Aula 07 — Listas Encadeadas Avançadas
- **Lista Duplamente Encadeada** — cada nó possui ponteiros para o próximo e para o anterior.
- **Lista Circular** — o último nó aponta de volta para o primeiro, com nó cabeçalho (sentinela). Útil para playlists em loop, escalonadores Round Robin e buffers circulares.
- **Lista Dupla sem Descritor** — variação sem nó cabeçalho.

### Aula 08 — Pilhas
- **Pilha Estática** — implementada sobre um vetor de tamanho fixo.
- **Pilha Dinâmica** — implementada sobre lista encadeada, sem limite de capacidade. Operações `push` e `pop` em O(1).

### Aula 11 — Filas
- **Fila Estática** — implementada sobre um **vetor circular** com aritmética de módulo, eliminando o desperdício de espaço do início após remoções. Inclui simulação de fila de atendimento com cálculo de tempo médio de espera.
- **Fila Dinâmica** — implementada sobre lista encadeada com dois ponteiros (`inicio` e `fim`), garantindo `enqueue` e `dequeue` em O(1) sem limite de capacidade. Inclui Busca em Largura (BFS) em grafo como aplicação prática.

---

## 🛠️ Como Compilar

Todos os arquivos podem ser compilados com `gcc`. Exemplo:

```bash
gcc -o programa arquivo.c -lm
```

Para arquivos com cabeçalhos (`.h`) na mesma pasta:

```bash
gcc -o programa arquivo.c
```

---

## 📝 Licença

Código de uso educacional — disciplina de Estrutura de Dados, UNITINS.
