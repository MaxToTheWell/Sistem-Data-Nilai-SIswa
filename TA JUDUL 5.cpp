#include <iostream>
#include <string>
using namespace std;

struct Node {
    string nama;
    int nilai;
    Node* left;
    Node* right;

    Node(string n, int v) : nama(n), nilai(v), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, string nama, int nilai) {
    if (!root) return new Node(nama, nilai);
    if (nilai < root->nilai)
        root->left = insertNode(root->left, nama, nilai);
    else
        root->right = insertNode(root->right, nama, nilai);
    return root;
}

bool searchNode(Node* root, int nilai) {
    if (!root) return false;
    if (root->nilai == nilai) return true;
    if (nilai < root->nilai) return searchNode(root->left, nilai);
    return searchNode(root->right, nilai);
}

Node* findMin(Node* root) {
    if (!root) return nullptr;
    while (root->left) root = root->left;
    return root;
}

Node* findMax(Node* root) {
    if (!root) return nullptr;
    while (root->right) root = root->right;
    return root;
}

int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << "Nama: " << root->nama << " | Nilai: " << root->nilai << endl;
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih, nilai;
    string nama;

    do {
        cout << "\n=== SISTEM DATA NILAI SISWA (BST) ===\n";
        cout << "1. Tambah Data Siswa\n";
        cout << "2. Cari Nilai Siswa\n";
        cout << "3. Tampilkan Nilai Terendah\n";
        cout << "4. Tampilkan Nilai Tertinggi\n";
        cout << "5. Hitung Jumlah Data Siswa\n";
        cout << "6. Tampilkan Semua Data (Urut)\n";
        cout << "7. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "Masukkan nama siswa: ";
                cin.ignore();
                getline(cin, nama);
                cout << "Masukkan nilai siswa: ";
                cin >> nilai;
                root = insertNode(root, nama, nilai);
                cout << "Data siswa berhasil ditambahkan!\n";
                break;

            case 2:
                cout << "Masukkan nilai yang ingin dicari: ";
                cin >> nilai;
                if (searchNode(root, nilai))
                    cout << "Nilai ditemukan di data siswa.\n";
                else
                    cout << "Nilai tidak ditemukan.\n";
                break;

            case 3: {
                Node* minNode = findMin(root);
                if (minNode)
                    cout << "Nilai terendah: " << minNode->nilai << " ("
                         << minNode->nama << ")\n";
                else
                    cout << "Data masih kosong.\n";
                break;
            }

            case 4: {
                Node* maxNode = findMax(root);
                if (maxNode)
                    cout << "Nilai tertinggi: " << maxNode->nilai << " ("
                         << maxNode->nama << ")\n";
                else
                    cout << "Data masih kosong.\n";
                break;
            }

            case 5:
                cout << "Jumlah data siswa: " << countNodes(root) << endl;
                break;

            case 6:
                cout << "\nData Nilai Siswa (Urut dari Nilai Terendah):\n";
                inorder(root);
                break;

            case 7:
                cout << "Keluar dari program...\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilih != 7);

    return 0;
}
