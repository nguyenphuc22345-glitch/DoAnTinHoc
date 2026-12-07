#ifndef luutru_h
#define luutru_h

#include <iostream>
#include <fstream>
#include <iomanip>
#include "thuvien.h"

using namespace std;
void ghiFileVanBan(Sach ds[], int n) {
    ofstream fout("danhsach.txt");

    if (!fout.is_open()) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        if (ds[i].tonTai) {
            fout << quoted(ds[i].maSach) << " "
                << quoted(ds[i].tieuDe) << " "
                << quoted(ds[i].tacGia) << " "
                << quoted(ds[i].theLoai) << " "
                << quoted(ds[i].nhaXuatBan) << " "
                << ds[i].namPhatHanh << " "
                << ds[i].soLuong << " "
                << ds[i].Priority << endl;
        }
    }

    fout.close();
    cout << "Ghi file van ban thanh cong!\n";
}


void docFileVanBan(Sach ds[], int& n) {
    ifstream fin("danhsach.txt");

    if (!fin.is_open()) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    n = 0;

    while (n < 1000 &&
        fin >> quoted(ds[n].maSach)
        >> quoted(ds[n].tieuDe)
        >> quoted(ds[n].tacGia)
        >> quoted(ds[n].theLoai)
        >> quoted(ds[n].nhaXuatBan)
        >> ds[n].namPhatHanh
        >> ds[n].soLuong
        >> ds[n].Priority) {

        ds[n].tonTai = true;
        n++;
    }

    fin.close();
    cout << "Doc file van ban thanh cong!\n";
}


void ghiFileNhiPhan(Sach ds[], int n) {
    ofstream fout("danhsach.dat", ios::binary);

    if (!fout.is_open()) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    int soSach = 0;

    for (int i = 0; i < n; i++) {
        if (ds[i].tonTai)
            soSach++;
    }

    fout.write((char*)&soSach, sizeof(int));

    for (int i = 0; i < n; i++) {
        if (!ds[i].tonTai) continue;


        string* chuoi[] = {
            &ds[i].maSach,
            &ds[i].tieuDe,
            &ds[i].tacGia,
            &ds[i].theLoai,
            &ds[i].nhaXuatBan
        };

        for (int j = 0; j < 5; j++) {
            int len = (int)chuoi[j]->size();

            fout.write((char*)&len, sizeof(int));
            fout.write(chuoi[j]->data(), len);
        }

        fout.write((char*)&ds[i].namPhatHanh, sizeof(int));
        fout.write((char*)&ds[i].soLuong, sizeof(int));
        fout.write((char*)&ds[i].Priority, sizeof(int));
    }

    fout.close();
    cout << "Ghi file nhi phan thanh cong!\n";
}
void docFileNhiPhan(Sach ds[], int& n) {
    ifstream fin("danhsach.dat", ios::binary);

    if (!fin.is_open()) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    int soSach;
    fin.read((char*)&soSach, sizeof(int));

    if (!fin || soSach < 0 || soSach > 1000) {
        cout << "Du lieu file khong hop le!\n";
        return;
    }

    n = 0;

    for (int i = 0; i < soSach; i++) {
        string* chuoi[] = {
            &ds[n].maSach,
            &ds[n].tieuDe,
            &ds[n].tacGia,
            &ds[n].theLoai,
            &ds[n].nhaXuatBan
        };

        bool hopLe = true;

        for (int j = 0; j < 5; j++) {
            int len;

            fin.read((char*)&len, sizeof(int));

            if (!fin || len < 0 || len > 1000000) {
                hopLe = false;
                break;
            }

            chuoi[j]->resize(len);

            if (len > 0)
                fin.read(&(*chuoi[j])[0], len);

            if (!fin) {
                hopLe = false;
                break;
            }
        }

        if (!hopLe) break;

        fin.read((char*)&ds[n].namPhatHanh, sizeof(int));
        fin.read((char*)&ds[n].soLuong, sizeof(int));
        fin.read((char*)&ds[n].Priority, sizeof(int));

        if (!fin) break;

        ds[n].tonTai = true;
        n++;
    }

    fin.close();
    cout << "Doc file nhi phan thanh cong!\n";
}

#endif
