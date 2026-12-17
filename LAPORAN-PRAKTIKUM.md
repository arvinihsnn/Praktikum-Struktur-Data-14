# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">Arvin Ihsan Fatih - 109082500050</p>

## Dasar Teori
*Graph* merupakan struktur data non-linear yang terdiri atas kumpulan simpul (*vertex* atau *node*) dan garis penghubung (*edge*) yang merepresentasikan keterhubungan antar elemen secara lebih fleksibel dibandingkan *tree*. Berbeda dengan *tree* yang bersifat hierarkis dengan satu *root* dan tanpa *cycle*, *graph* tidak memiliki *root*, memungkinkan satu simpul terhubung ke banyak simpul lain, serta dapat membentuk *cycle* maupun memiliki bobot (*weight*) pada tiap *edge*[1].

Dalam praktikum, *graph* dapat direpresentasikan menggunakan *adjacency matrix* atau *multi linked list* yang dinamis untuk memudahkan pengelolaan simpul dan sisi penghubung saat program berjalan. Penelusuran simpul pada *graph* umumnya dilakukan dengan pendekatan seperti *Breadth First Search* (BFS) dan *Depth First Search* (DFS) sesuai kebutuhan arah kunjungan dan struktur data yang digunakan[1].

### A. Konsep dan Jenis Graph<br/>
*Graph* memodelkan relasi antar objek yang kompleks dan saling terhubung, seperti jaringan komputer, rute navigasi, maupun media sosial. Karakteristik arah dan bobot pada *edge* menentukan jenis *graph* serta cara keterhubungan antar simpul dibaca[1].
#### 1. Directed dan Undirected Graph
*Directed graph* (*digraph*) memiliki *edge* berarah sehingga keterhubungan dari satu simpul ke simpul lain belum tentu berlaku sebaliknya, sedangkan *undirected graph* memiliki *edge* tanpa arah sehingga dua simpul yang terhubung saling bertetangga secara dua arah[1].
#### 2. Weighted Graph dan Komponen Utama
*Weighted graph* menambahkan nilai bobot pada *edge* seperti jarak, biaya, atau waktu tempuh pada komponen dasar *graph* yang meliputi *vertex*, *edge*, *path*, *cycle*, *degree*, dan *connected component*[1].
#### 3. Perbedaan Karakteristik dengan Tree
*Graph* tidak mensyaratkan struktur berjenjang dengan satu *root* atau jumlah sisi $n-1$ seperti *tree*, serta dapat mengandung *cycle* dan tidak harus seluruh simpulnya terhubung dalam satu komponen[1].

### B. Representasi dan Penelusuran Graph<br/>
Representasi *graph* dalam program menentukan bagaimana simpul (*node*) dan ketetanggaan antar simpul (*edge*) disimpan dan ditelusuri. Pemilihan representasi yang tepat membantu menjaga efisiensi akses serta kemudahan manipulasi struktur *graph*[1].
#### 1. Representasi Multi Linked List
Representasi *multi linked list* menyusun simpul *graph* secara dinamis melalui *node* utama dan daftar *edge* terhubung sehingga penambahan atau perubahan relasi lebih fleksibel daripada *array* statis[1].
#### 2. Breadth First Search (BFS)
*Breadth First Search* menelusuri *graph* dengan mengunjungi simpul awal terlebih dahulu lalu bergerak melebar ke simpul-simpul tetangga pada tingkat kedalaman berikutnya sebelum melangkah lebih jauh[1].
#### 3. Depth First Search (DFS)
*Depth First Search* menelusuri *graph* secara mendalam mengikuti satu jalur cabang hingga mentok sebelum kembali melakukan *backtracking* untuk menelusuri cabang lain yang belum dikunjungi[1].

## Guided 

### 1. graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```
graph.h mendefinisikan struktur graph berbasis multi linked list dengan infoGraph bertipe char, simpul ElmNode (info, visited, firstEdge, Next), sisi ElmEdge (Node, Next), dan Graph (First), lengkap dengan prototipe fungsi pembuatan graph, alokasi node/edge, penyisipan, pencarian, penghubungan/pemutusan edge, penghapusan node, pencetakan informasi graph, reset status kunjungan, serta penelusuran BFS dan DFS.

### 2. graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```
graph.cpp mengimplementasikan undirected graph berbasis multi linked list dengan operasi pembuatan graph, alokasi/penyisipan/pencarian node, penghubungan dan pemutusan edge dua arah, penghapusan node beserta seluruh edge terkait, pencetakan daftar ketetanggaan, reset status visited, serta penelusuran BFS (std::queue) dan DFS (std::stack).

### 3. main.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
main.cpp menguji implementasi undirected graph pada node 'A' hingga 'F' dengan menghubungkan beberapa sisi, menampilkan daftar ketetanggaan (adjacency list), menjalankan traversal BFS dan DFS dari 'A', menghapus node 'E', lalu memverifikasi kembali kondisi graph serta hasil traversal setelah penghapusan.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”. Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”. 

### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);

#endif
```

### graph.cpp
```C++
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
```

### main.cpp
```C++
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

    return 0;
}
```

### Output Unguided 1 :
![Screenshot Output Unguided 1](https://github.com/arvinihsnn/Praktikum-Struktur-Data-14/blob/main/Output-Unguided/Output-Unguided-1.png)

(graph.h, graph.cpp, dan main.cpp) membangun undirected graph berbasis multi linked list untuk simpul 'A'–'H' sesuai ilustrasi Gambar 14-14. Program ini menyediakan pembuatan graph, alokasi dan penyisipan node, pencarian node berdasarkan informasi karakter, penghubungan dua node secara dua arah (insert first pada masing-masing list edge), serta pencetakan daftar ketetanggaan seluruh simpul.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS. prosedur PrintDFS (Graph G, adrNode N);

### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```C++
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
```

### main.cpp
```C++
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
    cout << endl;

    return 0;
}
```

### Output Unguided 2 :
![Screenshot Output Unguided 2](https://github.com/arvinihsnn/Praktikum-Struktur-Data-14/blob/main/Output-Unguided/Output-Unguided-2.png)

Prosedur PrintDFS(Graph G, adrNode N) menelusuri graph secara mendalam (depth-first) dengan pendekatan rekursif menggunakan flag visited (0 belum dikunjungi, 1 sudah dikunjungi) pada ElmNode. Saat mengunjungi node N, status visited diubah menjadi 1, nilai info dicetak, lalu setiap node tetangga pada firstEdge yang belum dikunjungi ditelusuri secara rekursif sebelum kembali (backtracking) ke cabang lainnya.

### 3. Buatlah prosedur untuk menampilkanhasil penelusuran DFS. prosedur PrintBFS (Graph G, adrNode N);

### graph.h
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```C++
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
```

### main.cpp
```C++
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
```

### Output Unguided 3 :
![Screenshot Output Unguided 3](https://github.com/arvinihsnn/Praktikum-Struktur-Data-14/blob/main/Output-Unguided/Output-Unguided-3.png)

Prosedur PrintBFS(Graph G, adrNode N) menelusuri graph secara melebar (breadth-first) menggunakan antrean manual berbasis array pointer adrNode (front dan rear) serta flag visited pada ElmNode. Simpul awal N ditandai visited = 1 dan dimasukkan ke antrean, lalu setiap simpul yang dikeluarkan akan mencetak nilainya dan memasukkan seluruh tetangga yang belum dikunjungi pada firstEdge ke bagian belakang antrean.

## Kesimpulan
Pada praktikum modul 14 kali ini struktur data graph memberikan cara yang fleksibel untuk memodelkan hubungan antar data yang saling terhubung atau kompleks tanpa batasan hierarki satu root seperti pada tree. Melalui representasi multi linked list, simpul dan sisi dapat dikelola secara dinamis untuk mendukung operasi dasar graph maupun penelusuran DFS (menelusuri secara mendalam) dan BFS (menelusuri secara melebar) dengan pengelolaan status kunjungan (visited) yang tepat.

## Referensi
[1] Fakultas Ilmu Komputer Universitas Lancang Kuning. (2025, 15 Juli). *Perbedaan Struktur Data Tree dan Graph: Pengertian, Karakteristik, Contoh, dan Implementasinya*. Diakses pada 17 Desember 2026 melalui https://fasilkom.unilak.ac.id/berita/detail/perbedaan-struktur-data-tree-dan-graph.