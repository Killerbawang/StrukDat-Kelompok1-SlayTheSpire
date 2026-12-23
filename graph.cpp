#include "graph.h"

void createGraph(Graph &G) {
    G.firstVertex = Nil;
}

adrV alokasiVertex(Node x) {
    adrV V = new ElmVertex;
    V->info = x;
    V->firstEdge = Nil;
    V->next = Nil;
    return V;
}

adrE alokasiEdge(adrV tujuan) {
    adrE E = new ElmEdge;
    E->tujuan = tujuan;
    E->next = Nil;
    return E;
}

void addVertex(Graph &G, Node x) {
    adrV V = alokasiVertex(x);
    if (G.firstVertex == Nil) {
        G.firstVertex = V;
    } else {
        adrV curr = G.firstVertex;
        while (curr->next != Nil) {
            curr = curr->next;
        }
        curr->next = V;
    }
}

adrV findVertex(Graph G, int idNode) {
    adrV curr = G.firstVertex;
    while (curr != Nil) {
        if (curr->info.idNode == idNode) {
            return curr;
        }
        curr = curr->next;
    }
    return Nil;
}

void addEdge(Graph &G, int idAsal, int idTujuan) {
    adrV vAsal = findVertex(G, idAsal);
    adrV vTujuan = findVertex(G, idTujuan);
    if (vAsal == Nil || vTujuan == Nil) return;

    adrE E = alokasiEdge(vTujuan);
    if (vAsal->firstEdge == Nil) {
        vAsal->firstEdge = E;
    } else {
        adrE curr = vAsal->firstEdge;
        while (curr->next != Nil) {
            curr = curr->next;
        }
        curr->next = E;
    }
}

void printGraph(Graph G, int posisiPlayer) {
    cout << "\n=== PETA MENARA (5 LANTAI) ===" << endl;
    adrV V = G.firstVertex;
    while (V != Nil) {
        cout << "Lantai " << V->info.lantai
             << " | [ID " << V->info.idNode << "] " << V->info.namaNode
             << " (" << V->info.tipeNode << ")";

        if (V->info.idNode == posisiPlayer) {
            cout << " <-- POSISI KAMU";
        } else if (V->info.visited) {
            cout << " [VISITED]";
        }

        cout << "\n   Jalur keluar -> ";
        adrE E = V->firstEdge;
        if (E == Nil) {
            cout << "(Puncak / Tujuan Akhir)";
        } else {
            while (E != Nil) {
                cout << E->tujuan->info.namaNode << " [ID " << E->tujuan->info.idNode << "]";
                if (E->next != Nil) cout << ", ";
                E = E->next;
            }
        }
        cout << endl;
        V = V->next;
    }
}

void clearGraph(Graph &G) {
    adrV V = G.firstVertex;
    while (V != Nil) {
        adrE E = V->firstEdge;
        while (E != Nil) {
            adrE tempE = E;
            E = E->next;
            delete tempE;
        }
        adrV tempV = V;
        V = V->next;
        delete tempV;
    }
    G.firstVertex = Nil;
}
