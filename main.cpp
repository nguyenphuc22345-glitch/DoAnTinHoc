#include <iostream>
#include <string>
#include "thuvien.h"
#include "CayAVL.h"
#include "Skewheap.h"
#include "hashtable.h"
#include "luutru.h"

using namespace std;

#define MAX 100

Sach ds[MAX];
int soSach = 0;

// Khoi tao cac cau truc
AVLNode* rootAVL = NULL;
SkewNode* rootHeap = NULL;
hashNode* bangBam[HASH_SIZE];

void dungLaiCauTruc() {
    clear(rootAVL);
    clearSH(rootHeap);
    giaiPhongHash(bangBam);
    rootAVL = NULL;
    rootHeap = NULL;

    for (int i = 0; i < soSach; i++) {
        if (ds[i].tonTai) {
            rootAVL = themSach(rootAVL, ds, i);
            rootHeap = themSkewheap(rootHeap, ds, i);
            themhash(bangBam, ds, i);
        }
    }
}
// Them sach
void themSach() {
    if (soSach >= MAX) {
        cout << "\nThu vien da day!";
        return;
    }

    int i = soSach;

    cout << "\n===== THEM SACH =====";

    cout << "\nMa sach: ";
    getline(cin, ds[i].maSach);

    if (timHash(bangBam, ds, ds[i].maSach) != -1) {
        cout << "\nMa sach da ton tai!";
        return;
    }

    cout << "Ten sach: ";
    getline(cin, ds[i].tieuDe);

    cout << "Tac gia: ";
    getline(cin, ds[i].tacGia);

    cout << "Nha xuat ban: ";
    getline(cin, ds[i].nhaXuatBan);

    cout << "Nam xuat ban: ";
    cin >> ds[i].namPhatHanh;

    cout << "So luong: ";
    cin >> ds[i].soLuong;

    cout << "Priority: ";
    cin >> ds[i].Priority;

    cin.ignore(1000, '\n');
    ds[i].tonTai = true;

    if (ds[i].soLuong < 0) {
        cout << "\nDu lieu khong hop le!";
        return;
    }

    // Them vao AVL
    rootAVL = themSach(rootAVL, ds, i);

    // Them vao Skew Heap
    rootHeap = themSkewheap(rootHeap,ds, i);

    // Them vao Hash Table
    themhash(bangBam, ds, i);

    soSach++;

    cout << "\nThem sach thanh cong!";
    ghiFileVanBan(ds, soSach);
    ghiFileNhiPhan(ds, soSach);
}

// Tim sach theo ma
void timSach() {
    string ma;

    cout << "\nNhap ma sach can tim: ";
    getline(cin, ma);

    int i = timHash(bangBam, ds, ma);

    if (i == -1) {
        cout << "\nKhong tim thay sach!";
        return;
    }

    cout << "\nMa sach: " << ds[i].maSach;
    cout << "\nTen sach: " << ds[i].tieuDe;
    cout << "\nTac gia: " << ds[i].tacGia;
    cout << "\nPriority: " << ds[i].Priority;
}

// Hien thi sach theo AVL
void hienThiAVL() {
    cout << "\n===== DANH SACH SACH THEO TEN =====\n";
    duyetLNR(rootAVL, ds);
}

// Hien thi sach theo Skew Heap
void hienThiHeap() {
    cout << "\n===== DANH SACH SACH THEO PRIORITY =====\n";
    duyetSkewHeap(rootHeap, ds);
}

// Hien thi bang bam
void hienThiHashTable() {
    cout << "\n===== BANG BAM =====\n";
    hienThiHash(bangBam, ds);
}

// Xoa sach theo ma
void xoaSach() {
    string ma;

    cout << "\nNhap ma sach can xoa: ";
    getline(cin, ma);

    int i = timHash(bangBam, ds, ma);

    if (i == -1) {
        cout << "\nKhong tim thay sach!";
        return;
    }

    rootAVL = xoaSach(rootAVL, ds, i);

    xoaHash(bangBam, ds, ma);

    ds[i].tonTai = false;

    // Tao lai Heap sau khi xoa sach
    clearSH(rootHeap);
    rootHeap = taoLaiSkewHeap(ds, soSach);

    for (int j = 0; j < soSach; j++) {
        if (ds[j].tonTai) {
            rootHeap = themSkewheap(rootHeap, ds, j);
        }
    }

    cout << "\nXoa sach thanh cong!";
    ghiFileVanBan(ds, soSach);
    ghiFileNhiPhan(ds, soSach);
}

// Menu
int main() {
    khoiTaoHash(bangBam);
    docFileVanBan(ds, soSach);
    dungLaiCauTruc();
    int chon;

    do {
        cout << "\n\n========== QUAN LY THU VIEN ==========";
        cout << "\n1. Them sach";
        cout << "\n2. Tim sach theo ma";
        cout << "\n3. Xoa sach";
        cout << "\n4. Hien thi sach theo AVL";
        cout << "\n5. Hien thi Skew Heap";
        cout << "\n6. Hien thi Hash Table";
        cout << "\n7. Luu file txt";
        cout << "\n8. Doc lai file txt";
        cout << "\n9. Luu file nhi phan";    
        cout << "\n10. Doc file nhi phan";
        cout << "\n0. Thoat";
        cout << "\n======================================";

        cout << "\nNhap lua chon: ";
        cin >> chon;
        cin.ignore(1000, '\n');

        switch (chon) {
        case 1:
            themSach();
            break;

        case 2:
            timSach();
            break;

        case 3:
            xoaSach();
            break;

        case 4:
            hienThiAVL();
            break;

        case 5:
            hienThiHeap();
            break;

        case 6:
            hienThiHashTable();
            break;
        case 7: ghiFileVanBan(ds, soSach); break;
        case 8:
            docFileVanBan(ds, soSach);
            dungLaiCauTruc();
        case 9:                          // [MOI]
            ghiFileNhiPhan(ds, soSach);
            break;

        case 10:                          // [MOI]
            docFileNhiPhan(ds, soSach);
            dungLaiCauTruc();
            break;
        case 0:
            ghiFileVanBan(ds, soSach);
            cout << "\nKet thuc chuong trinh!";
            break;

        default:
            cout << "\nLua chon khong hop le!";
        }

    } while (chon != 0);
    clear(rootAVL);
    clearSH(rootHeap);
    giaiPhongHash(bangBam);

    return 0;
}
