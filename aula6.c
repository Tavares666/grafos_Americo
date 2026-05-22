#include <stdio.h>
#include <stdlib.h>
#define true 1
#define false 0

//algoritimo de grafos não ponderados, não direcional por matrix adjacente


typedef int bool;
typedef struct {
    int numVertises;
    int numArestas;
    bool** matriz;
}Grafo;

bool inicializaGrafos( Grafo* g, int vertices ){
    if (g==NULL || vertices<1) return false;
    g->numVertises = vertices;
    g->numArestas= 0;
    int x,y;
    g->matriz = (bool**) malloc(sizerof(bool*)*vertices);
    for (x=0; x<vertices; x++){
        g->matriz[x]=(bool*)malloc(sizerof(bool*)*vertices);
        for(y=0; y<vertices; y++){
            g->matriz[x][y] = false;
        }
    }
    return true;

}
void exibeG

//##algoritimo de grafos não ponderadosnão direcional por listas adjacencia 