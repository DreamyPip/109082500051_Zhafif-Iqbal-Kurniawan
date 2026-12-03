#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));

    address P1 = findElm(L, 1);
    if (P1 != Nil) {
        insertLastAnak(P1->lanak, alokasiAnak(10));
        insertLastAnak(P1->lanak, alokasiAnak(20));
        insertLastAnak(P1->lanak, alokasiAnak(30));
    }

    address P3 = findElm(L, 3);
    if (P3 != Nil) {
        insertLastAnak(P3->lanak, alokasiAnak(100));
        insertLastAnak(P3->lanak, alokasiAnak(200));
    }

    cout << "=== Kondisi Awal Multi List ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    if (P1 != Nil) {
        delPAnak(P1->lanak, 20);
    }
    cout << "=== Setelah Hapus Anak 20 pada Induk 1 ===" << endl;
    printInfo(L);
    cout << endl;

    delP(L, 1);
    cout << "=== Setelah Hapus Induk 1 ===" << endl;
    printInfo(L);
    cout << endl;

    delAll(L);
    cout << "=== Setelah delAll ===" << endl;
    printInfo(L);

    return 0;
}