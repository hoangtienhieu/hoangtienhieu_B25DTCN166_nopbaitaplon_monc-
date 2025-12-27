#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class IEntity {
public:
    virtual void input() = 0;       
    virtual void display() = 0;      
    virtual string getId() = 0;       
    virtual string getType() = 0;     
    virtual ~IEntity() {}
};

class Classroom : public IEntity {
private:
    string maLop, tenLop, chuyenNganh, phanLoai; 
public:
    void input() {
        cout << "Nhap ma lop: "; cin >> maLop;
        cout << "Nhap ten lop: "; cin.ignore(); getline(cin, tenLop);
        cout << "Chuyen nganh: "; getline(cin, chuyenNganh);
        cout << "Phan loai (CNTT/Ngoai ngu): "; getline(cin, phanLoai);
    }
    void display() {
        cout << "[LOP] ID: " << left << setw(8) << maLop << " | Ten: " << setw(15) << tenLop 
             << " | Nganh: " << setw(12) << chuyenNganh << " | Loai: " << phanLoai << endl;
    }
    string getId() { return maLop; }
    string getType() { return "Classroom"; }
};

class Student : public IEntity {
private:
    string maSV, tenSV, ngaySinh, email, sdt; 
public:
    void input() {
        cout << "Nhap ma sinh vien: "; cin >> maSV;
        cout << "Nhap ten sinh vien: "; cin.ignore(); getline(cin, tenSV);
        cout << "Ngay sinh: "; getline(cin, ngaySinh);
        cout << "Email: "; getline(cin, email);
        cout << "So dien thoai: "; getline(cin, sdt);
    }
    void display() {
        cout << "[SV ] ID: " << left << setw(8) << maSV << " | Ten: " << setw(15) << tenSV 
             << " | Ngay sinh: " << setw(12) << ngaySinh << " | Email: " << email << endl;
    }
    string getId() { return maSV; }
    string getType() { return "Student"; }
};

class RikkeiManager {
private:
    vector<IEntity*> database;

public:
    void addEntry(IEntity* item) {
        item->input();
        database.push_back(item);
        cout << "=> Them moi thanh cong!\n";
    }

    void showList(string type) {
        bool found = false;
        cout << "\n--- DANH SACH " << (type == "Student" ? "SINH VIEN" : "LOP HOC") << " ---\n";
        for (size_t i = 0; i < database.size(); ++i) {
            if (database[i]->getType() == type) {
                database[i]->display();
                found = true;
            }
        }
        if (!found) cout << "(!) Danh sach dang trong.\n";
    }

    void deleteById(string type) {
        string id;
        cout << "Nhap ma can xoa: "; cin >> id;
        for (size_t i = 0; i < database.size(); ++i) {
            if (database[i]->getType() == type && database[i]->getId() == id) {
                delete database[i];
                database.erase(database.begin() + i);
                cout << "=> Da xoa thanh cong!\n";
                return;
            }
        }
        cout << "(!) Khong tim thay ma phu hop.\n";
    }

    void updateById(string type) {
        string id;
        cout << "Nhap ma can cap nhat: "; cin >> id;
        for (size_t i = 0; i < database.size(); ++i) {
            if (database[i]->getType() == type && database[i]->getId() == id) {
                cout << "Nhap thong tin moi:\n";
                database[i]->input();
                cout << "=> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "(!) Khong tim thay ma phu hop.\n";
    }

    ~RikkeiManager() {
        for (size_t i = 0; i < database.size(); ++i) delete database[i];
    }
};

int main() {
    RikkeiManager manager;
    int choice, sub;

    do {
        cout << "\n========== RIKKEI EDU SYSTEM ==========\n";
        cout << "1. Quan ly Lop hoc\n";
        cout << "2. Quan ly Sinh vien\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "Chon chuc nang: "; cin >> choice;

        if (choice == 1 || choice == 2) {
            string currentType = (choice == 1) ? "Classroom" : "Student";
            do {
                cout << "\n--- MENU " << (choice == 1 ? "LOP HOC" : "SINH VIEN") << " ---\n";
                cout << "1. Hien thi danh sach\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Quay lai\nChon: ";
                cin >> sub;
                switch (sub) {
                    case 1: manager.showList(currentType); break;
                    case 2: 
                        if (choice == 1) manager.addEntry(new Classroom());
                        else manager.addEntry(new Student());
                        break;
                    case 3: manager.deleteById(currentType); break;
                    case 4: manager.updateById(currentType); break;
                }
            } while (sub != 0);
        }
    } while (choice != 0);

    return 0;
}

