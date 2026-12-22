#include "mll.h"
#include <limits>

void isiDataContoh(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    // 3 Postingan (Parent)
    insertParent(LP, {"P1", "Liburan di Bali", 120});
    insertParent(LP, {"P2", "Tips belajar C++", 85});
    insertParent(LP, {"P3", "Menu sarapan", 40});

    // 4 Komentar (Child)
    insertChild(LC, {"K1", "andi", "Keren banget!", 5});
    insertChild(LC, {"K2", "budi", "Terima kasih infonya", 3});
    insertChild(LC, {"K3", "citra", "Mantap", 1});
    insertChild(LC, {"K4", "dina", "Mau ikut dong", 0});

    // 4 Relasi (M ke N: P3 tanpa komentar, K4 tanpa postingan, K3 ke P1 dan P2)
    insertRelasi(LR, findParent(LP, "P1"), findChild(LC, "K1"), "01-12-2026");
    insertRelasi(LR, findParent(LP, "P1"), findChild(LC, "K3"), "02-12-2026");
    insertRelasi(LR, findParent(LP, "P2"), findChild(LC, "K2"), "03-12-2026");
    insertRelasi(LR, findParent(LP, "P2"), findChild(LC, "K3"), "04-12-2026");
}

void tampilkanMenu() {
    cout << "\n=========================================\n";
    cout << "   PENGELOLAAN POSTINGAN & KOMENTAR\n";
    cout << "=========================================\n";
    cout << " 1. Insert data postingan\n";
    cout << " 2. Insert data komentar\n";
    cout << " 3. Insert relasi\n";
    cout << " 4. Delete postingan\n";
    cout << " 5. Delete komentar\n";
    cout << " 6. Delete relasi\n";
    cout << " 7. Find postingan\n";
    cout << " 8. Find komentar\n";
    cout << " 9. Cek relasi postingan dan komentar\n";
    cout << "10. Show semua postingan\n";
    cout << "11. Show semua komentar\n";
    cout << "12. Show komentar dari postingan tertentu\n";
    cout << "13. Show postingan dari komentar tertentu\n";
    cout << "14. Show setiap postingan beserta komentarnya\n";
    cout << "15. Show setiap komentar beserta postingannya\n";
    cout << "16. Count komentar dari postingan tertentu\n";
    cout << "17. Count postingan dari komentar tertentu\n";
    cout << "18. Count komentar tanpa postingan\n";
    cout << "19. Count postingan tanpa komentar\n";
    cout << "20. Edit relasi\n";
    cout << " 0. Keluar\n";
    cout << "-----------------------------------------\n";
    cout << "Pilihan: ";
}

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;
    createList(LP, LC, LR);
    isiDataContoh(LP, LC, LR);

    int pilihan;
    do {
        tampilkanMenu();
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid!\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            Postingan p;
            cout << "ID Postingan : "; getline(cin, p.id);
            cout << "Caption      : "; getline(cin, p.caption);
            cout << "Jumlah Likes : "; cin >> p.likes;
            if (insertParent(LP, p)) cout << "Postingan berhasil ditambahkan.\n";
            else cout << "Gagal! ID postingan sudah ada.\n";
        } else if (pilihan == 2) {
            Komentar k;
            cout << "ID Komentar  : "; getline(cin, k.id);
            cout << "Username     : "; getline(cin, k.username);
            cout << "Isi Komentar : "; getline(cin, k.isi);
            cout << "Jumlah Likes : "; cin >> k.likes;
            if (insertChild(LC, k)) cout << "Komentar berhasil ditambahkan.\n";
            else cout << "Gagal! ID komentar sudah ada.\n";
        } else if (pilihan == 3) {
            string idP, idC, tgl;
            cout << "ID Postingan       : "; getline(cin, idP);
            cout << "ID Komentar        : "; getline(cin, idC);
            cout << "Tanggal (DD-MM-YY) : "; getline(cin, tgl);
            ElmParent *p = findParent(LP, idP);
            ElmChild *c = findChild(LC, idC);
            if (insertRelasi(LR, p, c, tgl)) cout << "Relasi berhasil ditambahkan.\n";
            else cout << "Gagal! ID tidak ditemukan atau relasi sudah ada.\n";
        } else if (pilihan == 4) {
            string idP;
            cout << "ID Postingan yang dihapus: "; getline(cin, idP);
            if (deleteParent(LP, LR, idP)) cout << "Postingan & relasinya berhasil dihapus.\n";
            else cout << "Postingan tidak ditemukan.\n";
        } else if (pilihan == 5) {
            string idC;
            cout << "ID Komentar yang dihapus: "; getline(cin, idC);
            if (deleteChild(LC, LR, idC)) cout << "Komentar & relasinya berhasil dihapus.\n";
            else cout << "Komentar tidak ditemukan.\n";
        } else if (pilihan == 6) {
            string idP, idC;
            cout << "ID Postingan: "; getline(cin, idP);
            cout << "ID Komentar : "; getline(cin, idC);
            if (deleteRelasi(LR, findParent(LP, idP), findChild(LC, idC)))
                cout << "Relasi berhasil dihapus.\n";
            else cout << "Relasi tidak ditemukan.\n";
        } else if (pilihan == 7) {
            string idP;
            cout << "ID Postingan: "; getline(cin, idP);
            ElmParent *p = findParent(LP, idP);
            if (p != nullptr) printPostingan(p);
            else cout << "Postingan tidak ditemukan.\n";
        } else if (pilihan == 8) {
            string idC;
            cout << "ID Komentar: "; getline(cin, idC);
            ElmChild *c = findChild(LC, idC);
            if (c != nullptr) printKomentar(c);
            else cout << "Komentar tidak ditemukan.\n";
        } else if (pilihan == 9) {
            string idP, idC;
            cout << "ID Postingan: "; getline(cin, idP);
            cout << "ID Komentar : "; getline(cin, idC);
            ElmRelasi *r = findRelasi(LR, findParent(LP, idP), findChild(LC, idC));
            if (r != nullptr) cout << "Relasi ditemukan! Tanggal: " << r->tanggal << "\n";
            else cout << "Relasi tidak ditemukan.\n";
        } else if (pilihan == 10) {
            showAllParent(LP);
        } else if (pilihan == 11) {
            showAllChild(LC);
        } else if (pilihan == 12) {
            string idP;
            cout << "ID Postingan: "; getline(cin, idP);
            ElmParent *p = findParent(LP, idP);
            if (p != nullptr) {
                printPostingan(p);
                showChildDariParent(LR, p);
            } else cout << "Postingan tidak ditemukan.\n";
        } else if (pilihan == 13) {
            string idC;
            cout << "ID Komentar: "; getline(cin, idC);
            ElmChild *c = findChild(LC, idC);
            if (c != nullptr) {
                printKomentar(c);
                showParentDariChild(LR, c);
            } else cout << "Komentar tidak ditemukan.\n";
        } else if (pilihan == 14) {
            showParentBesertaChild(LP, LR);
        } else if (pilihan == 15) {
            showChildBesertaParent(LC, LR);
        } else if (pilihan == 16) {
            string idP;
            cout << "ID Postingan: "; getline(cin, idP);
            ElmParent *p = findParent(LP, idP);
            if (p != nullptr) cout << "Jumlah komentar: " << countChildDariParent(LR, p) << "\n";
            else cout << "Postingan tidak ditemukan.\n";
        } else if (pilihan == 17) {
            string idC;
            cout << "ID Komentar: "; getline(cin, idC);
            ElmChild *c = findChild(LC, idC);
            if (c != nullptr) cout << "Jumlah postingan: " << countParentDariChild(LR, c) << "\n";
            else cout << "Komentar tidak ditemukan.\n";
        } else if (pilihan == 18) {
            cout << "Jumlah komentar tanpa postingan: " << countChildTanpaParent(LC, LR) << "\n";
        } else if (pilihan == 19) {
            cout << "Jumlah postingan tanpa komentar: " << countParentTanpaChild(LP, LR) << "\n";
        } else if (pilihan == 20) {
            int mode;
            cout << "1. Ganti komentar pada relasi\n";
            cout << "2. Ganti postingan pada relasi\n";
            cout << "Pilih: "; cin >> mode;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (mode == 1) {
                string idP, idLama, idBaru;
                cout << "ID Postingan    : "; getline(cin, idP);
                cout << "ID Komentar Lama: "; getline(cin, idLama);
                cout << "ID Komentar Baru: "; getline(cin, idBaru);
                if (gantiChild(LR, findParent(LP, idP), findChild(LC, idLama), findChild(LC, idBaru)))
                    cout << "Relasi berhasil diubah.\n";
                else cout << "Gagal mengubah relasi (cek ID atau relasi ganda).\n";
            } else if (mode == 2) {
                string idC, idLama, idBaru;
                cout << "ID Komentar      : "; getline(cin, idC);
                cout << "ID Postingan Lama: "; getline(cin, idLama);
                cout << "ID Postingan Baru: "; getline(cin, idBaru);
                if (gantiParent(LR, findChild(LC, idC), findParent(LP, idLama), findParent(LP, idBaru)))
                    cout << "Relasi berhasil diubah.\n";
                else cout << "Gagal mengubah relasi (cek ID atau relasi ganda).\n";
            } else {
                cout << "Pilihan tidak valid.\n";
            }
        } else if (pilihan == 0) {
            hapusSemua(LP, LC, LR);
            cout << "Memori dibersihkan. Program selesai.\n";
        } else {
            cout << "Menu tidak ada.\n";
        }
    } while (pilihan != 0);

    return 0;
}