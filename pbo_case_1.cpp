#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <exception>
#include <limits>
using namespace std;

class Logger {
    ofstream file;
public:
    Logger(const string &filename) {
        file.open(filename, ios::app);
        if (file.is_open())
            file << "=== Program Started ===\n";
    }

    ~Logger() {
        if (file.is_open()) {
            file << "=== Program Ended ===\n";
            file.close();
        }
    }

    void write(const string &msg) {
        if (file.is_open())
            file << msg << "\n";
    }
};

Logger logger("log.txt");

class StoreException : public exception {
    string msg;
public:
    StoreException(const string &m) : msg(m) {
        logger.write("[EXCEPTION] " + m);
    }
    const char* what() const noexcept override { return msg.c_str(); }
};

class OutOfStock : public StoreException {
public:
    OutOfStock(const string &m) : StoreException(m) {}
};

class InsufficientBalance : public StoreException {
public:
    InsufficientBalance(const string &m) : StoreException(m) {}
};

class InvalidOperation : public StoreException {
public:
    InvalidOperation(const string &m) : StoreException(m) {}
};

class Item {
protected:
    string id, title;
    double price;
    int stock;

public:
    Item(string id_, string title_, double price_, int stock_)
        : id(id_), title(title_), price(price_), stock(stock_) {}

    virtual ~Item() {}

    string getId() const { return id; }
    string getTitle() const { return title; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
    void reduceStock(int q) { stock -= q; }

    virtual double purchasePrice(int qty) const = 0;
    virtual string typeName() const = 0;
};

class Book : public Item {
public:
    Book(string id_, string title_, double price_, int stock_)
        : Item(id_, title_, price_, stock_) {}
    double purchasePrice(int qty) const override { return price * qty; }
    string typeName() const override { return "Book"; }
};

class EBook : public Item {
public:
    EBook(string id_, string title_, double price_)
        : Item(id_, title_, price_, 0) {}
    double purchasePrice(int qty) const override { return price * qty; }
    string typeName() const override { return "EBook"; }
};

class AudioBook : public Item {
public:
    AudioBook(string id_, string title_, double price_, int stock_)
        : Item(id_, title_, price_, stock_) {}
    double purchasePrice(int qty) const override { return price * qty; }
    string typeName() const override { return "AudioBook"; }
};

class Member {
public:
    string id, name;
    double balance;
    int points;

    Member(string id_, string name_, double bal)
        : id(id_), name(name_), balance(bal), points(0) {}

    void purchase(Item &it, int qty) {
        purchase(it, qty, false);
    }

    void purchase(Item &it, int qty, bool redeem) {
        logger.write("[PURCHASE] Member: " + id + ", Item: " + it.getId());

        if (it.typeName() != "EBook" && it.getStock() < qty)
            throw OutOfStock("Stock tidak cukup.");

        double originalTotal = it.purchasePrice(qty);
        double total = originalTotal;
        double discount = 0;

        if (redeem) {
            discount = points * 100; 

            if (discount > total)
                discount = total;

            total -= discount;

            cout << "Redeem berhasil! Potongan: Rp" << discount << endl;

            points -= (int)(discount / 100);
        }

        if (balance < total)
            throw InsufficientBalance("Saldo tidak cukup.");

        balance -= total;

        if (it.typeName() != "EBook")
            it.reduceStock(qty);

        int earned = (int)(originalTotal / 10000);
        points += earned;

        cout << "Pembelian berhasil!\n";
        cout << "Total bayar: Rp" << total << endl;
        cout << "Poin didapat: " << earned << endl;
        cout << "Poin tersisa: " << points << endl;
    }

    void borrow(Book &b) {
        logger.write("[BORROW] Member: " + id + ", Buku: " + b.getId());

        if (b.getStock() < 1)
            throw OutOfStock("Buku habis.");

        b.reduceStock(1);
        cout << "Peminjaman berhasil!\n";
    }
};

vector<unique_ptr<Item>> catalogue;
vector<Member> members;

Item* findItem(const string &id) {
    for (auto &p : catalogue)
        if (p->getId() == id) return p.get();
    return nullptr;
}

Member* findMember(const string &id) {
    for (auto &m : members)
        if (m.id == id) return &m;
    return nullptr;
}

void saveCSV() {
    logger.write("[SAVE CSV]");
    ofstream f("catalogue.csv");
    if (!f.is_open()) {
        cout << "Gagal membuka file.\n";
        return;
    }

    for (auto &p : catalogue) {
        f << p->typeName() << ","
          << p->getId() << ","
          << p->getTitle() << ","
          << p->getPrice() << ","
          << p->getStock() << "\n";
    }

    cout << "Data berhasil disimpan.\n";
}

void loadCSV() {
    logger.write("[LOAD CSV]");

    ifstream f("catalogue.csv");
    if (!f.is_open()) return;

    catalogue.clear();
    string line;

    while (getline(f, line)) {
        string type, id, title, price, stock;
        stringstream ss(line);

        getline(ss, type, ',');
        getline(ss, id, ',');
        getline(ss, title, ',');
        getline(ss, price, ',');
        getline(ss, stock);

        if (type == "Book")
            catalogue.push_back(make_unique<Book>(id, title, stod(price), stoi(stock)));
        else if (type == "EBook")
            catalogue.push_back(make_unique<EBook>(id, title, stod(price)));
        else if (type == "AudioBook")
            catalogue.push_back(make_unique<AudioBook>(id, title, stod(price), stoi(stock)));
    }
}

int main() {
    loadCSV();

    while (true) {
        cout << "\n=== MENU ===\n";
        cout << "1. Lihat katalog\n";
        cout << "2. Tambah item\n";
        cout << "3. Tambah member\n";
        cout << "4. Beli item\n";
        cout << "5. Pinjam buku\n";
        cout << "6. Save CSV\n";
        cout << "7. Exit\n";
        cout << "Pilih: ";

        int c;
        cin >> c;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus angka!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (c == 1) {
            cout << "\n=== CATALOGUE ===\n";
            for (auto &p : catalogue)
                cout << p->typeName() << " | "
                     << p->getId() << " | "
                     << p->getTitle() << " | Rp"
                     << p->getPrice() << " | Stock: "
                     << p->getStock() << endl;
        }

        else if (c == 2) {
            cout << "\n1.Book  2.EBook  3.AudioBook\nPilih tipe: ";
            int t;
            cin >> t;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string id, title;
            double price;
            int stock;

            cout << "ID: ";
            getline(cin, id);
            cout << "Judul: ";
            getline(cin, title);
            cout << "Harga: ";
            cin >> price;

            if (t == 1) {
                cout << "Stock: ";
                cin >> stock;
                catalogue.push_back(make_unique<Book>(id, title, price, stock));
            }
            else if (t == 2) {
                catalogue.push_back(make_unique<EBook>(id, title, price));
            }
            else {
                cout << "Stock: ";
                cin >> stock;
                catalogue.push_back(make_unique<AudioBook>(id, title, price, stock));
            }

            logger.write("[ADD ITEM] " + id + " - " + title);
            cout << "Item berhasil ditambahkan!\n";
        }

        else if (c == 3) {
            string id, name;
            double bal;

            cout << "ID Member: ";
            getline(cin, id);
            cout << "Nama: ";
            getline(cin, name);
            cout << "Saldo awal: ";
            cin >> bal;

            members.emplace_back(id, name, bal);
            logger.write("[ADD MEMBER] " + id + " - " + name);

            cout << "Member berhasil ditambahkan!\n";
        }

        else if (c == 4) {
            string mid, iid;
            int qty;

            cout << "ID Member: ";
            getline(cin, mid);
            cout << "ID Item: ";
            getline(cin, iid);
            cout << "Qty: ";
            cin >> qty;

            auto m = findMember(mid);
            auto it = findItem(iid);

            if (!m || !it) {
                cout << "Data tidak ditemukan.\n";
                continue;
            }

            cout << "Gunakan loyalty points? (1 = ya, 0 = tidak): ";
            int r;
            cin >> r;

            bool redeem = (r == 1);

            try {
                m->purchase(*it, qty, redeem);
                logger.write("[SUCCESS] Pembelian item: " + iid);
            }
            catch (StoreException &e) {
                cout << "Error: " << e.what() << endl;
            }
        }

        else if (c == 5) {
            string mid, iid;
            cout << "ID Member: "; getline(cin, mid);
            cout << "ID Buku: "; getline(cin, iid);

            auto m = findMember(mid);
            auto it = findItem(iid);

            if (!m || !it || it->typeName() != "Book") {
                cout << "Hanya Book yang dapat dipinjam.\n";
                continue;
            }

            try {
                m->borrow(dynamic_cast<Book&>(*it));
                logger.write("[SUCCESS] Pinjam buku: " + iid);
            }
            catch (StoreException &e) {
                cout << "Error: " << e.what() << endl;
            }
        }

        else if (c == 6) saveCSV();
        else if (c == 7) break;
    }

    return 0;
}
