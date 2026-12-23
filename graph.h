#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include "types.h"

typedef struct ElmEdge *adrE;
typedef struct ElmVertex *adrV;

struct ElmEdge {
    adrV tujuan;
    adrE next;
};

struct ElmVertex {
    Node info;
    adrE firstEdge;
    adrV next;
};

struct Graph {
    adrV firstVertex;
};

void createGraph(Graph &G);
adrV alokasiVertex(Node x);
adrE alokasiEdge(adrV tujuan);
void addVertex(Graph &G, Node x);
adrV findVertex(Graph G, int idNode);
void addEdge(Graph &G, int idAsal, int idTujuan);
void printGraph(Graph G, int posisiPlayer);
void clearGraph(Graph &G);

#endif // GRAPH_H_INCLUDED
