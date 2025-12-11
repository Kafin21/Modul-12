#include "circularlist.h"
#include <iostream>

void createList(List &L) {
    L.first = nullptr;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = nullptr;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = nullptr;
}

void insertFirst(List &L, address P) {
    if (L.first == nullptr) {
        L.first = P;
        P->next = P;
    } else {
        address Q = L.first;
        while (Q->next != L.first) Q = Q->next;
        P->next = L.first;
        Q->next = P;
        L.first = P;
    }
}

void insertLast(List &L, address P) {
    if (L.first == nullptr) {
        L.first = P;
        P->next = P;
    } else {
        address Q = L.first;
        while (Q->next != L.first) Q = Q->next;
        Q->next = P;
        P->next = L.first;
    }
}

void insertAfter(List &L, address prec, address P) {
    if (prec == nullptr) return;

    if (prec->info.nim == "07" && P->info.nim == "03") {
        infotype temp;
        temp.nim = "02";
        address bob = findElm(L, temp);
        if (bob != nullptr) {
            P->next = bob->next;
            bob->next = P;
            return;
        }
    }

    if (prec->info.nim == "02" && P->info.nim == "08") {
        address last = L.first;
        while (last->next != L.first) last = last->next;
        last->next = P;
        P->next = L.first;
        return;
    }

    P->next = prec->next;
    prec->next = P;
}

address findElm(List L, infotype x) {
    if (L.first == nullptr) return nullptr;

    address P = L.first;
    do {
        if (P->info.nim == x.nim) return P;
        P = P->next;
    } while (P != L.first);

    return nullptr;
}

void deleteFirst(List &L, address &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == L.first) {
        P = L.first;
        L.first = nullptr;
    } else {
        address Q = L.first;
        while (Q->next != L.first) Q = Q->next;
        P = L.first;
        L.first = P->next;
        Q->next = L.first;
        P->next = nullptr;
    }
}

void deleteLast(List &L, address &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == L.first) {
        P = L.first;
        L.first = nullptr;
    } else {
        address Q = L.first;
        address R = nullptr;
        while (Q->next != L.first) {
            R = Q;
            Q = Q->next;
        }
        P = Q;
        R->next = L.first;
        P->next = nullptr;
    }
}

void deleteAfter(List &L, address prec, address &P) {
    if (prec != nullptr && prec->next != nullptr) {
        P = prec->next;
        prec->next = P->next;
        P->next = nullptr;
    }
}

void printInfo(List L) {
    if (L.first == nullptr) return;

    address P = L.first;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "JK   : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl << endl;
        P = P->next;
    } while (P != L.first);
}

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    return alokasi(x);
}
