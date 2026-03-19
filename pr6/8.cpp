//Номер 8
#include <iostream>
using namespace std;

class Connection {
private:
    int id;
    bool inUse;

public:
    Connection(int id) : id(id), inUse(false) {
        cout << "Создано соединение #" << id << endl;
    }

    ~Connection() {
        cout << "Уничтожено соединение #" << id << endl;
    }

    void connect() {
        inUse = true;
        cout << "Соединение #" << id << " активировано" << endl;
    }

    void disconnect() {
        inUse = false;
        cout << "Соединение #" << id << " деактивировано" << endl;
    }

    bool isAvailable() const {
        return !inUse;
    }

    int getId() const {
        return id;
    }
};

class ConnectionPool {
private:
    Connection** pool;
    int poolSize;

public:
    ConnectionPool(int size) : poolSize(size) {
        pool = new Connection * [poolSize];
        for (int i = 0; i < poolSize; ++i) {
            pool[i] = new Connection(i);
        }
        cout << "Создан пул из " << poolSize << " соединений" << endl;
    }

    ~ConnectionPool() {
        for (int i = 0; i < poolSize; ++i) {
            delete pool[i];
        }
        delete[] pool;
        cout << "Пул соединений уничтожен" << endl;
    }

    Connection* acquireConnection() {
        for (int i = 0; i < poolSize; ++i) {
            if (pool[i]->isAvailable()) {
                pool[i]->connect();
                return pool[i];
            }
        }
        cout << "Нет доступных соединений!" << endl;
        return nullptr;
    }

    void releaseConnection(Connection* conn) {
        if (conn != nullptr) {
            conn->disconnect();
        }
    }

    void printStatus() const {
        cout << "Состояние пула:" << endl;
        for (int i = 0; i < poolSize; ++i) {
            cout << "  Соединение #" << pool[i]->getId() << " - ";
            if (pool[i]->isAvailable()) {
                cout << "свободно";
            }
            else {
                cout << "занято";
            }
            cout << endl;
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ConnectionPool pool(3);
    pool.printStatus();

    Connection* c1 = pool.acquireConnection();
    Connection* c2 = pool.acquireConnection();
    pool.printStatus();

    pool.releaseConnection(c1);
    pool.releaseConnection(c2);
    pool.printStatus();

    Connection* c3 = pool.acquireConnection();
    Connection* c4 = pool.acquireConnection();
    Connection* c5 = pool.acquireConnection();
    pool.printStatus();

    Connection* c6 = pool.acquireConnection(); 

    pool.releaseConnection(c5);
    Connection* c7 = pool.acquireConnection();
    pool.printStatus();

    return 0;
}
