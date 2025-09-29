#include <iostream>
using namespace std;

struct Node{
    int id;
    string nama;
    int lama;
    int no_kamar;
    string kode;
    Node *prev;
    Node *next;
};

struct Kamar{
    int no_kamar;
    bool terisi;
    Kamar *next;
};

Kamar *tempKamar, *newKamar;
Kamar *headKamar = NULL;
Kamar *tailKamar = NULL;

Node *newNode, *tempNode, *del;
Node *headNode = NULL;
Node *tailNode = NULL;

void isiKamar(){
    for(int i = 1; i <= 5; i++ ){
        newKamar = new Kamar;
        if(headKamar == NULL || tailKamar == NULL){
            newKamar->no_kamar = i;
            newKamar->terisi = false;
            newKamar->next = NULL;
            headKamar = newKamar;
            tailKamar = newKamar;
            continue;
        }
        newKamar->no_kamar = i;
        newKamar->terisi = false;
        tailKamar->next = newKamar;
        tailKamar = newKamar;
    }
}

void displayKamar(){
    tempKamar = headKamar;
    while(tempKamar != NULL){
        cout << "no kamar : " << tempKamar->no_kamar << ", terisi : " << tempKamar->terisi << ", ";
        tempKamar = tempKamar->next;
    }
    cout << endl;
}

bool checkKamar(int no_kamar){
    tempKamar = headKamar;
    while(tempKamar != NULL){
        if(tempKamar->no_kamar == no_kamar){
            if(tempKamar->terisi == false){
                return true;
            }
        }
        tempKamar = tempKamar->next;
    }
    return false;
}

void ubahKamarTerisi(int no_kamar){
    tempKamar = headKamar;
    while(tempKamar != NULL){
        if(tempKamar->no_kamar == no_kamar){
            tempKamar->terisi = true;
        }
        tempKamar = tempKamar->next;
    }
}

void inputPesanan(string nama, int lama, int no_kamar){
    if(checkKamar(no_kamar)){
        if(headNode == NULL || tailNode == NULL){
            newNode = new Node;
            newNode->id = 1;
            newNode->nama = nama;
            newNode->lama = lama;
            newNode->no_kamar = no_kamar;
            newNode->kode = to_string(newNode->id) + to_string(lama) + to_string(no_kamar);
            newNode->next = NULL;
            newNode->prev = NULL;
            headNode = newNode;
            tailNode = newNode;      
        }else{
            newNode = new Node;
            newNode->id = tailNode->id + 1;
            newNode->nama = nama;
            newNode->lama = lama;
            newNode->no_kamar = no_kamar;
            newNode->kode = to_string(newNode->id) + to_string(newNode->lama) + to_string(newNode->no_kamar);
            newNode->next = NULL;
            newNode->prev = tailNode;
            tailNode->next = newNode;
            tailNode = newNode;
        }
        cout << "Kode : " << newNode->kode << endl;
        ubahKamarTerisi(no_kamar);
    }else{
        cout << "Kamar tidak tersedia" << endl;
    }
}

void ubahKamarKosong(int no_kamar){
    tempKamar = headKamar;
    while(tempKamar != NULL){
        if(tempKamar->no_kamar == no_kamar){
            tempKamar->terisi = false;
        }
        tempKamar = tempKamar->next;
    }
}

void checkoutKamar(string kode){
    tempNode = headNode;
    bool found = false;
    while(tempNode != NULL){
        if(tempNode->kode == kode){
            ubahKamarKosong(tempNode->no_kamar);
            found = true;
            break;
        }
        tempNode = tempNode->next;
    }
    if(!found){
        cout << "Kode tidak ditemukan" << endl;
    } else {
        cout << "Checkout berhasil dilakukan kode : " << tempNode->kode <<endl;
    }
}

void cetakLaporan(){
    tempNode = headNode;
    if(headNode == NULL){
        cout << "Laporan masih kosong" << endl;
    }
    while( tempNode != NULL){
        cout << endl;
        cout << "ID : " << tempNode-> id << endl;
        cout << "Kode : " << tempNode->kode << endl;
        cout << "Nama : " << tempNode->nama << endl;
        cout << "Lama menginap : " << tempNode->lama << endl;
        cout << "No kamar : " << tempNode->no_kamar << endl << endl;
        tempNode = tempNode->next; 
    }
}

void hapusLaporan(string kode){
    tempNode = headNode;
    bool found = false;
    while(tempNode != NULL){
        if(tempNode->kode == kode){
            if(tempNode == headNode && tempNode == tailNode){
                headNode = NULL;
                tailNode = NULL;
            }else if(tempNode == headNode){
                headNode = tempNode->next;
                tempNode->next->prev = NULL;
            }else if(tempNode == tailNode){
                tailNode = tempNode->prev;
                tempNode->prev->next = NULL;
            }else {
                tempNode->prev->next = tempNode->next;
                tempNode->next->prev = tempNode->prev;
            }
            found = true;
            ubahKamarKosong(tempNode->no_kamar);
            delete tempNode;
        }
        tempNode = tempNode->next;
    }

    if(!found){
        cout << "Kode tidak ditemukan" << endl;
    }
}

int main(){
    int menu, lama, no_kamar;
    string kode;
    isiKamar();
    do{
        string nama;
        cout << endl;
        cout << "1. Input Pesanan Kamar" << endl;
        cout << "2. Check-out Kamar" << endl;
        cout << "3. Cetak Laporan" << endl;
        cout << "4. Hapus Data Laporan" << endl;
        cout << "5. Exit" << endl;
        cout << "Menu : ";
        cin >> menu;
        switch(menu){
            case 1:
                displayKamar();
                cout << "Masukkan nama pemesan : ";
                cin.ignore();
                getline(cin,nama);
                cout << "Masukkan lama menginap : ";
                cin >> lama;
                cout << "Masukkan kamar : ";
                cin >> no_kamar;
                inputPesanan(nama, lama, no_kamar);
                break;
            case 2:
                cout << "Masukkan kode yang ingin di checkout : ";
                cin >> kode;
                checkoutKamar(kode);
                break;
            case 3:
                cetakLaporan();
                break;
            case 4:
                cout << "Masukkan kode yang ingin anda hapus : ";
                cin >> kode;
                hapusLaporan(kode);
                break;
        }
    }while(menu != 5);
}