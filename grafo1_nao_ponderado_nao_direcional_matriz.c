#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define true 1
#define false 0

typedef int bool;

// Estrutura para Grafo não ponderado não direcional com Matriz de Adjacências
typedef struct {
    int numVertices;
    int numArestas;
    bool matriz[MAX_VERTICES][MAX_VERTICES];
} Grafo;

// Inicializa o grafo
bool inicializaGrafo(Grafo* g, int vertices) {
    if (g == NULL || vertices < 1 || vertices > MAX_VERTICES)
        return false;
    
    g->numVertices = vertices;
    g->numArestas = 0;
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matriz[i][j] = false;
        }
    }
    return true;
}

// Adiciona uma aresta ao grafo (não ponderado, não direcional)
bool adicionaAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (u == v)  // Evita auto-loops
        return false;
    
    if (g->matriz[u][v] == true)  // Aresta já existe
        return false;
    
    g->matriz[u][v] = true;
    g->matriz[v][u] = true;  // Não direcional
    g->numArestas++;
    
    return true;
}

// Remove uma aresta do grafo
bool removeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (g->matriz[u][v] == false)
        return false;
    
    g->matriz[u][v] = false;
    g->matriz[v][u] = false;  // Não direcional
    g->numArestas--;
    
    return true;
}

// Verifica se existe aresta entre u e v
bool existeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    return g->matriz[u][v];
}

// Retorna o grau do vértice
int grauVertice(Grafo* g, int v) {
    if (g == NULL || v < 0 || v >= g->numVertices)
        return -1;
    
    int grau = 0;
    for (int i = 0; i < g->numVertices; i++) {
        if (g->matriz[v][i] == true)
            grau++;
    }
    return grau;
}

// Busca em Profundidade (DFS)
void dfs(Grafo* g, int v, bool visitado[]) {
    if (g == NULL)
        return;
    
    visitado[v] = true;
    printf("%d ", v);
    
    for (int i = 0; i < g->numVertices; i++) {
        if (g->matriz[v][i] == true && !visitado[i]) {
            dfs(g, i, visitado);
        }
    }
}

// Busca em Largura (BFS)
void bfs(Grafo* g, int inicio) {
    if (g == NULL || inicio < 0 || inicio >= g->numVertices)
        return;
    
    bool visitado[MAX_VERTICES];
    int fila[MAX_VERTICES];
    int inicio_fila = 0, fim_fila = 0;
    
    for (int i = 0; i < g->numVertices; i++)
        visitado[i] = false;
    
    visitado[inicio] = true;
    fila[fim_fila++] = inicio;
    
    while (inicio_fila < fim_fila) {
        int v = fila[inicio_fila++];
        printf("%d ", v);
        
        for (int i = 0; i < g->numVertices; i++) {
            if (g->matriz[v][i] == true && !visitado[i]) {
                visitado[i] = true;
                fila[fim_fila++] = i;
            }
        }
    }
}

// Exibe o grafo
void exibeGrafo(Grafo* g) {
    if (g == NULL)
        return;
    
    printf("\n=== Grafo não ponderado não direcional - Matriz de Adjacências ===\n");
    printf("Vértices: %d | Arestas: %d\n\n", g->numVertices, g->numArestas);
    
    printf("Matriz de Adjacências:\n");
    printf("     ");
    for (int i = 0; i < g->numVertices; i++)
        printf("%3d ", i);
    printf("\n");
    
    for (int i = 0; i < g->numVertices; i++) {
        printf("%3d: ", i);
        for (int j = 0; j < g->numVertices; j++) {
            printf("%3d ", g->matriz[i][j] ? 1 : 0);
        }
        printf("\n");
    }
    
    printf("\nArestas:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = i + 1; j < g->numVertices; j++) {
            if (g->matriz[i][j])
                printf("(%d, %d) ", i, j);
        }
    }
    printf("\n");
}

// Programa principal
int main() {
    Grafo g;
    
    if (!inicializaGrafo(&g, 5)) {
        printf("Erro ao inicializar grafo!\n");
        return 1;
    }
    
    printf("=== GRAFO 1: Não Ponderado, Não Direcional - Matriz de Adjacências ===\n\n");
    
    // Adiciona arestas
    printf("Adicionando arestas...\n");
    adicionaAresta(&g, 0, 1);
    adicionaAresta(&g, 0, 4);
    adicionaAresta(&g, 1, 2);
    adicionaAresta(&g, 1, 3);
    adicionaAresta(&g, 2, 3);
    adicionaAresta(&g, 3, 4);
    
    exibeGrafo(&g);
    
    printf("\n--- Graus dos vértices ---\n");
    for (int i = 0; i < g.numVertices; i++) {
        printf("Vértice %d: grau %d\n", i, grauVertice(&g, i));
    }
    
    printf("\n--- Testes de aresta ---\n");
    printf("Existe aresta (0,1)? %s\n", existeAresta(&g, 0, 1) ? "Sim" : "Não");
    printf("Existe aresta (0,2)? %s\n", existeAresta(&g, 0, 2) ? "Sim" : "Não");
    
    printf("\n--- Busca em Profundidade (DFS) a partir do vértice 0 ---\n");
    bool visitado[MAX_VERTICES];
    for (int i = 0; i < g.numVertices; i++)
        visitado[i] = false;
    dfs(&g, 0, visitado);
    printf("\n");
    
    printf("\n--- Busca em Largura (BFS) a partir do vértice 0 ---\n");
    bfs(&g, 0);
    printf("\n");
    
    printf("\n--- Removendo aresta (1, 3) ---\n");
    removeAresta(&g, 1, 3);
    printf("Existe aresta (1,3)? %s\n", existeAresta(&g, 1, 3) ? "Sim" : "Não");
    
    exibeGrafo(&g);
    
    return 0;
}
