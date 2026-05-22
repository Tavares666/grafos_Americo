#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 100
#define INF INT_MAX
#define true 1
#define false 0

typedef int bool;

// Nó da lista de adjacências com peso
typedef struct No {
    int vertice;
    int peso;
    struct No* proximo;
} No;

// Estrutura para Grafo ponderado não direcional com Lista de Adjacências
typedef struct {
    int numVertices;
    int numArestas;
    No** listaAdjacencia;
} Grafo;

// Inicializa o grafo
bool inicializaGrafo(Grafo* g, int vertices) {
    if (g == NULL || vertices < 1 || vertices > MAX_VERTICES)
        return false;
    
    g->numVertices = vertices;
    g->numArestas = 0;
    g->listaAdjacencia = (No**)malloc(vertices * sizeof(No*));
    
    for (int i = 0; i < vertices; i++) {
        g->listaAdjacencia[i] = NULL;
    }
    
    return true;
}

// Verifica se existe aresta
bool existeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    No* atual = g->listaAdjacencia[u];
    while (atual != NULL) {
        if (atual->vertice == v)
            return true;
        atual = atual->proximo;
    }
    return false;
}

// Adiciona uma aresta ponderada ao grafo
bool adicionaAresta(Grafo* g, int u, int v, int peso) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (u == v || peso <= 0)  // Evita auto-loops e pesos inválidos
        return false;
    
    if (existeAresta(g, u, v))  // Aresta já existe
        return false;
    
    // Adiciona v à lista de u
    No* novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL)
        return false;
    
    novoNo->vertice = v;
    novoNo->peso = peso;
    novoNo->proximo = g->listaAdjacencia[u];
    g->listaAdjacencia[u] = novoNo;
    
    // Adiciona u à lista de v (não direcional)
    novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL)
        return false;
    
    novoNo->vertice = u;
    novoNo->peso = peso;
    novoNo->proximo = g->listaAdjacencia[v];
    g->listaAdjacencia[v] = novoNo;
    
    g->numArestas++;
    return true;
}

// Remove uma aresta
bool removeAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return false;
    
    if (!existeAresta(g, u, v))
        return false;
    
    // Remove v da lista de u
    No* atual = g->listaAdjacencia[u];
    No* anterior = NULL;
    
    while (atual != NULL && atual->vertice != v) {
        anterior = atual;
        atual = atual->proximo;
    }
    
    if (atual != NULL) {
        if (anterior == NULL)
            g->listaAdjacencia[u] = atual->proximo;
        else
            anterior->proximo = atual->proximo;
        free(atual);
    }
    
    // Remove u da lista de v
    atual = g->listaAdjacencia[v];
    anterior = NULL;
    
    while (atual != NULL && atual->vertice != u) {
        anterior = atual;
        atual = atual->proximo;
    }
    
    if (atual != NULL) {
        if (anterior == NULL)
            g->listaAdjacencia[v] = atual->proximo;
        else
            anterior->proximo = atual->proximo;
        free(atual);
    }
    
    g->numArestas--;
    return true;
}

// Retorna o peso da aresta
int pesoAresta(Grafo* g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->numVertices || v < 0 || v >= g->numVertices)
        return -1;
    
    No* atual = g->listaAdjacencia[u];
    while (atual != NULL) {
        if (atual->vertice == v)
            return atual->peso;
        atual = atual->proximo;
    }
    return -1;
}

// Retorna o grau do vértice
int grauVertice(Grafo* g, int v) {
    if (g == NULL || v < 0 || v >= g->numVertices)
        return -1;
    
    int grau = 0;
    No* atual = g->listaAdjacencia[v];
    
    while (atual != NULL) {
        grau++;
        atual = atual->proximo;
    }
    
    return grau;
}

// Busca em Profundidade (DFS)
void dfs(Grafo* g, int v, bool visitado[]) {
    if (g == NULL)
        return;
    
    visitado[v] = true;
    printf("%d ", v);
    
    No* atual = g->listaAdjacencia[v];
    while (atual != NULL) {
        if (!visitado[atual->vertice]) {
            dfs(g, atual->vertice, visitado);
        }
        atual = atual->proximo;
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
        
        No* atual = g->listaAdjacencia[v];
        while (atual != NULL) {
            if (!visitado[atual->vertice]) {
                visitado[atual->vertice] = true;
                fila[fim_fila++] = atual->vertice;
            }
            atual = atual->proximo;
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
        
        No* atual = g->listaAdjacencia[u];
        while (atual != NULL) {
            int v = atual->vertice;
            if (!visitado[v]) {
                if (dist[u] != INF && dist[u] + atual->peso < dist[v]) {
                    dist[v] = dist[u] + atual->peso;
                }
            }
            atual = atual->proximo;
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
    
    printf("\n=== Grafo ponderado não direcional - Lista de Adjacências ===\n");
    printf("Vértices: %d | Arestas: %d\n\n", g->numVertices, g->numArestas);
    
    printf("Lista de Adjacências:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("Vértice %d: ", i);
        No* atual = g->listaAdjacencia[i];
        while (atual != NULL) {
            printf("%d(peso:%d) ", atual->vertice, atual->peso);
            atual = atual->proximo;
        }
        printf("\n");
    }
}

// Libera a memória do grafo
void liberaGrafo(Grafo* g) {
    if (g == NULL)
        return;
    
    for (int i = 0; i < g->numVertices; i++) {
        No* atual = g->listaAdjacencia[i];
        while (atual != NULL) {
            No* temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }
    free(g->listaAdjacencia);
}

// Programa principal
int main() {
    Grafo g;
    
    if (!inicializaGrafo(&g, 5)) {
        printf("Erro ao inicializar grafo!\n");
        return 1;
    }
    
    printf("=== GRAFO 4: Ponderado, Não Direcional - Lista de Adjacências ===\n\n");
    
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
    
    liberaGrafo(&g);
    return 0;
}
