#include "parent.h"
#include "child.h"
#include "relasi.h"
#include <limits>

void isiDataContoh(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    insertParent(LP, {"P1", "Liburan di Bali", 120});
    insertParent(LP, {"P2", "Tips belajar C++", 85});
    insertParent(LP, {"P3", "Menu sarapan", 40});

    insertChild(LC, {"K1", "andi", "Keren banget!", 5});
    insertChild(LC, {"K2", "budi", "Terima kasih infonya", 3});
    insertChild(LC, {"K3", "citra", "Mantap", 1});
    insertChild(LC, {"K4", "dina", "Mau ikut dong", 0});

    insertRelasi(LR, findParent(LP, "P1"), findChild(LC, "K1"), "01-12-2026");
    insertRelasi(LR, findParent(LP, "P1"), findChild(LC, "K3"), "02-12-2026");
    insertRelasi(LR, findParent(LP, "P2"), findChild(LC, "K2"), "03-12-2026");
    insertRelasi(LR, findParent(LP, "P2"), findChild(LC, "K3"), "04-12-2026");
}

int inputPilihan() {
    int p;
    if (!(cin >> p)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return p;
}

void menuPostingan(ListParent &LP, ListRelasi &LR) {
    int sub;
    do {
        cout << "\n--- KELOLA POSTINGAN (PARENT) ---\n";
        cout << "1. Insert postingan\n";
        cout << "2. Delete postingan\n";
        cout << "3. Find postingan\n";
        cout << "4. Show semua postingan\n";
        cout << "5. Show setiap postingan beserta komentarnya\n";
        cout << "6. Show komentar dari postingan tertentu\n";
        cout << "7. Count komentar dari postingan tertentu\n";
        cout << "8. Count postingan tanpa komentar\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilihan: ";
        sub = inputPilihan();

        switch (sub) {
            case 1: {
                Postingan p;
                cout << "ID Postingan : "; getline(cin, p.id);
                cout << "Caption      : "; getline(cin, p.caption);
                cout << "Jumlah Likes : "; cin >> p.likes;
                if (insertParent(LP, p)) cout << "Postingan berhasil ditambahkan.\n";
                else cout << "Gagal! ID postingan sudah ada.\n";
                break;
            }
            case 2: {
                string idP;
                cout << "ID Postingan yang dihapus: "; getline(cin, idP);
                if (deleteParent(LP, LR, idP)) cout << "Postingan & relasinya berhasil dihapus.\n";
                else cout << "Postingan tidak ditemukan.\n";
                break;
            }
            case 3: {
                string idP;
                cout << "ID Postingan: "; getline(cin, idP);
                ElmParent *p = findParent(LP, idP);
                if (p != nullptr) printPostingan(p);
                else cout << "Postingan tidak ditemukan.\n";
                break;
            }
            case 4:
                showAllParent(LP);
                break;
            case 5:
                showParentBesertaChild(LP, LR);
                break;
            case 6: {
                string idP;
                cout << "ID Postingan: "; getline(cin, idP);
                ElmParent *p = findParent(LP, idP);
                if (p != nullptr) {
                    printPostingan(p);
                    showChildDariParent(LR, p);
                } else cout << "Postingan tidak ditemukan.\n";
                break;
            }
            case 7: {
                string idP;
                cout << "ID Postingan: "; getline(cin, idP);
                ElmParent *p = findParent(LP, idP);
                if (p != nullptr) cout << "Jumlah komentar: " << countChildDariParent(LR, p) << "\n";
                else cout << "Postingan tidak ditemukan.\n";
                break;
            }
            case 8:
                cout << "Jumlah postingan tanpa komentar: " << countParentTanpaChild(LP, LR) << "\n";
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                break;
        }
    } while (sub != 0);
}

void menuKomentar(ListChild &LC, ListRelasi &LR) {
    int sub;
    do {
        cout << "\n--- KELOLA KOMENTAR (CHILD) ---\n";
        cout << "1. Insert komentar\n";
        cout << "2. Delete komentar\n";
        cout << "3. Find komentar\n";
        cout << "4. Show semua komentar\n";
        cout << "5. Show setiap komentar beserta postingannya\n";
        cout << "6. Show postingan dari komentar tertentu\n";
        cout << "7. Count postingan dari komentar tertentu\n";
        cout << "8. Count komentar tanpa postingan\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilihan: ";
        sub = inputPilihan();

        switch (sub) {
            case 1: {
                Komentar k;
                cout << "ID Komentar  : "; getline(cin, k.id);
                cout << "Username     : "; getline(cin, k.username);
                cout << "Isi Komentar : "; getline(cin, k.isi);
                cout << "Jumlah Likes : "; cin >> k.likes;
                if (insertChild(LC, k)) cout << "Komentar berhasil ditambahkan.\n";
                else cout << "Gagal! ID komentar sudah ada.\n";
                break;
            }
            case 2: {
                string idC;
                cout << "ID Komentar yang dihapus: "; getline(cin, idC);
                if (deleteChild(LC, LR, idC)) cout << "Komentar & relasinya berhasil dihapus.\n";
                else cout << "Komentar tidak ditemukan.\n";
                break;
            }
            case 3: {
                string idC;
                cout << "ID Komentar: "; getline(cin, idC);
                ElmChild *c = findChild(LC, idC);
                if (c != nullptr) printKomentar(c);
                else cout << "Komentar tidak ditemukan.\n";
                break;
            }
            case 4:
                showAllChild(LC);
                break;
            case 5:
                showChildBesertaParent(LC, LR);
                break;
            case 6: {
                string idC;
                cout << "ID Komentar: "; getline(cin, idC);
                ElmChild *c = findChild(LC, idC);
                if (c != nullptr) {
                    printKomentar(c);
                    showParentDariChild(LR, c);
                } else cout << "Komentar tidak ditemukan.\n";
                break;
            }
            case 7: {
                string idC;
                cout << "ID Komentar: "; getline(cin, idC);
                ElmChild *c = findChild(LC, idC);
                if (c != nullptr) cout << "Jumlah postingan: " << countParentDariChild(LR, c) << "\n";
                else cout << "Komentar tidak ditemukan.\n";
                break;
            }
            case 8:
                cout << "Jumlah komentar tanpa postingan: " << countChildTanpaParent(LC, LR) << "\n";
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                break;
        }
    } while (sub != 0);
}

void menuRelasi(const ListParent &LP, const ListChild &LC, ListRelasi &LR) {
    int sub;
    do {
        cout << "\n--- KELOLA RELASI ---\n";
        cout << "1. Insert relasi\n";
        cout << "2. Delete relasi\n";
        cout << "3. Cek relasi postingan dan komentar\n";
        cout << "4. Edit relasi (ganti komentar pada relasi)\n";
        cout << "5. Edit relasi (ganti postingan pada relasi)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilihan: ";
        sub = inputPilihan();

        switch (sub) {
            case 1: {
                string idP, idC, tgl;
                cout << "ID Postingan       : "; getline(cin, idP);
                cout << "ID Komentar        : "; getline(cin, idC);
                cout << "Tanggal (DD-MM-YY) : "; getline(cin, tgl);
                if (insertRelasi(LR, findParent(LP, idP), findChild(LC, idC), tgl))
                    cout << "Relasi berhasil ditambahkan.\n";
                else cout << "Gagal! ID tidak ditemukan atau relasi sudah ada.\n";
                break;
            }
            case 2: {
                string idP, idC;
                cout << "ID Postingan: "; getline(cin, idP);
                cout << "ID Komentar : "; getline(cin, idC);
                if (deleteRelasi(LR, findParent(LP, idP), findChild(LC, idC)))
                    cout << "Relasi berhasil dihapus.\n";
                else cout << "Relasi tidak ditemukan.\n";
                break;
            }
            case 3: {
                string idP, idC;
                cout << "ID Postingan: "; getline(cin, idP);
                cout << "ID Komentar : "; getline(cin, idC);
                ElmRelasi *r = findRelasi(LR, findParent(LP, idP), findChild(LC, idC));
                if (r != nullptr) cout << "Relasi ditemukan! Tanggal: " << r->tanggal << "\n";
                else cout << "Relasi tidak ditemukan.\n";
                break;
            }
            case 4: {
                string idP, idLama, idBaru;
                cout << "ID Postingan    : "; getline(cin, idP);
                cout << "ID Komentar Lama: "; getline(cin, idLama);
                cout << "ID Komentar Baru: "; getline(cin, idBaru);
                if (gantiChild(LR, findParent(LP, idP), findChild(LC, idLama), findChild(LC, idBaru)))
                    cout << "Relasi berhasil diubah.\n";
                else cout << "Gagal mengubah relasi (cek ID atau relasi ganda).\n";
                break;
            }
            case 5: {
                string idC, idLama, idBaru;
                cout << "ID Komentar      : "; getline(cin, idC);
                cout << "ID Postingan Lama: "; getline(cin, idLama);
                cout << "ID Postingan Baru: "; getline(cin, idBaru);
                if (gantiParent(LR, findChild(LC, idC), findParent(LP, idLama), findParent(LP, idBaru)))
                    cout << "Relasi berhasil diubah.\n";
                else cout << "Gagal mengubah relasi (cek ID atau relasi ganda).\n";
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                break;
        }
    } while (sub != 0);
}

void tampilkanMenuUtama() {
    cout << "\n=========================================\n";
    cout << "   PENGELOLAAN POSTINGAN & KOMENTAR\n";
    cout << "=========================================\n";
    cout << "1. Kelola Postingan (Parent)\n";
    cout << "2. Kelola Komentar (Child)\n";
    cout << "3. Kelola Relasi\n";
    cout << "0. Keluar\n";
    cout << "-----------------------------------------\n";
    cout << "Pilihan: ";
}

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;
    createListParent(LP);
    createListChild(LC);
    createListRelasi(LR);
    isiDataContoh(LP, LC, LR);

    int pilihan;
    do {
        tampilkanMenuUtama();
        pilihan = inputPilihan();

        switch (pilihan) {
            case 1: menuPostingan(LP, LR); break;
            case 2: menuKomentar(LC, LR); break;
            case 3: menuRelasi(LP, LC, LR); break;
            case 0:
                hapusSemua(LP, LC, LR);
                cout << "Memori dibersihkan. Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}