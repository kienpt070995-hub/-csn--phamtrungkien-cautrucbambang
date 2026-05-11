#include <iostream>
#include <vector>
#include <list>

using namespace std;

const int TABLE_SIZE = 10;

// ================== CẤU TRÚC HÀNG HÓA ==================
struct HangHoa {
    string maHang;
    string tenHang;
    int soLuong;
};

// ================== LỚP HASH TABLE ==================
class HashTable {

private:

    vector<list<HangHoa>> table;

    // ================== HÀM BĂM ==================
    int hashFunction(string maHang) {

        int sum = 0;

        for (char c : maHang) {
            sum += c;
        }

        return sum % TABLE_SIZE;
    }

public:

    // ================== CONSTRUCTOR ==================
    HashTable() {
        table.resize(TABLE_SIZE);
    }

    // ================== THÊM HÀNG HÓA ==================
    void themHangHoa(HangHoa hh) {

        int index = hashFunction(hh.maHang);

        // Kiểm tra trùng mã hàng
        for (auto item : table[index]) {

            if (item.maHang == hh.maHang) {

                cout << "\nMa hang da ton tai!\n";

                return;
            }
        }

        table[index].push_back(hh);

        cout << "\nThem hang hoa thanh cong!\n";
    }

    // ================== XÓA HÀNG HÓA ==================
    void xoaHangHoa(string maHang) {

        int index = hashFunction(maHang);

        for (auto it = table[index].begin();
             it != table[index].end();
             ++it) {

            if (it->maHang == maHang) {

                table[index].erase(it);

                cout << "\nXoa hang hoa thanh cong!\n";

                return;
            }
        }

        cout << "\nKhong tim thay hang hoa!\n";
    }

    // ================== TÌM KIẾM ==================
    void timHangHoa(string maHang) {

        int index = hashFunction(maHang);

        for (auto item : table[index]) {

            if (item.maHang == maHang) {

                cout << "\n===== THONG TIN HANG HOA =====\n";

                cout << "Ma hang  : " << item.maHang << endl;
                cout << "Ten hang : " << item.tenHang << endl;
                cout << "So luong : " << item.soLuong << endl;

                return;
            }
        }

        cout << "\nKhong tim thay hang hoa!\n";
    }

    // ================== HIỂN THỊ DANH SÁCH ==================
    void hienThiDanhSach() {

        cout << "\n===== DANH SACH HANG HOA =====\n";

        for (int i = 0; i < TABLE_SIZE; i++) {

            cout << "\nBucket " << i << ":\n";

            if (table[i].empty()) {

                cout << "NULL\n";
            }
            else {

                for (auto item : table[i]) {

                    cout << "Ma hang  : " << item.maHang << endl;
                    cout << "Ten hang : " << item.tenHang << endl;
                    cout << "So luong : " << item.soLuong << endl;

                    cout << "----------------------\n";
                }
            }
        }
    }

    // ================== XÓA TẤT CẢ ==================
    void xoaTatCa() {

        for (int i = 0; i < TABLE_SIZE; i++) {

            table[i].clear();
        }

        cout << "\nDa xoa tat ca hang hoa!\n";
    }
};

// ================== MAIN ==================
int main() {

    HashTable ds;

    int luaChon;

    do {

        cout << "\n========== QUAN LY HANG HOA ==========\n";

        cout << "1. Them hang hoa\n";
        cout << "2. Xoa hang hoa\n";
        cout << "3. Tim kiem hang hoa\n";
        cout << "4. Hien thi danh sach\n";
        cout << "5. Xoa tat ca hang hoa\n";
        cout << "0. Thoat\n";

        cout << "\nNhap lua chon: ";
        cin >> luaChon;

        switch (luaChon) {

        // ================== THÊM ==================
        case 1: {

            HangHoa hh;

            cout << "\nNhap ma hang: ";
            cin >> hh.maHang;

            cin.ignore();

            cout << "Nhap ten hang: ";
            getline(cin, hh.tenHang);

            cout << "Nhap so luong: ";
            cin >> hh.soLuong;

            ds.themHangHoa(hh);

            break;
        }

        // ================== XÓA ==================
        case 2: {

            string maHang;

            cout << "\nNhap ma hang can xoa: ";
            cin >> maHang;

            ds.xoaHangHoa(maHang);

            break;
        }

        // ================== TÌM KIẾM ==================
        case 3: {

            string maHang;

            cout << "\nNhap ma hang can tim: ";
            cin >> maHang;

            ds.timHangHoa(maHang);

            break;
        }

        // ================== HIỂN THỊ ==================
        case 4: {

            ds.hienThiDanhSach();

            break;
        }

        // ================== XÓA TẤT CẢ ==================
        case 5: {

            ds.xoaTatCa();

            break;
        }

        // ================== THOÁT ==================
        case 0: {

            cout << "\nThoat chuong trinh!\n";

            break;
        }

        default:

            cout << "\nLua chon khong hop le!\n";
        }

    } while (luaChon != 0);

    return 0;
}
