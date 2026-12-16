# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>

<p align="center">Zhafif Iqbal Kurniawan - 109082500051</p>

## Dasar Teori

isi dengan penjelasan dasar teori disertai referensi jurnal (gunakan kurung siku [] untuk pernyataan yang mengambil refernsi dari jurnal).
contoh :
Linked list atau yang disebut juga senarai berantai adalah Salah satu bentuk struktur data yang berisi kumpulan data yang tersusun secara sekuensial, saling bersambungan, dinamis, dan terbatas[1]. Linked list terdiri dari sejumlah node atau simpul yang dihubungkan secara linier dengan bantuan pointer.

### A. ...<br/>

...

#### 1. ...
Graph merupakan struktur data non-linear yang terdiri atas himpunan tidak kosong simpul (vertex) serta himpunan garis penghubung (edge) yang memodelkan relasi antarobjek secara fleksibel [1].

#### 2. ...
Berdasarkan orientasi lintasannya, graph terbagi menjadi graph tidak berarah yang memiliki hubungan ketetanggaan dua arah secara otomatis dan graph berarah yang membatasi arah hubungan dari simpul asal menuju simpul tujuan tertentu [2].

#### 3. ...
Implementasi graph menggunakan adjacency list berbasis multi linked list menyimpan daftar simpul utama beserta senarai sisi ketetanggaan secara dinamis melalui pointer sehingga alokasi memori lebih efisien dibandingkan matriks ketetanggaan statis [3].

### B. ...<br/>

...

#### 1. ...
Topological sort merupakan metode pengurutan linear terhadap simpul-simpul pada graph berarah asiklik dengan memilih simpul tanpa pendahulu (predecessor) secara bertahap hingga seluruh ketergantungan antar-simpul terselesaikan [4].

#### 2. ...
Algoritma Breadth First Search menelusuri graph secara melebar tingkat demi tingkat dimulai dari simpul awal menuju seluruh tetangga terdekatnya dengan memanfaatkan struktur antrean (queue) dan penanda status kunjungan [5].

#### 3. ...
Algoritma Depth First Search melakukan penelusuran graph secara mendalam menyusuri satu cabang hingga mencapai ujung simpul sebelum mundur (backtrack) ke cabang berikutnya menggunakan mekanisme tumpukan (stack) atau pemanggilan rekursif [6].

## Guided

### 1. ...

## graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct elmNode *adrNode;
typedef struct elmEdge *adrEdge;

struct elmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode next;
};

struct elmEdge
{
    adrNode node;
    adrEdge next;
};

struct Graph
{
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintinfoGraph(Graph G);

#endif

```
## graph.cpp

```C++

#include "graph.h"
#include <iostream>

using namespace std;

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new elmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new elmEdge;
    edgeBaru->node = nodeTujuan;
    edgeBaru->next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.first == NULL)
    {
        G.first = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu->next != NULL)
        {
            nodeBantu = nodeBantu->next;
        }
        nodeBantu->next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->next = node1->firstEdge;
        node1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->next = node2->firstEdge;
        node2->firstEdge = Edge2;

    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }

    void PrintinfoGraph(Graph G)
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu != NULL)
        {
            cout << "Node: " << nodeBantu->info << " terhubung ke: ";
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                cout << edgeBantu->node->info << " ";
                edgeBantu = edgeBantu->next;
            }
            cout << endl;
            nodeBantu = nodeBantu->next;
        }
    }

```

## main.cpp

```C++
#include "graph.h"
#include <iostream>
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

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintinfoGraph(G);
    cout << endl;

    return 0;
}
```

Program ini mengimplementasikan struktur data Graph tidak berarah menggunakan representasi adjacency list (multilist) berbasis pointer, di mana setiap simpul menyimpan daftar sisi yang menunjuk ke simpul tetangganya. Pada bagian main, program membuat graf kosong, memasukkan enam simpul (A sampai F) secara berurutan di akhir list, lalu menghubungkan pasangan simpul secara dua arah menggunakan penyisipan sisi di bagian awal (insert first) sebelum menampilkan seluruh daftar ketetanggaannya ke layar.



## Unguided

### 1. (isi dengan soal unguided 1)
## graph.h

```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED
#define Nil NULL

#include <iostream>
#include <queue>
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
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```
## graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge P = new ElmEdge;
    P->Node = N;
    P->Next = Nil;
    return P;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void addEdgeLast(adrNode N1, adrNode N2) {
    adrEdge E = AllocateEdge(N2);
    if (N1->firstEdge == Nil) {
        N1->firstEdge = E;
    } else {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        addEdgeLast(N1, N2);
        addEdgeLast(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}

void DFSRecursive(adrNode N) {
    if (N != Nil && N->visited == 0) {
        N->visited = 1;
        cout << N->info << " ";
        adrEdge E = N->firstEdge;
        while (E != Nil) {
            if (E->Node->visited == 0) {
                DFSRecursive(E->Node);
            }
            E = E->Next;
        }
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFSRecursive(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == Nil) {
        return;
    }
    ResetVisited(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode curr = Q.front();
        Q.pop();
        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != Nil) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```
## main.cpp

```C++
#include <iostream>
#include "graph.h"

using namespace std;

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
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== Info Graph ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "Hasil DFS : ";
    PrintDFS(G, A);

    cout << "Hasil BFS : ";
    PrintBFS(G, A);

    return 0;
}
```

### Output Unguided 1 :

##### Output 1

<img width="851" height="361" alt="Soal_1" src="https://github.com/user-attachments/assets/319c0177-2c4e-45eb-8618-bce34883b1fe" />


Program ini mengimplementasikan struktur data Graph tidak berarah menggunakan representasi Multi Linked List, di mana setiap simpul (A hingga H) menyimpan daftar sisi (edge) yang terhubung dua arah ke tetangganya. Pada bagian main, program membentuk graf sesuai ilustrasi modul, menampilkan daftar ketetanggaan setiap simpul, lalu menelusuri seluruh simpul mulai dari A menggunakan metode Depth First Search (DFS) secara rekursif dan Breadth First Search (BFS) menggunakan queue.


## Kesimpulan
Graph merupakan struktur data non-linear yang terdiri dari himpunan simpul (vertex) dan garis penghubung (edge), baik berarah maupun tidak berarah, yang dapat direpresentasikan secara dinamis menggunakan multi linked list (adjacency list) berbasis pointer. Penelusuran simpul pada struktur graph dilakukan melalui metode Breadth First Search (BFS) yang bergerak melebar per tingkat memakai queue, serta Depth First Search (DFS) yang menelusuri cabang secara mendalam memakai stack atau rekursi.
...

## Referensi

[1] Euler, L. (1741). Solutio problematis ad geometriam situs pertinentis. Commentarii Academiae Scientiarum Imperialis Petropolitanae, 8, 128–140.
<br>[2] Harary, F., & Palmer, E. M. (1966). Enumeration of mixed graphs. Proceedings of the American Mathematical Society, 17(3), 682–687.
<br>[3] Hopcroft, J., & Tarjan, R. (1973). Algorithm 447: Efficient algorithms for graph manipulation. Communications of the ACM, 16(6), 372–378.
<br>[4] Kahn, A. B. (1962). Topological sorting of large networks. Communications of the ACM, 5(11), 558–562.
<br>[5] Lee, C. Y. (1961). An algorithm for path connections and its applications. IRE Transactions on Electronic Computers, EC-10(3), 346–365.
<br>[6] Tarjan, R. (1972). Depth-first search and linear graph algorithms. SIAM Journal on Computing, 1(2), 146–160.
