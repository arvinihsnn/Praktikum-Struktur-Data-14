#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AlokasiNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AlokasiEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = NULL;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AlokasiNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode bantu = G.first;
        while (bantu->Next != NULL) {
            bantu = bantu->Next;
        }
        bantu->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode bantu = G.first;
    while (bantu != NULL) {
        if (bantu->info == X) {
            return bantu;
        }
        bantu = bantu->Next;
    }
    return NULL;
}

void ConnectNode(adrNode &N1, adrNode &N2) {
    if (N1 != NULL && N2 != NULL) {
        adrEdge edge1 = AlokasiEdge(N2);
        edge1->Next = N1->firstEdge;
        N1->firstEdge = edge1;

        adrEdge edge2 = AlokasiEdge(N1);
        edge2->Next = N2->firstEdge;
        N2->firstEdge = edge2;
    }
}

void PrintInfoGraph(Graph G) {
    adrNode bantu = G.first;
    while (bantu != NULL) {
        cout << "Node " << bantu->info << " terhubung dengan: ";
        adrEdge edgeBantu = bantu->firstEdge;
        if (edgeBantu == NULL) {
            cout << "(tidak ada)";
        } else {
            while (edgeBantu != NULL) {
                cout << edgeBantu->Node->info;
                if (edgeBantu->Next != NULL) {
                    cout << ", ";
                }
                edgeBantu = edgeBantu->Next;
            }
        }
        cout << endl;
        bantu = bantu->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode bantu = G.first;
    while (bantu != NULL) {
        bantu->visited = 0;
        bantu = bantu->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge edgeBantu = N->firstEdge;
    while (edgeBantu != NULL) {
        if (edgeBantu->Node != NULL && edgeBantu->Node->visited == 0) {
            PrintDFS(G, edgeBantu->Node);
        }
        edgeBantu = edgeBantu->Next;
    }
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }

    const int MAX_QUEUE = 100;
    adrNode queueArr[MAX_QUEUE];
    int front = 0;
    int rear = 0;

    N->visited = 1;
    queueArr[rear++] = N;

    while (front < rear) {
        adrNode current = queueArr[front++];
        cout << current->info << " ";

        adrEdge edgeBantu = current->firstEdge;
        while (edgeBantu != NULL) {
            if (edgeBantu->Node != NULL && edgeBantu->Node->visited == 0) {
                edgeBantu->Node->visited = 1;
                if (rear < MAX_QUEUE) {
                    queueArr[rear++] = edgeBantu->Node;
                }
            }
            edgeBantu = edgeBantu->Next;
        }
    }
}