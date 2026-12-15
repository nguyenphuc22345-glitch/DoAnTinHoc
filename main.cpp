#include <iostream>
#include <string>
#include "thuvien.h"
#include "CayAVL.h"
#include "Skewheap.h"
#include "hashtable.h"
#include "luutru.h"

using namespace std;

#define MAX 1000

Sach ds[MAX];
PhieuMuon dsMuon[MAX_PHIEU];
int soPhieu = 0;
int soSach = 0;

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

      cout << "The Loai: ";
  getline(cin, ds[i].theLoai);
    
    cout << "Nha xuat ban: ";
    getline(cin, ds[i].nhaXuatBan);

    cout << "Nam xuat ban: ";
    cin >> ds[i].namPhatHanh;

    cout << "So luong: ";
    cin >> ds[i].soLuong;

    ds[i].Priority = 0;


    cin.ignore(1000, '\n');
    ds[i].tonTai = true;

    if (ds[i].soLuong < 0) {
        cout << "\nDu lieu khong hop le!";
        return;
    }

    
    rootAVL = themSach(rootAVL, ds, i);

    
    rootHeap = themSkewheap(rootHeap,ds, i);

    
    themhash(bangBam, ds, i);

    soSach++;

    cout << "\nThem sach thanh cong!\n";
    ghiFileVanBan(ds, soSach);
    ghiFileNhiPhan(ds, soSach);
}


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
   cout << "\nThe loai: " << ds[i].theLoai;
   cout << "\nNha Xuat Ban: " << ds[i].nhaXuatBan;
   cout << "\nNam xuat ban: " << ds[i].namPhatHanh;
   cout << "\nSo luong: " << ds[i].soLuong;
   cout << "\nPriority: " << ds[i].Priority;
}

// Hien thi sach theo AVL
void hienThiAVL() {
    cout << "\n===== DANH SACH SACH THEO TEN =====\n";
    duyetLNR(rootAVL, ds);
}

// Hien thi sach theo Skew Heap
void hienThiHeap() {
        SkewNode* tam = NULL;   
    for (int i = 0; i < soSach; i++)
        if (ds[i].tonTai) tam = themSkewheap(tam, ds, i);

    while (tam != NULL) {
        int i = xoaUuTienSach(tam, ds);
        hienThi(ds[i]);
        cout << "\nPriority: " << ds[i].Priority << "\n";
    }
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

void timTatCaTheoTen(AVLNode* node, const string& ten, int& dem) {
    if (node == NULL) return;
    int i = node->stt;
    if (ten <= ds[i].tieuDe) timTatCaTheoTen(node->left, ten, dem);
    if (ten == ds[i].tieuDe) { hienThi(ds[i]); cout << "\n"; dem++; }
    if (ten >= ds[i].tieuDe) timTatCaTheoTen(node->right, ten, dem);
}




int main() {
    khoiTaoHash(bangBam);
    docFileVanBan(ds, soSach);
    docFileMuonTra(dsMuon, soPhieu);
    dungLaiCauTruc();
    int chon;

    do {
         cout << "\n\n========== QUAN LY THU VIEN ==========";
     cout << "\n1. Them sach";
     cout << "\n2. Tim sach theo ma";
     cout << "\n3. Tim sach theo ten ";
     cout << "\n4. Xoa sach";
     cout << "\n5. Hien thi sach theo AVL";
     cout << "\n6. Hien thi Skew Heap";
     cout << "\n7. Hien thi Hash Table";
     cout << "\n8. Luu file txt";
     cout << "\n9. Doc lai file txt";
     cout << "\n10. Luu file nhi phan";    
     cout << "\n11. Doc file nhi phan";
     cout << "\n12. Muon sach";
     cout << "\n13. Tra sach";
     cout << "\n14. Danh sach phieu muon";
     cout << "\n15. Xem Sach pho bien nhat (priority cao nhat) ";
     cout << "\n0. Thoat";
     cout << "\n======================================";

        cout << "\nNhap lua chon: ";

        if (!(cin >> chon)) {
      if (cin.eof()) break;
      cin.clear();
      chon = -1;
        }   
        cin.ignore(1000, '\n');

        switch (chon) {
        case 1:
            themSach();
            break;

        case 2:
            timSach();
            break;

         case 3: {
      string ten;
      int dem = 0;
      cout << "Nhap ten sach: ";
      getline(cin, ten);
      timTatCaTheoTen(rootAVL, ten, dem);
      if (dem == 0) cout << "\nKhong tim thay sach!";
      break;
  }
  case 4:
      xoaSach();
      break;

  case 5:
      hienThiAVL();
      break;

  case 6:
      hienThiHeap();
      break;

  case 7:
      hienThiHashTable();
      break;
  case 8: ghiFileVanBan(ds, soSach); break;
  case 9:
      docFileVanBan(ds, soSach);
      dungLaiCauTruc();
      break;
  case 10:                          
      ghiFileNhiPhan(ds, soSach);
      break;

  case 11:                          
      docFileNhiPhan(ds, soSach);
      dungLaiCauTruc();
      break;
  case 12:
      muonSach(ds, soSach, dsMuon, soPhieu);
      dungLaiCauTruc();
      cout << "\n";
      ghiFileVanBan(ds, soSach);
      ghiFileNhiPhan(ds, soSach);
      break;

  case 13:
      traSach(ds, soSach, dsMuon, soPhieu);
      cout << "\n";
      ghiFileVanBan(ds, soSach);
      ghiFileNhiPhan(ds, soSach);
      break;

  case 14:
      danhSachMuon(dsMuon, soPhieu);
      break;
 
  case 15: {
      int i = xemUuTienHeap(rootHeap);
      if (i == -1) cout << "\nThu vien trong!";
      else hienThi(ds[i]);
      break;
  }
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
