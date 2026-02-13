#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <queue>
#include <iomanip>

using namespace std;

struct User {
    string nama;
    string username;
    string password;
    string alamat;
    string email;
    string noTelp;
    bool isMember;
};

struct Album {
    string name;
    string jenis;
    double harga;
    int stok;
    string status;
};

struct CartItem {
    string name;
    int kuantitas;
    double harga;
};

struct Order {
    int orderID;
    string username;
    Album album;
    int kuantitas;
    double totalHarga;
    string status;
};

void mainMenu();
void menuOperator();
void displayAlbums();

// Global Variables
vector<User> users;
vector<User>::iterator currentUser = users.end();
vector<Album> albums;
vector<Order> orders;
vector<Order> orderHistory;
vector<CartItem> cart;
queue<string> orderQueue;

struct NodeAlbum {
    Album data;
    NodeAlbum* prev;
    NodeAlbum* next;
};

NodeAlbum* head = NULL;
NodeAlbum* tail = NULL;

// Fungsi Utility
void saveUsersToFile() {
    ofstream file("users.txt");
    for (const auto &user : users) {
        file << user.nama << ";"
             << user.username << ";"
             << user.password << ";"
             << user.alamat << ";"
             << user.email << ";"
             << user.noTelp << ";"
             << user.isMember << "\n";
    }
    file.close();
}
void loadUsersFromFile() {
    ifstream file("users.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        User user;
        getline(ss, user.nama, ';');
        getline(ss, user.username, ';');
        getline(ss, user.password, ';');
        getline(ss, user.alamat, ';');
        getline(ss, user.email, ';');
        getline(ss, user.noTelp, ';');
        ss >> user.isMember;
        users.push_back(user);
    }
    file.close();
}

void saveAlbumsToFile() {
    ofstream file("album.txt");
    NodeAlbum* current = head;
    while (current != NULL) {
        file << current->data.name << ";"
             << current->data.jenis << ";"
             << current->data.harga << ";"
             << current->data.stok << ";"
             << current->data.status << "\n";
        current = current->next;
    }
    file.close();
}

void loadAlbumsFromFile() {
    ifstream file("album.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name, jenis, status;
        float harga;
        int stok;

        getline(ss, name, ';');
        getline(ss, jenis, ';');
        ss >> harga;
        ss.ignore();
        ss >> stok;
        ss.ignore();
        getline(ss, status);

        // Tambahkan album ke dalam linked list
        NodeAlbum* pBaru = new NodeAlbum;
        pBaru->data.name = name;
        pBaru->data.jenis = jenis;
        pBaru->data.harga = harga;
        pBaru->data.stok = stok;
        pBaru->data.status = status;
        pBaru->prev = NULL;
        pBaru->next = NULL;

        if (head == NULL) {
            head = tail = pBaru;
        } else {
            tail->next = pBaru;
            pBaru->prev = tail;
            tail = pBaru;
        }
    }
    file.close();
}


// Fungsi Login dan Registrasi
void login() {
    string username, password;
    cout << endl;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->username == username && it->password == password) {
            currentUser = it;
            cout << "Login berhasil!\n";
            if (username == "operator") {
                system("Pause");
                system("CLS");
                menuOperator();
            } else {
                system("Pause");
                system("CLS");
                mainMenu();
            }
            return;
        }
    }
    cout << "Username atau password salah!\n";
    system("PAUSE");
    system("CLS");
}

void registerUser() {
    User newUser;
    cout << "\n=== Registrasi Pengguna Baru ===\n";
    cout << "Nama Lengkap: ";
    cin.ignore();
    getline(cin, newUser.nama);

    cout << "Username: ";
    getline(cin, newUser.username);

    cout << "Password: ";
    getline(cin, newUser.password);

    cout << "Alamat: ";
    getline(cin, newUser.alamat);

    cout << "Email: ";
    getline(cin, newUser.email);

    cout << "Nomor Telepon: ";
    getline(cin, newUser.noTelp);

    newUser.isMember = false;
    users.push_back(newUser);
    saveUsersToFile();

    cout << "Registrasi berhasil!\n";
    system("PAUSE");
    system("CLS");
}

void tambahAlbum() {
    NodeAlbum* pBaru = new NodeAlbum;
    cout << "\n=== Tambah Album Baru ===\n";
    cout << "Nama Album: ";
    cin.ignore();
    getline(cin, pBaru->data.name);
    cout << "Jenis Album: ";
    getline(cin, pBaru->data.jenis);
    cout << "Harga: ";
    cin >> pBaru->data.harga;
    cout << "Stok: ";
    cin >> pBaru->data.stok;
    pBaru->data.status = "Available";
    pBaru->prev = NULL;
    pBaru->next = NULL;

    if (head == NULL) {
        // List kosong
        head = tail = pBaru;
    } else {
        // Tambahkan ke akhir
        tail->next = pBaru;
        pBaru->prev = tail;
        tail = pBaru;
    }
        saveAlbumsToFile();
    cout << "Album berhasil ditambahkan!\n";
    system("PAUSE");
    system("CLS");
}

void updateAlbum() {
    NodeAlbum* pBantu = head;
    if (pBantu == NULL) {
        cout << "Belum ada album yang tersedia.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    displayAlbums();

    int index;
    cout << "\nMasukkan nomor album yang ingin diupdate: ";
    cin >> index;

    int currentIndex = 1;

    while (pBantu != NULL && currentIndex < index) {
        pBantu = pBantu->next;
        currentIndex++;
    }

    if (pBantu == NULL) {
        cout << "Nomor album tidak valid.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    cout << "\n--- Update Album ---\n";
    cout << "Nama Album saat ini  : " << pBantu->data.name << endl;
    cout << "Jenis Album saat ini : " << pBantu->data.jenis << endl;
    cout << "Harga Album saat ini : " << pBantu->data.harga << endl;
    cout << "Stok Album saat ini  : " << pBantu->data.stok << endl;
    cout << "Status Album saat ini: " << pBantu->data.status << endl;

    string newName, newJenis, newStatus;
    float newHarga;
    int newStok;

    cin.ignore();
    cout << "\nMasukkan data baru (tekan ENTER untuk melewati):\n";
    cout << "Nama Album baru      : ";
    getline(cin, newName);
    if (!newName.empty()) {
        pBantu->data.name = newName;
    }

    cout << "Jenis Album baru     : ";
    getline(cin, newJenis);
    if (!newJenis.empty()) {
        pBantu->data.jenis = newJenis;
    }

    cout << "Harga Album baru     : ";
    string hargaInput;
    getline(cin, hargaInput);
    if (!hargaInput.empty()) {
        newHarga = stof(hargaInput);
        pBantu->data.harga = newHarga;
    }

    cout << "Stok Album baru      : ";
    string stokInput;
    getline(cin, stokInput);
    if (!stokInput.empty()) {
        newStok = stoi(stokInput);
        pBantu->data.stok = newStok;
    }

    cout << "Status Album baru    : ";
    getline(cin, newStatus);
    if (!newStatus.empty()) {
        pBantu->data.status = newStatus;
    }
    saveAlbumsToFile();
    cout << "\nData album berhasil diperbarui.\n";
    system("PAUSE");
    system("CLS");
}

void hapusAlbum() {
    displayAlbums();
    cout << "Pilih nomor album yang ingin dihapus (0 untuk batal): ";
    int choice;
    cin >> choice;

    if (choice <= 0) {
        cout << "Penghapusan dibatalkan.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    NodeAlbum* pBantu = head;
    int index = 1;

    while (pBantu != NULL && index < choice) {
        pBantu = pBantu->next;
        index++;
    }

    if (pBantu == NULL) {
        cout << "Nomor album tidak valid!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    if (pBantu == head && pBantu == tail) {
        head = tail = NULL;
    } else if (pBantu == head) {
        head = head->next;
        head->prev = NULL;
    } else if (pBantu == tail) {
        tail = tail->prev;
        tail->next = NULL;
    } else {
        pBantu->prev->next = pBantu->next;
        pBantu->next->prev = pBantu->prev;
    }
    delete pBantu;
    saveAlbumsToFile();
    cout << "Album berhasil dihapus!\n";
    system("PAUSE");
    system("CLS");
}

void dataPenjualan() {
    cout << "\n=== Data Penjualan ===\n";
    if (orderHistory.empty()) {
        cout << "Belum ada penjualan.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    cout << left << setw(10) << "Order ID"
         << setw(15) << "Username"
         << setw(20) << "Album"
         << setw(10) << "Jumlah"
         << setw(15) << "Total Harga"
         << setw(15) << "Status" << endl;
    cout << string(85, '-') << endl;

    for (const auto &order : orderHistory) {
        cout << left << setw(10) << order.orderID
             << setw(15) << order.username
             << setw(20) << order.album.name
             << setw(10) << order.kuantitas
             << "Rp" << setw(13) << fixed << setprecision(0) << order.totalHarga
             << setw(15) << order.status << "\n";
    }
    cout << string(85, '-') << endl;
    system("PAUSE");
    system("CLS");
}


void kirimPesanan() {
    cout << "\n=== Data Pemesanan ===\n";
    if (orderHistory.empty()) {
        cout << "Tidak ada pesanan untuk dikirim.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    bool adaPesananPending = false;
    for (auto &order : orderHistory) {
        if (order.status == "Pending") {
            cout << "Order ID: " << order.orderID
                 << " | Username: " << order.username
                 << " | Album: " << order.album.name
                 << " | Jumlah: " << order.kuantitas
                 << " | Total Harga: Rp" << fixed << setprecision(0) << order.totalHarga
                 << " | Status: " << order.status << "\n";

            adaPesananPending = true;
        }
    }

    if (!adaPesananPending) {
        cout << "Tidak ada pesanan berstatus Pending.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    cout << "\nMasukkan Order ID untuk dikirim (0 untuk batal): ";
    int orderID;
    cin >> orderID;

    if (orderID == 0) {
        cout << "Pengiriman dibatalkan.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    for (auto &order : orderHistory) {
        if (order.orderID == orderID && order.status == "Pending") {
            order.status = "Dikirim";
            cout << "Pesanan Order ID " << orderID << " telah dikirim.\n";
            system("PAUSE");
            system("CLS");
            return;
        }
    }

    cout << "Order ID tidak valid atau sudah dikirim.\n";
    system("PAUSE");
    system("CLS");
}


void dataKostumer() {
    cout << "\n=== Data Kostumer ===\n";
    for (const auto &user : users) {
        cout << "Nama: " << user.nama << "\n"
             << "Username: " << user.username << "\n"
             << "Email: " << user.email << "\n"
             << "No. Telepon: " << user.noTelp << "\n"
             << "Membership: " << (user.isMember ? "Ya" : "Tidak") << "\n\n";
    }
}

void menuOperator() {
    int choice;
    do {
        cout << endl;
        cout << "=== Menu Operator ===\n";
        cout << "1. Data Album\n";
        cout << "2. Data Penjualan\n";
        cout << "3. Data Kostumer\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> choice;
        system("Pause");
        system("CLS");
        switch (choice) {
            case 1: {
                int albumChoice;
                do {
                    cout << "\n=== Data Album ===\n";
                    cout << "1. Tampilkan Album\n";
                    cout << "2. Tambah Album\n";
                    cout << "3. Update Album\n";
                    cout << "4. Hapus Album\n";
                    cout << "0. Kembali\n";
                    cout << "Pilih: ";
                    cin >> albumChoice;
                    system("Pause");
                    system("CLS");
                    switch (albumChoice) {
                        case 1: displayAlbums(); break;
                        case 2: tambahAlbum(); break;
                        case 3: updateAlbum(); break;
                        case 4: hapusAlbum(); break;
                    }
                } while (albumChoice != 0);
                break;
            }
            case 2: {
                int penjualanChoice;
                do {
                    cout << "\n=== Data Penjualan ===\n";
                    cout << "1. Lihat Penjualan\n";
                    cout << "2. Kirim Pesanan\n";
                    cout << "0. Kembali\n";
                    cout << "Pilih: ";
                    cin >> penjualanChoice;
                    system("Pause");
                    system("CLS");
                    switch (penjualanChoice) {
                        case 1: dataPenjualan(); break;
                        case 2: kirimPesanan(); break;
                    }
                } while (penjualanChoice != 0);
                break;
            }
            case 3:
                dataKostumer();
                system("PAUSE");
                system("CLS");
                break;
        }
    } while (choice != 0);
}

void aboutMe() {
    if (currentUser == users.end()) {
        cout << "Anda belum login!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    int choice;
    do {
        cout << "\n=== Tentang Saya ===\n";
        cout << "Nama: " << currentUser->nama << "\n";
        cout << "Username: " << currentUser->username << "\n";
        cout << "Email: " << currentUser->email << "\n";
        cout << "Alamat: " << currentUser->alamat << "\n";
        cout << "No. Telepon: " << currentUser->noTelp << "\n";
        cout << "Status Membership: "
             << (currentUser->isMember ? "Anggota" : "Bukan Anggota") << "\n\n";

        cout << "1. Ubah Data Pribadi\n";
        cout << "2. Gabung Membership\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> choice;
        system("Pause");
        system("CLS");
        switch (choice) {
            case 1: {
                cout << "\n=== Ubah Data Pribadi ===\n";
                char confirm;
                cout << "Lanjut ubah data pribadi? (y/n): ";
                cin >> confirm;

                if (confirm == 'y' || confirm == 'Y') {
                        cout << "Nama Baru: ";
                        cin.ignore();
                        getline(cin, currentUser->nama);

                        cout << "Email Baru: ";
                        getline(cin, currentUser->email);

                        cout << "Alamat Baru: ";
                        getline(cin, currentUser->alamat);

                        cout << "Nomor Telepon Baru: ";
                        getline(cin, currentUser->noTelp);

                        saveUsersToFile();
                        cout << "Data berhasil diperbarui!\n";
                        system("PAUSE");
                        system("CLS");
                }
                else if (confirm == 'n' || confirm == 'N') {
                        cout <<"Ubah Data Pribadi dibatalkan\n";
                        system("Pause");
                        system("CLS");
                }
                else {
                        cout <<"\nPilihan tidak valid\n";
                        system("Pause");
                        system("CLS");
                    }
                break;
            }
            case 2: {
                cout << "\n=== Gabung Membership ===\n";
                if (currentUser->isMember) {
                    cout << "Anda sudah menjadi anggota membership.\n";
                    system("PAUSE");
                    system("CLS");
                } else {
                    char confirm;
                    cout << "Ingin bergabung membership? (y/n): ";
                    cin >> confirm;

                    if (confirm == 'y' || confirm == 'Y') {
                        currentUser->isMember = true;
                        saveUsersToFile();
                        cout << "Selamat! Anda sekarang anggota membership.\n";
                        system("PAUSE");
                        system("CLS");
                    }
                    else if (confirm == 'n' || confirm == 'N') {
                        cout <<"Gabung Membership dibatalkan\n";
                        system("Pause");
                        system("CLS");
                    }
                    else {
                        cout <<"\nPilihan tidak valid\n";
                        system("Pause");
                        system("CLS");
                    }
                }
                break;
            }
        }
    } while (choice != 0);
}

void displayAlbums() {
    NodeAlbum* pBantu = head;
    int index = 1;

    if (pBantu == NULL) {
        cout << left << setw(5) << "No"
         << setw(25) << "Nama Album"
         << setw(15) << "Jenis"
         << setw(15) << "Harga"
         << setw(10) << "Stok"
         << setw(15) << "Status" << endl;
        cout << string(85, '-') << endl;
        cout << "Belum ada album yang tersedia.\n";
        cout << string(85, '-') << endl;

        return;
    }

    ifstream file("coba6.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            cout << line << "\n";
        }
        file.close();
    } else {
        cout << "Tidak dapat membuka file coba6.txt.\n";
    }

    cout << "\n=== Daftar Album ===\n";
    cout << left << setw(5) << "No"
         << setw(25) << "Nama Album"
         << setw(15) << "Jenis"
         << setw(15) << "Harga"
         << setw(10) << "Stok"
         << setw(15) << "Status" << endl;
    cout << string(85, '-') << endl;

    while (pBantu != NULL) {
        cout << left << setw(5) << index++
             << setw(25) << pBantu->data.name
             << setw(15) << pBantu->data.jenis
             << "Rp" << setw(13) << fixed << setprecision(0) << pBantu->data.harga
             << setw(10) << pBantu->data.stok
             << setw(15) << pBantu->data.status << endl;

        pBantu = pBantu->next;
    }

    cout << string(85, '-') << endl;
}

// Fungsi Menambah ke Keranjang
void addToCart() {
    displayAlbums();
    cout << "Pilih nomor album yang ingin dibeli (0 untuk batal): ";
    int choice;
    cin >> choice;

    NodeAlbum* current = head;
    int index = 1;
    while (current != NULL && index < choice) {
        current = current->next;
        index++;
    }

    if (choice != 0 && choice < 0 && current == NULL) {
        cout << "Pilihan tidak valid!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    else if (choice == 0 && current == NULL) {
        cout << "Dibatalkan\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    else if (choice != 0 && current == NULL) {
        cout << "Album Belum Tersedia\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    Album& selectedAlbum = current->data;
    if (selectedAlbum.stok <= 0) {
        cout << "Album ini habis!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    int maxPurchase = currentUser->isMember ? 18 : 2;
    int kuantitas;
    cout << "Masukkan jumlah (maksimal " << maxPurchase << "): ";
    cin >> kuantitas;

    if (kuantitas > selectedAlbum.stok || kuantitas > maxPurchase) {
        cout << "Jumlah melebihi stok atau batas pembelian!\n";
        return;
    }

    selectedAlbum.stok -= kuantitas;
    cart.push_back({selectedAlbum.name, kuantitas, selectedAlbum.harga});
    cout << "Album berhasil ditambahkan ke keranjang!\n";
    system("PAUSE");
    system("CLS");
}

void displayAsciiArt(int albumNumber) {
    string fileName = "album" + to_string(albumNumber) + ".txt";
    ifstream asciiFile(fileName);

    if (asciiFile.is_open()) {
        string line;
        while (getline(asciiFile, line)) {
            cout << line << endl;
        }
        asciiFile.close();
    } else {
        cout << "ASCII art untuk album ini tidak tersedia.\n";
    }
}

void buyNow() {
    displayAlbums();
    cout << "Pilih nomor album yang ingin dibeli (0 untuk batal): ";
    int choice;
    cin >> choice;

    if (choice == 0) {
        cout << "Dibatalkan\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    if (choice < 1 || choice > 9) { // Validasi nomor album
        cout << "Pilihan tidak valid!\n";
        system("PAUSE");
        system("CLS");
        return;
    }
    // Tampilkan ASCII art untuk album yang dipilih
    displayAsciiArt(choice);

    // Lanjutkan ke proses pembelian
    NodeAlbum* current = head;
    int index = 1;
    while (current != NULL && index < choice) {
        current = current->next;
        index++;
    }

    if (current == NULL) {
        cout << "Album tidak ditemukan!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    Album& selectedAlbum = current->data;
    if (selectedAlbum.stok <= 0) {
        cout << "Album ini habis!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    int maxPurchase = currentUser->isMember ? 18 : 2;
    int kuantitas;
    cout << "Masukkan jumlah (maksimal " << maxPurchase << "): ";
    cin >> kuantitas;

    if (kuantitas > selectedAlbum.stok || kuantitas > maxPurchase) {
        cout << "Jumlah melebihi stok atau batas pembelian!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    double totalharga = kuantitas * selectedAlbum.harga;
    cout << "Harga satuan: Rp" << selectedAlbum.harga << "\n";
    cout << "Total harga: Rp" << totalharga << "\n";

    char confirm;
    cout << "Lanjutkan ke pembayaran? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        system("PAUSE");
        system("CLS");
        cout << "Masukkan password untuk konfirmasi pembayaran: ";
        string password;
        cin >> password;

        if (password == currentUser->password) {
            selectedAlbum.stok -= kuantitas;
            saveAlbumsToFile();
            cout << "Pembayaran berhasil! Berikut adalah invoice Anda:\n";
            cout << "=== Invoice ===\n";
            cout << "Album: " << selectedAlbum.name << "\n";
            cout << "Jumlah: " << kuantitas << "\n";
            cout << "Harga Total: Rp" << totalharga << "\n";
            cout << "Status: Pembayaran Sukses\n";
            cout << "Terima kasih telah membeli!\n";

            Order newOrder = {
                .orderID = static_cast<int>(orderHistory.size() + 1),
                .username = currentUser->username,
                .album = selectedAlbum,
                .kuantitas = kuantitas,
                .totalHarga = totalharga,
                .status = "Pending"
            };
            orderHistory.push_back(newOrder);

            system("PAUSE");
            system("CLS");
        } else {
            cout << "Password salah. Pembayaran dibatalkan.\n";
            system("PAUSE");
            system("CLS");
        }
    } else {
        cout << "Pembelian dibatalkan.\n";
        system("PAUSE");
        system("CLS");
    }
}

void addToCartFromDetails() {
    displayAlbums();
    cout << "Pilih nomor album yang ingin ditambahkan ke keranjang (0 untuk batal): ";
    int choice;
    cin >> choice;

    NodeAlbum* current = head;
    int index = 1;
    while (current != NULL && index < choice) {
        current = current->next;
        index++;
    }
if (choice < 1 || current == NULL) { // Validasi nomor album
        if (choice == 0) {
            cout << "Dibatalkan\n";
        } else {
            cout << "Pilihan tidak valid atau album tidak tersedia!\n";
        }
        system("PAUSE");
        system("CLS");
        return;
    }

    // Tampilkan ASCII art untuk album yang dipilih
    displayAsciiArt(choice);

    Album& selectedAlbum = current->data;
    if (selectedAlbum.stok <= 0) {
        cout << "Album ini habis!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    int maxPurchase = currentUser->isMember ? 18 : 2;
    int kuantitas;
    cout << "Masukkan jumlah (maksimal " << maxPurchase << "): ";
    cin >> kuantitas;

    if (kuantitas > selectedAlbum.stok || kuantitas > maxPurchase) {
        cout << "Jumlah melebihi stok atau batas pembelian!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    char confirm;
    cout << "Konfirmasi penambahan ke keranjang? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        // Hanya menambahkan ke keranjang tanpa mengurangi stok
        cart.push_back({selectedAlbum.name, kuantitas, selectedAlbum.harga});
        cout << "Album berhasil ditambahkan ke keranjang!\n";
        system("PAUSE");
        system("CLS");
    } else {
        cout << "Penambahan ke keranjang dibatalkan.\n";
        system("PAUSE");
        system("CLS");
    }
}

void albumDetailsMenu() {
    int choice;
    do {
        cout << "\n=== Album Details ===\n";
        displayAlbums();
        cout << "1. Buy Now\n";
        cout << "2. Add to Cart\n";
        cout << "0. Back\n";
        cout << "Pilih: ";
        cin >> choice;
        system("PAUSE");
        system("CLS");
        switch (choice) {
            case 1:
                buyNow();
                break;
            case 2:
                addToCartFromDetails();
                break;
            case 0:
                return; // Kembali ke Main Menu
            default:
                cout << "Pilihan tidak valid.\n";
                system("PAUSE");
                system("CLS");
        }
    } while (choice != 0);
}

// Fungsi untuk Melihat Keranjang
void viewCart() {
    if (cart.empty()) {
        cout << "\n=== My Cart ===\n";
        cout << "Keranjang kosong!\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    cout << "\n=== Isi Keranjang ===\n";
    for (const auto &item : cart) {
        cout << item.name << " x" << item.kuantitas << " - Rp" << (item.kuantitas * item.harga) << "\n";
    }
    cout << "Total item: " << cart.size() << "\n";
    system("PAUSE");
    system("CLS");
}

// Fungsi untuk Melihat Riwayat Pesanan
void viewOrderHistory() {
    cout << "\n=== Riwayat Pesanan ===\n";
    if (orderHistory.empty()) {
        cout << "Belum ada pesanan.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    for (const auto& order : orderHistory) {
        cout << "Order ID: " << order.orderID << "\n";
        cout << "Username: " << order.username << "\n";
        cout << "Album: " << order.album.name << "\n";
        cout << "Jumlah: " << order.kuantitas << "\n";
        cout << "Total Harga: Rp" << fixed << setprecision(0) << order.totalHarga << "\n";
        cout << "Status: " << order.status << "\n";
        cout << "-------------------\n";
    }
    system("PAUSE");
    system("CLS");
}


// Fungsi untuk Bergabung Membership
void joinMembership() {
    if (currentUser->isMember) {
        cout << "Anda sudah menjadi anggota membership.\n";
        system("PAUSE");
        system("CLS");
        return;
    }

    char confirm;
    cout << "Apakah Anda ingin bergabung menjadi anggota membership (y/n)? ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        currentUser->isMember = true;
        saveUsersToFile();
        cout << "Selamat, Anda sekarang adalah anggota membership!\n";
        system("PAUSE");
        system("CLS");
    } else {
        cout << "Membership dibatalkan.\n";
        system("PAUSE");
        system("CLS");
    }
}

void mainMenu() {
    int choice;
    do {
        cout << "\n=== Main Menu ===\n";
        cout << "1. Album Details\n";
        cout << "2. My Cart\n";
        cout << "3. My Order\n";
        cout << "4. About Me\n";
        cout << "5. Logout\n";
        cout << "Pilih: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system("PAUSE");
                system("CLS");
                albumDetailsMenu(); // Panggil menu baru
                break;
            case 2:
                system("PAUSE");
                system("CLS");
                viewCart();
                break;
            case 3:
                system("PAUSE");
                system("CLS");
                viewOrderHistory();
                break;
            case 4:
                system("PAUSE");
                system("CLS");
                aboutMe();
                break;
            case 5:
                cout << "Logout berhasil.\n";
                system("PAUSE");
                system("CLS");
                return;
            default:
                cout << "Pilihan tidak valid.\n";
                system("PAUSE");
                system("CLS");
        }
    } while (true);
}

int main() {
    loadUsersFromFile();
    loadAlbumsFromFile();
    int choice;
    do {
        cout << "\n=== TWS Album Worldwide Shopping App ===\n";
        cout << "1. Login\n";
        cout << "2. Registrasi\n";
        cout << "3. Keluar\n";
        cout << "Pilih: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system("CLS");
                cout << "=== Menu Login ===";
                cout << endl;
                login();
                break;
            case 2:
                system("CLS");
                cout << "=== Menu Registrasi ===";
                cout << endl;
                registerUser();
                break;
            case 3:
                cout << endl;
                cout << "Terima kasih telah menggunakan sistem kami";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
                system("PAUSE");
                system("CLS");
        }
    } while (choice != 3);

    return 0;
}
