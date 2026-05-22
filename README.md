# Aula 06 - Grafos em Linguagem C

Este conjunto de programas implementa 6 diferentes variações de estruturas de grafos em C, cobrindo todas as combinações entre:
- Grafos ponderados e não ponderados
- Grafos direcionais e não direcionais
- Representação por Matriz de Adjacências e Lista de Adjacências

## 📚 Arquivo 1: Grafo não ponderado, não direcional - Matriz de Adjacências
**Arquivo:** `grafo1_nao_ponderado_nao_direcional_matriz.c`

### Estrutura de Dados
```c
typedef struct {
    int numVertices;
    int numArestas;
    bool matriz[MAX_VERTICES][MAX_VERTICES];
} Grafo;
```

### Funções Implementadas
- `inicializaGrafo()` - Inicializa o grafo
- `adicionaAresta()` - Adiciona uma aresta
- `removeAresta()` - Remove uma aresta
- `existeAresta()` - Verifica existência de aresta
- `grauVertice()` - Retorna o grau do vértice
- `dfs()` - Busca em Profundidade
- `bfs()` - Busca em Largura
- `exibeGrafo()` - Exibe a matriz de adjacências

### Características
- Matriz booleana (0 ou 1)
- Grafo não ponderado
- Não direcional (matriz simétrica)
- Complexidade espaço: O(V²)
- Adicionar aresta: O(1)
- Verificar aresta: O(1)

---

## 📚 Arquivo 2: Grafo não ponderado, não direcional - Lista de Adjacências
**Arquivo:** `grafo2_nao_ponderado_nao_direcional_lista.c`

### Estrutura de Dados
```c
typedef struct No {
    int vertice;
    struct No* proximo;
} No;

typedef struct {
    int numVertices;
    int numArestas;
    No** listaAdjacencia;
} Grafo;
```

### Funções Implementadas
- Todas do Arquivo 1, mais:
- `liberaGrafo()` - Libera memória do grafo

### Características
- Lista encadeada de adjacências
- Grafo não ponderado
- Não direcional
- Complexidade espaço: O(V + E)
- Adicionar aresta: O(1)
- Verificar aresta: O(grau do vértice)
- Melhor para grafos esparsos

---

## 📚 Arquivo 3: Grafo ponderado, não direcional - Matriz de Adjacências
**Arquivo:** `grafo3_ponderado_nao_direcional_matriz.c`

### Estrutura de Dados
```c
typedef struct {
    int numVertices;
    int numArestas;
    int matriz[MAX_VERTICES][MAX_VERTICES];  // Armazena pesos (ou INF)
} Grafo;
```

### Funções Implementadas
- Todas do Arquivo 1, mais:
- `pesoAresta()` - Retorna o peso da aresta
- `dijkstra()` - Algoritmo de Dijkstra para caminho mínimo

### Características
- Matriz com valores de pesos (ou INF para não existente)
- Grafo ponderado
- Não direcional
- Suporta algoritmo de Dijkstra
- Complexidade espaço: O(V²)
- Algoritmo Dijkstra: O(V²)

---

## 📚 Arquivo 4: Grafo ponderado, não direcional - Lista de Adjacências
**Arquivo:** `grafo4_ponderado_nao_direcional_lista.c`

### Estrutura de Dados
```c
typedef struct No {
    int vertice;
    int peso;           // Peso da aresta
    struct No* proximo;
} No;

typedef struct {
    int numVertices;
    int numArestas;
    No** listaAdjacencia;
} Grafo;
```

### Funções Implementadas
- Combina funcionalidades dos Arquivos 2 e 3

### Características
- Lista encadeada com pesos
- Grafo ponderado
- Não direcional
- Suporta algoritmo de Dijkstra
- Complexidade espaço: O(V + E)
- Melhor para grafos ponderados esparsos

---

## 📚 Arquivo 5: Grafo ponderado, direcional - Matriz de Adjacências
**Arquivo:** `grafo5_ponderado_direcional_matriz.c`

### Estrutura de Dados
Mesma do Arquivo 3, mas com arestas direcionais

### Funções Implementadas
- Todas do Arquivo 3, mais:
- `grauEntrada()` - Grau de entrada do vértice
- `grauSaida()` - Grau de saída do vértice

### Características
- Matriz de pesos (grafo ponderado)
- Grafo direcional (matriz não é simétrica)
- Adicionar aresta: O(1)
- DFS/BFS seguem direção das arestas

---

## 📚 Arquivo 6: Grafo ponderado, direcional - Lista de Adjacências
**Arquivo:** `grafo6_ponderado_direcional_lista.c`

### Estrutura de Dados
Mesma do Arquivo 4, mas com arestas direcionais

### Funções Implementadas
- Combina funcionalidades dos Arquivos 4 e 5

### Características
- Lista encadeada com pesos (grafo ponderado)
- Grafo direcional
- Suporta algoritmo de Dijkstra
- Complexidade espaço: O(V + E)
- Melhor para grafos direcionais ponderados esparsos

---

## 🔍 Operações Comuns em Todos os Grafos

### Busca em Profundidade (DFS - Depth First Search)
```
Tempo: O(V + E)
Espaço: O(V) - para a pilha recursiva
Uso: Detectar ciclos, ordenação topológica, componentes conexas
```

### Busca em Largura (BFS - Breadth First Search)
```
Tempo: O(V + E)
Espaço: O(V) - para a fila
Uso: Caminho mais curto (grafos não ponderados), distâncias
```

### Algoritmo de Dijkstra (Grafos Ponderados)
```
Tempo: O(V²) com matriz, O((V + E) log V) com fila de prioridade
Espaço: O(V)
Uso: Encontrar caminho mínimo de um vértice a todos os outros
Restrição: Não funciona com arestas negativas
```

---

## 📊 Comparação de Implementações

| Aspecto | Matriz | Lista |
|---------|--------|-------|
| Espaço | O(V²) | O(V + E) |
| Verificar aresta | O(1) | O(grau) |
| Adicionar aresta | O(1) | O(1) |
| Remover aresta | O(1) | O(grau) |
| DFS/BFS | O(V²) | O(V + E) |
| Melhor para | Grafos densos | Grafos esparsos |

---

## 🚀 Como Compilar e Executar

### Compilar um arquivo:
```bash
gcc -o grafo1 grafo1_nao_ponderado_nao_direcional_matriz.c
```

### Executar:
```bash
./grafo1
```

### Compilar todos:
```bash
gcc -o grafo1 grafo1_nao_ponderado_nao_direcional_matriz.c
gcc -o grafo2 grafo2_nao_ponderado_nao_direcional_lista.c
gcc -o grafo3 grafo3_ponderado_nao_direcional_matriz.c
gcc -o grafo4 grafo4_ponderado_nao_direcional_lista.c
gcc -o grafo5 grafo5_ponderado_direcional_matriz.c
gcc -o grafo6 grafo6_ponderado_direcional_lista.c
```

---

## 📝 Exemplos de Saída

Cada programa demonstra:
- ✅ Adição de arestas
- ✅ Exibição da estrutura do grafo
- ✅ Cálculo de graus
- ✅ Verificação de existência de arestas
- ✅ Busca em Profundidade (DFS)
- ✅ Busca em Largura (BFS)
- ✅ Para grafos ponderados: Algoritmo de Dijkstra
- ✅ Remoção de arestas

---

## 🎯 Conceitos Abordados

### Teoria dos Grafos
- Vértices e arestas
- Grafos direcionados e não direcionados
- Grafos ponderados e não ponderados
- Grau de um vértice

### Representação
- Matriz de Adjacências
- Lista de Adjacências
- Trade-offs entre espaço e tempo

### Algoritmos
- DFS (Busca em Profundidade)
- BFS (Busca em Largura)
- Dijkstra (Caminho Mínimo)

### Estruturas de Dados
- Matrizes dinâmicas
- Listas encadeadas
- Filas e pilhas

---

## ⚠️ Notas Importantes

1. **Limite de Vértices**: MAX_VERTICES = 100 (pode ser ajustado)
2. **Pesos Válidos**: Devem ser maiores que 0
3. **Sem Auto-loops**: A maioria das implementações evita arestas de um vértice para si mesmo
4. **Algoritmo Dijkstra**: Requer pesos positivos
5. **Desalocação de Memória**: As implementações com lista dinâmica precisam de `liberaGrafo()`

---

## 🔧 Possíveis Extensões

- Implementar algoritmo de Floyd-Warshall para todos os caminhos mínimos
- Adicionar detecção de ciclos
- Implementar componentes fortemente conexas
- Adicionar ordenação topológica
- Implementar algoritmo de Bellman-Ford (para arestas negativas)
- Implementar Árvore Geradora Mínima (Kruskal/Prim)

---

**Autor:** Aula 06 - Estrutura de Dados e Algoritmos
**Linguagem:** C
**Data de Criação:** 2024
"# grafos_Americo"  
