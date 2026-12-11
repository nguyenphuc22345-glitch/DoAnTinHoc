
#ifndef MUONTRA_H
#define MUONTRA_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
#include "thuvien.h"

using namespace std;

#define MAX_PHIEU 500
#define THOI_HAN_MUON 14
#define TIEN_PHAT_MOI_NGAY 2000

struct PhieuMuon {
    string hoTen;
    string lop;
    string MSSV;
    string CCCD;
    string maSach;

    string ngayMuon;
    string hanTra;

    bool daTra;
    long long tienPhat;
};


time_t chuyenNgay(string ngay) {
    int d, m, y;
    char c1, c2;

    stringstream ss(ngay);
    ss >> d >> c1 >> m >> c2 >> y;

    if (ss.fail() || c1 != '/' || c2 != '/')
        return (time_t)-1;

    tm t = {};
    t.tm_mday = d;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;

    return mktime(&t);
}


string dinhDangNgay(time_t t) {
    tm p;
    localtime_s(&p, &t);

    stringstream ss;
    ss << setfill('0')
        << setw(2) << p.tm_mday << "/"
        << setw(2) << p.tm_mon + 1 << "/"
        << p.tm_year + 1900;
    return ss.str();
}


string ngayHienTai() {
    time_t now = time(NULL);
    return dinhDangNgay(now);
}


string congNgay(string ngay, int soNgay) {
    time_t t = chuyenNgay(ngay);

    if (t == (time_t)-1)
        return "";

    t += (time_t)soNgay * 24 * 60 * 60;

    return dinhDangNgay(t);
}


int tinhSoNgay(string ngay1, string ngay2) {
    time_t t1 = chuyenNgay(ngay1);
    time_t t2 = chuyenNgay(ngay2);

    if (t1 == (time_t)-1 || t2 == (time_t)-1)
        return 0;

    return (int)(difftime(t2, t1) / 86400);
}


bool ngayHopLe(string ngay) {
    int d, m, y;
    char c1, c2;

    stringstream ss(ngay);
    ss >> d >> c1 >> m >> c2 >> y;

    if (ss.fail() || c1 != '/' || c2 != '/')
        return false;

    tm t = {};
    t.tm_mday = d;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;

    time_t tt = mktime(&t);

    if (tt == (time_t)-1)
        return false;

    tm p;
    localtime_s(&p, &tt);

    return p.tm_mday == d &&
        p.tm_mon == m - 1 &&
        p.tm_year == y - 1900;
}


int timSachMuon(Sach ds[], int soSach, string ma) {
    for (int i = 0; i < soSach; i++) {
        if (ds[i].tonTai && ds[i].maSach == ma)
            return i;
    }

    return -1;
}


void ghiFileMuonTra(PhieuMuon pm[], int soPhieu) {
    ofstream fout("muontra.txt");

    if (!fout.is_open()) {
        cout << "\nKhong mo duoc file muontra.txt!";
        return;
    }

    fout << soPhieu << endl;

    for (int i = 0; i < soPhieu; i++) {
        fout << quoted(pm[i].hoTen) << " "
            << quoted(pm[i].lop) << " "
            << quoted(pm[i].MSSV) << " "
            << quoted(pm[i].CCCD) << " "
            << quoted(pm[i].maSach) << " "
            << quoted(pm[i].ngayMuon) << " "
            << quoted(pm[i].hanTra) << " "
            << pm[i].daTra << " "
            << pm[i].tienPhat << endl;
    }

    fout.close();
}


void docFileMuonTra(PhieuMuon pm[], int& soPhieu) {
    ifstream fin("muontra.txt");

    if (!fin.is_open()) {
        soPhieu = 0;
        return;
    }

    fin >> soPhieu;

    if (!fin || soPhieu < 0 || soPhieu > MAX_PHIEU) {
        soPhieu = 0;
        fin.close();
        return;
    }

    for (int i = 0; i < soPhieu; i++) {
        fin >> quoted(pm[i].hoTen)
            >> quoted(pm[i].lop)
            >> quoted(pm[i].MSSV)
            >> quoted(pm[i].CCCD)
            >> quoted(pm[i].maSach)
            >> quoted(pm[i].ngayMuon)
            >> quoted(pm[i].hanTra)
            >> pm[i].daTra
            >> pm[i].tienPhat;

        if (!fin) {
            soPhieu = i;
            break;
        }
    }

    fin.close();
}


void muonSach(Sach ds[], int soSach,
    PhieuMuon pm[], int& soPhieu) {

    if (soPhieu >= MAX_PHIEU) {
        cout << "\nDanh sach phieu muon da day!";
        return;
    }

    PhieuMuon p;

    cout << "\n========== MUON SACH ==========\n";

    cout << "Ho ten doc gia: ";
    getline(cin, p.hoTen);

    cout << "Lop: ";
    getline(cin, p.lop);

    cout << "Ma so sinh vien: ";
    getline(cin, p.MSSV);

    cout << "Can cuoc cong dan: ";
    getline(cin, p.CCCD);

    cout << "Ma sach can muon: ";
    getline(cin, p.maSach);

    int i = timSachMuon(ds, soSach, p.maSach);

    if (i == -1) {
        cout << "\nKhong tim thay sach!";
        return;
    }

    if (ds[i].soLuong <= 0) {
        cout << "\nSach da het, khong the muon!";
        return;
    }


    if (p.hoTen.empty() || p.lop.empty() ||
        p.MSSV.empty() || p.CCCD.empty()) {
        cout << "\nThong tin doc gia khong duoc de trong!";
        return;
    }


    for (int j = 0; j < soPhieu; j++) {
        if (!pm[j].daTra &&
            pm[j].MSSV == p.MSSV &&
            pm[j].maSach == p.maSach) {
            cout << "\nDoc gia dang muon sach nay!";
            return;
        }
    }

    p.ngayMuon = ngayHienTai();
    p.hanTra = congNgay(p.ngayMuon, THOI_HAN_MUON);

    p.daTra = false;
    p.tienPhat = 0;

    pm[soPhieu] = p;
    soPhieu++;

    // Giam so luong sach con lai
    ds[i].soLuong--;
    ds[i].Priority++;

    ghiFileMuonTra(pm, soPhieu);

    cout << "\nMuon sach thanh cong!";
    cout << "\nNgay muon: " << p.ngayMuon;
    cout << "\nHan tra: " << p.hanTra;
    cout << "\nThoi han muon: " << THOI_HAN_MUON << " ngay";

    cout << "\nSo luong sach con lai: "
        << ds[i].soLuong;
}


void hienThiTinhTrang(PhieuMuon p) {
    cout << "\nHo ten: " << p.hoTen;
    cout << "\nLop: " << p.lop;
    cout << "\nMSSV: " << p.MSSV;
    cout << "\nCCCD: " << p.CCCD;
    cout << "\nMa sach: " << p.maSach;
    cout << "\nNgay muon: " << p.ngayMuon;
    cout << "\nHan tra: " << p.hanTra;

    if (p.daTra) {
        cout << "\nTrang thai: DA TRA";
        cout << "\nTien phat: " << p.tienPhat << " dong";
        return;
    }

    int conLai = tinhSoNgay(ngayHienTai(), p.hanTra);

    if (conLai > 0) {
        cout << "\nTrang thai: DANG MUON";
        cout << "\nThoi gian con lai: " << conLai << " ngay";
    }
    else if (conLai == 0) {
        cout << "\nTrang thai: DEN HAN TRA HOM NAY";
    }
    else {
        int quaHan = -conLai;

        cout << "\nTrang thai: QUA HAN";
        cout << "\nSo ngay qua han: " << quaHan;
        cout << "\nTien phat tam tinh: "
            << quaHan * TIEN_PHAT_MOI_NGAY << " dong";
    }
}


void danhSachMuon(PhieuMuon pm[], int soPhieu) {
    cout << "\n========== DANH SACH MUON SACH ==========\n";

    if (soPhieu == 0) {
        cout << "\nChua co phieu muon nao!";
        return;
    }

    for (int i = 0; i < soPhieu; i++) {
        cout << "\n\n----- PHIEU MUON " << i + 1 << " -----";

        hienThiTinhTrang(pm[i]);
    }
}


void traSach(Sach ds[], int soSach,
    PhieuMuon pm[], int soPhieu) {

    string MSSV, maSach;

    cout << "\n========== TRA SACH ==========\n";

    cout << "Nhap MSSV: ";
    getline(cin, MSSV);

    cout << "Nhap ma sach: ";
    getline(cin, maSach);

    int vt = -1;

    for (int i = 0; i < soPhieu; i++) {
        if (pm[i].MSSV == MSSV &&
            pm[i].maSach == maSach &&
            !pm[i].daTra) {
            vt = i;
            break;
        }
    }

    if (vt == -1) {
        cout << "\nKhong tim thay phieu muon dang hoat dong!";
        return;
    }

    int i = timSachMuon(ds, soSach, maSach);

    if (i == -1) {
        cout << "\nKhong tim thay sach trong thu vien!";
        return;
    }

    string ngayTra = ngayHienTai();

    int soNgayQuaHan = tinhSoNgay(pm[vt].hanTra, ngayTra);

    if (soNgayQuaHan > 0) {
        pm[vt].tienPhat =
            (long long)soNgayQuaHan * TIEN_PHAT_MOI_NGAY;
    }
    else {
        pm[vt].tienPhat = 0;
    }

    pm[vt].daTra = true;


    ds[i].soLuong++;

    cout << "\nTra sach thanh cong!";
    cout << "\nNgay tra: " << ngayTra;
    cout << "\nSo ngay qua han: "
        << (soNgayQuaHan > 0 ? soNgayQuaHan : 0);
    cout << "\nTien phat: "
        << pm[vt].tienPhat << " dong";
    cout << "\nSo luong sach hien tai: "
        << ds[i].soLuong;

    ghiFileMuonTra(pm, soPhieu);
}

#endif
