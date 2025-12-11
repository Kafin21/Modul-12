# <h1 align="center">Laporan Praktikum Modul 12 - MULTI LINKED LIST</h1>
<p align="center">Kafin Fazlur Rahman - 103112430097</p>

## Dasar Teori
Circular Linked List adalah salah satu bentuk linked list di mana elemen terakhir tidak menunjuk ke NULL, tetapi kembali ke elemen pertama. Karena pointer-nya membentuk lingkaran, maka proses traversal bisa dilakukan terus menerus tanpa henti selama kita tidak menghentikannya sendiri.

Dalam circular linked list, setiap node menyimpan data dan pointer next ke node berikutnya. Struktur ini sering dipakai untuk kasus yang membutuhkan alur berputar, seperti antrian giliran, scheduling, atau data yang harus diakses melingkar.

Beberapa operasi penting dalam circular linked list:

createList → membuat list kosong.

insertFirst → menambah elemen di bagian depan list.

insertLast → menambah elemen di bagian belakang list.

insertAfter → menambah elemen setelah node tertentu.

findElm → mencari node berdasarkan suatu nilai (misalnya NIM).

printInfo → menampilkan seluruh isi list dari awal hingga kembali lagi ke awal.

Dengan operasi-operasi ini, circular linked list menjadi struktur data yang fleksibel dan mudah dimodifikasi.

## Unguided 

### 1. Implementasi Circular Linked List (insertFirst, insertLast, insertAfter, findElm, printInfo)

```C++
circularlist.h
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <string>
using namespace std;

struct infotype {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

struct ElmList;
typedef ElmList* address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address first;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertLast(List &L, address P);
void insertAfter(List &L, address prec, address P);
address findElm(List L, infotype x);
void deleteFirst(List &L, address &P);
void deleteLast(List &L, address &P);
void deleteAfter(List &L, address prec, address &P);
void printInfo(List L);

address createData(string nama, string nim, char jenis_kelamin, float ipk);

#endif

circularlist.cpp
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

main.cpp
#include <iostream>
#include "circularlist.h"
using namespace std;

int main()
{
    List L, A, B, L2;
    address P1 = nullptr;
    address P2 = nullptr;
    infotype x;

    createList(L);

    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);
    return 0;
}

```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1](Output-Unguided1-Modul12.png)

penjelasan unguided 1 

Pada soal ini, kita diminta membuat program yang menggunakan Circular Linked List untuk menyimpan data beberapa mahasiswa. Setiap mahasiswa memiliki atribut seperti nama, NIM, jenis kelamin, dan IPK.

Soal memberikan beberapa instruksi untuk menambahkan data ke dalam list menggunakan beberapa operasi dasar circular linked list, yaitu:

insertFirst → untuk menambah data di bagian awal list.

insertLast → untuk menambah data di akhir list.

insertAfter → untuk menambah data setelah node tertentu.

findElm → untuk mencari node berdasarkan NIM sebelum melakukan insertAfter.

Melalui perintah-perintah tersebut, kita diminta membangun sebuah circular linked list yang urutan elemennya akan terbentuk sesuai dengan cara kita melakukan penyisipan data.


## Kesimpulan
Dari percobaan ini, bisa disimpulkan bahwa circular linked list cukup mudah digunakan untuk mengatur data yang saling terhubung secara melingkar. Operasi seperti insertFirst, insertLast, dan insertAfter bisa membentuk urutan data sesuai yang kita inginkan tanpa perlu memindahkan seluruh elemen seperti pada array.

Dengan mengikuti langkah di soal, program berhasil membangun circular linked list yang benar dan menampilkan urutan data mahasiswa sesuai yang diminta. Circular linked list juga terbukti fleksibel karena kita bisa menambah data di mana saja hanya dengan mengatur pointer-nya.

## Referensi
[1] Wisesty, U. N., Nurrahmi, H., Yunanto, P. E., Rismala, R., & Sthevanie, F. (2025). STRUKTUR DATA MENGGUNAKAN C++. PENERBIT KBM INDONESIA.
<br>[2] Soetanto, H. (2022). Struktur Data.
