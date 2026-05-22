#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 100
#define INF INT_MAX
#define true 1
#define false 0

typedef int bool;

// Estrutura para Grafo ponderado não direcional com Matriz de Adjacências
typedef struct {
    int numVertices;
    int numArestas;
    int matriz[MAX_VERTICES][MAX_VERTICES];
} Grafo;

// Inicializa o grafo
bool inicializaGrafo(Grafo* g, int vertices) {
    if (g == NULL || vertices < 1 || vertices > MAX_VERTICES)
        return false;
    
    g->numVertices = vertices;
    g->numArestas = 0;
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->matriz[i][j] = INF;
        }
        g->matriz[i][i] = 0;  // Distância de um vértice para ele mesmo é 0
    }
    
    return true;
}

// Adiciona uma aresta ponderada ao grafo
bool adicionaAresta(Grafo* g, int u, int v, int peso) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (u == v || peso <= 0)  // Evita auto-loops e pesos inválidos
        return false;
    
    if (g->matriz[u][v] != INF)  // Aresta já existe
        return false;
    
    g->matriz[u][v] = peso;
    g->matriz[v][u] = peso;  // Não direcional
    g->numArestas++;
    
    return true;
}

// Remove uma aresta
bool removeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (g->matriz[u][v] == INF)
        return false;
    
    g->matriz[u][v] = INF;
    g->matriz[v][u] = INF;  // Não direcional
    g->numArestas--;
    
    return true;
}

// Verifica se existe aresta
bool existeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    return g->matriz[u][v] != INF;
}

// Retorna o peso da aresta
int pesoAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return -1;
    return g->matriz[u][v];
}

// Retorna o grau do vértice
int grauVertice(Grafo* g, int v) {
    if (g == NULL || v < 0 || v >= g->numVertices)
        return -1;
    
    int grau = 0;
    for (int i = 0; i < g->numVertices; i++) {
        if (i != v && g->matriz[v][i] != INF)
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
        if (g->matriz[v][i] != INF && !visitado[i]) {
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
            if (g->matriz[v][i] != INF && !visitado[i]) {
                visitado[i] = true;
                fila[fim_fila++] = i;
            }
        }
    }
}

// Algoritmo de Dijkstra
void dijkstra(Grafo* g, int inicio) {
    if (g == NULL || inicio < 0 || inicio >= g->numVertices)
        return;
    
    int dist[MAX_VERTICES];
    bool visitado[MAX_VERTICES];
    
    for (int i = 0; i < g->numVertices; i++) {
        dist[i] = INF;
        visitado[i] = false;
    }
    
    dist[inicio] = 0;
    
    for (int i = 0; i < g->numVertices - 1; i++) {
        int u = -1;
        for (int j = 0; j < g->numVertices; j++) {
            if (!visitado[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }
        
        if (dist[u] == INF) break;
        
        visitado[u] = true;
        
        for (int v = 0; v < g->numVertices; v++) {
            if (g->matriz[u][v] != INF && !visitado[v]) {
                if (dist[u] + g->matriz[u][v] < dist[v]) {
                    dist[v] = dist[u] + g->matriz[u][v];
                }
            }
        }
    }
    
    printf("\nMenores caminhos a partir do vértice %d:\n", inicio);
    for (int i = 0; i < g->numVertices; i++) {
        if (dist[i] == INF)
            printf("Vértice %d: INF\n", i);
        else
            printf("Vértice %d: %d\n", i, dist[i]);
    }
}

// Exibe o grafo
void exibeGrafo(Grafo* g) {
    if (g == NULL)
        return;
    
    printf("\n=== Grafo ponderado não direcional - Matriz de Adjacências ===\n");
    printf("Vértices: %d | Arestas: %d\n\n", g->numVertices, g->numArestas);
    
    printf("Matriz de Adjacências (Pesos):\n");
    printf("     ");
    for (int i = 0; i < g->numVertices; i++)
        printf("%5d ", i);
    printf("\n");
    
    for (int i = 0; i < g->numVertices; i++) {
        printf("%3d: ", i);
        for (int j = 0; j < g->numVertices; j++) {
            if (g->matriz[i][j] == INF)
                printf("  INF ");
            else
                printf("%5d ", g->matriz[i][j]);
        }
        printf("\n");
    }
    
    printf("\nArestas:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = i + 1; j < g->numVertices; j++) {
            if (g->matriz[i][j] != INF)
                printf("(%d, %d) peso: %d\n", i, j, g->matriz[i][j]);
        }
    }
}

// Programa principal
int main() {
    Grafo g;
    
    if (!inicializaGrafo(&g, 5)) {
        printf("Erro ao inicializar grafo!\n");
        return 1;
    }
    
    printf("=== GRAFO 3: Ponderado, Não Direcional - Matriz de Adjacências ===\n\n");
    
    // Adiciona arestas com pesos
    printf("Adicionando arestas com pesos...\n");
    adicionaAresta(&g, 0, 1, 4);
    adicionaAresta(&g, 0, 4, 2);
    adicionaAresta(&g, 1, 2, 2);
    adicionaAresta(&g, 1, 3, 5);
    adicionaAresta(&g, 2, 3, 8);
    adicionaAresta(&g, 3, 4, 10);
    adicionaAresta(&g, 2, 4, 1);
    
    exibeGrafo(&g);
    
    printf("\n--- Graus dos vértices ---\n");
    for (int i = 0; i < g.numVertices; i++) {
        printf("Vértice %d: grau %d\n", i, grauVertice(&g, i));
    }
    
    printf("\n--- Testes de aresta ---\n");
    printf("Existe aresta (0,1)? %s - Peso: %d\n", 
           existeAresta(&g, 0, 1) ? "Sim" : "Não", pesoAresta(&g, 0, 1));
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
    
    printf("\n--- Algoritmo de Dijkstra ---\n");
    dijkstra(&g, 0);
    
    printf("\n--- Removendo aresta (1, 3) ---\n");
    removeAresta(&g, 1, 3);
    printf("Existe aresta (1,3)? %s\n", existeAresta(&g, 1, 3) ? "Sim" : "Não");
    
    exibeGrafo(&g);
    
    return 0;
}
