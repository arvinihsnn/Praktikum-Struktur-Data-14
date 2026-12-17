#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode GNode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, GNode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(GNode, H);

    cout << "=== REPRESENTASI GRAPH (GAMBAR 14-14) ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    ResetVisited(G);
    cout << "=== PENELUSURAN DFS MULAI DARI NODE A ===" << endl;
    PrintDFS(G, A);
    cout << endl << endl;

    ResetVisited(G);
    cout << "=== PENELUSURAN BFS MULAI DARI NODE A ===" << endl;
    PrintBFS(G, A);
    cout << endl;

    return 0;
}