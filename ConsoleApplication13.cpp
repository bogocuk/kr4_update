
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;


enum Comfort { LUX, SEMILUX, STANDARD, ECONOM };

struct Options {
    bool wifi;
    bool tv;
    bool seaView;
};

struct HotelRoom {
    char hotelName[50];
    int roomNumber;
    Comfort comfort;
    int persons;
    double price;
    Options options;
};


const char* comfortToText(Comfort c) {
    switch (c) {
    case LUX: return "Люкс";
    case SEMILUX: return "Полулюкс";
    case STANDARD: return "Стандарт";
    case ECONOM: return "Эконом";
    default: return "Неизвестно";
    }
}


void printRoom(const HotelRoom& r) {
    cout << "Отель: " << r.hotelName
        << " | №" << r.roomNumber
        << " | Комфорт: " << comfortToText(r.comfort)
        << " | Мест: " << r.persons
        << " | Цена: " << r.price
        << " | Опции: ";

    bool first = true;

    if (r.options.wifi) {
        cout << "WiFi";
        first = false;
    }

    if (r.options.tv) {
        if (!first) cout << ", ";
        cout << "TV";
        first = false;
    }

    if (r.options.seaView) {
        if (!first) cout << ", ";
        cout << "Вид на море";
        first = false;
    }

    if (first) cout << "Нет";

    cout << endl;
}


void printArray(HotelRoom arr[], int n) {
    for (int i = 0; i < n; i++)
        printRoom(arr[i]);
}


void bubbleSort(HotelRoom arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].price > arr[j + 1].price) {
                HotelRoom temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


bool endsWithPlaza(const char* str) {
    int len = strlen(str);

    if (len < 5) return false;

    return strcmp(str + len - 5, "plaza") == 0;
}


void findRoom(HotelRoom arr[], int n, int number) {
    for (int i = 0; i < n; i++) {
        if (arr[i].roomNumber == number) {
            printRoom(arr[i]);
            return;
        }
    }

    cout << "Номер не найден.\n";
}


void updateFromFile(HotelRoom arr[], int n) {
    ifstream fin("updates.txt");

    if (!fin.is_open()) {
        cout << "Файл updates.txt не найден.\n";
        return;
    }

    int num;
    double newPrice;
    int count = 0;

    while (fin >> num >> newPrice) {
        for (int i = 0; i < n; i++) {
            if (arr[i].roomNumber == num) {
                arr[i].price = newPrice;
                count++;
                break;
            }
        }
    }

    fin.close();

    cout << "Обновлено записей: " << count << endl;
}


void writeBinary(HotelRoom arr[], int n) {
    ofstream fout("rooms.bin", ios::binary);

    if (fout.is_open()) {
        fout.write((char*)arr, sizeof(HotelRoom) * n);
        fout.close();
        cout << "Данные записаны в rooms.bin\n";
    }
}


void readBinary(HotelRoom arr[], int n) {
    ifstream fin("rooms.bin", ios::binary);

    if (fin.is_open()) {
        fin.read((char*)arr, sizeof(HotelRoom) * n);
        fin.close();
        cout << "Данные считаны из rooms.bin\n";
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    HotelRoom rooms[20] = {
        {"grandplaza",101,LUX,2,5000,{1,1,1}},
        {"seaview",102,STANDARD,2,3000,{1,1,1}},
        {"cityplaza",103,ECONOM,1,1500,{0,1,0}},
        {"royal",104,LUX,3,7000,{1,1,1}},
        {"beachplaza",105,SEMILUX,2,4000,{1,0,1}},
        {"sunplaza",106,STANDARD,2,3500,{1,1,1}},
        {"moon",107,ECONOM,1,1200,{0,0,0}},
        {"starplaza",108,LUX,2,6000,{1,1,1}},
        {"ocean",109,SEMILUX,3,4500,{1,1,1}},
        {"skyplaza",110,STANDARD,2,3200,{1,1,0}},
        {"green",111,ECONOM,1,1000,{0,0,0}},
        {"blueplaza",112,LUX,2,5500,{1,1,1}},
        {"hill",113,STANDARD,2,2800,{1,0,0}},
        {"lakeplaza",114,SEMILUX,2,3800,{1,1,1}},
        {"forest",115,ECONOM,1,1300,{0,0,0}},
        {"riverplaza",116,LUX,2,5200,{1,1,1}},
        {"desert",117,STANDARD,2,2600,{1,0,0}},
        {"iceplaza",118,SEMILUX,2,4100,{1,1,0}},
        {"gold",119,LUX,3,7500,{1,1,1}},
        {"silverplaza",120,STANDARD,2,3300,{1,1,0}}
    };

    int n = 20;

    HotelRoom plaza[20];
    int k = 0;

    for (int i = 0; i < n; i++) {
        if (endsWithPlaza(rooms[i].hotelName)) {
            plaza[k++] = rooms[i];
        }
    }


    bubbleSort(plaza, k);

    cout << "=== 3 самых дешевых Plaza ===\n";

    int top = (k < 3) ? k : 3;

    for (int i = 0; i < top; i++)
        printRoom(plaza[i]);

   
    cout << "\n=== Обновление данных ===\n";
    updateFromFile(rooms, n);

    
    cout << "\n=== Поиск номера 110 ===\n";
    findRoom(rooms, n, 110);

    HotelRoom sea[20];
    int s = 0;

    for (int i = 0; i < n; i++) {
        if (rooms[i].options.seaView)
            sea[s++] = rooms[i];
    }

    cout << "\n=== Номера с видом на море ===\n";
    printArray(sea, s);

    
    cout << "\n=== Работа с бинарным файлом ===\n";
    writeBinary(rooms, n);

    HotelRoom copy[20];
    readBinary(copy, n);

    cout << "\n=== Данные из бинарного файла ===\n";
    printArray(copy, n);

    return 0;
}

