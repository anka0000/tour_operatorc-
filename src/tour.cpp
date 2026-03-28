#include "tour.h"
#include <limits>

using namespace std;


Tour::Tour() : id(0), price(0.0), duration(0) {
    destination[0] = '\0';
}

Tour::Tour(int _id, const char* _destination, double _price, int _duration)
    : id(_id), price(_price), duration(_duration) {
    strncpy(destination, _destination, MAX_DESTINATION_LENGTH - 1);
    destination[MAX_DESTINATION_LENGTH - 1] = '\0';
}

void Tour::copyFrom(const Tour& other) {
    id = other.id;
    strcpy(destination, other.destination);
    price = other.price;
    duration = other.duration;
}

ostream& operator<<(ostream& os, const Tour& tour) {
    os << tour.id << "\n"
       << tour.destination << "\n"
       << tour.price << "\n"
       << tour.duration;
    return os;
}

istream& operator>>(istream& is, Tour& tour) {
    if (!(is >> tour.id)) {
        is.setstate(ios::failbit);
        return is;
    }
    is.ignore();
    
    is.getline(tour.destination, MAX_DESTINATION_LENGTH);
    is >> tour.price >> tour.duration;
    is.ignore();
    
    return is;
}

void Tour::display(int index) const {
    cout << "| " << left << setw(3) << index
         << "| " << setw(31) << destination
         << "| " << setw(9) << fixed << setprecision(2) << price
         << " | " << setw(8) << duration << " |\n";
}


TourArray::TourArray() : size(0), capacity(INITIAL_CAPACITY) {
    data = new Tour[capacity];
}

TourArray::TourArray(const TourArray& other) : size(other.size), capacity(other.capacity) {
    data = new Tour[capacity];
    for (int i = 0; i < size; ++i) {
        data[i].copyFrom(other.data[i]);
    }
}

TourArray::~TourArray() {
    delete[] data;
}

TourArray& TourArray::operator=(const TourArray& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new Tour[capacity];
        for (int i = 0; i < size; ++i) {
            data[i].copyFrom(other.data[i]);
        }
    }
    return *this;
}

void TourArray::resize() {
    capacity += CAPACITY_INCREMENT;
    Tour* newData = new Tour[capacity];
    for (int i = 0; i < size; ++i) {
        newData[i].copyFrom(data[i]);
    }
    delete[] data;
    data = newData;
}

void TourArray::pushBack(const Tour& tour) {
    if (size >= capacity) {
        resize();
    }
    data[size].copyFrom(tour);
    size++;
}

void TourArray::removeAt(int index) {
    if (index < 0 || index >= size) {
        return;
    }
    for (int i = index; i < size - 1; ++i) {
        data[i].copyFrom(data[i + 1]);
    }
    size--;
}

void TourArray::clear() {
    size = 0;
}

Tour& TourArray::at(int index) {
    return data[index];
}

const Tour& TourArray::at(int index) const {
    return data[index];
}

int TourArray::getSize() const {
    return size;
}

bool TourArray::isEmpty() const {
    return size == 0;
}

Tour& TourArray::operator[](int index) {
    return data[index];
}

const Tour& TourArray::operator[](int index) const {
    return data[index];
}

Database::Database(const char* file) : nextId(1) {
    strncpy(filename, file, 255);
    filename[255] = '\0';
}

Database::~Database() {
}

void Database::updateNextId() {
    nextId = 1;
    for (int i = 0; i < tours.getSize(); ++i) {
        if (tours[i].id >= nextId) {
            nextId = tours[i].id + 1;
        }
    }
}

int Database::findIndexById(int id) const {
    for (int i = 0; i < tours.getSize(); ++i) {
        if (tours[i].id == id) {
            return i;
        }
    }
    return -1;
}

int Database::findIndexByPosition(int position) const {
    if (position < 1 || position > tours.getSize()) {
        return -1;
    }
    return position - 1;
}

bool Database::loadFromFile() {
    ifstream
    file(filename);
    if (!file.is_open()) {
        return true;
    }
    
    tours.clear();
    Tour tour;
    while (file >> tour) {
        tours.pushBack(tour);
    }
    
    file.close();
    updateNextId();
    return true;
}

bool Database::saveToFile() const {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи!\n";
        return false;
    }
    
    for (int i = 0; i < tours.getSize(); ++i) {
        file << tours[i] << "\n";
    }
    
    file.close();
    return true;
}

void Database::displayAll() const {
    if (tours.isEmpty()) {
        cout << "\nСписок туров пуст.\n";
        return;
    }
    
    cout << "\n=== СПИСОК ТУРОВ ===\n";
    cout << "+-----+---------------------------------+-----------+----------+\n";
    cout << "| №   | Направление                     | Цена (руб)| Дней     |\n";
    cout << "+-----+---------------------------------+-----------+----------+\n";
    
    for (int i = 0; i < tours.getSize(); ++i) {
        tours[i].display(i + 1);
    }
    
    cout << "+-----+---------------------------------+-----------+----------+\n";
    cout << "Всего туров: " << tours.getSize() << "\n";
}

bool Database::addTour(const char* destination, double price, int duration) {
    if (strlen(destination) == 0 || price <= 0 || duration <= 0) {
        return false;
    }
    
    Tour newTour(nextId++, destination, price, duration);
    tours.pushBack(newTour);
    return true;
}

bool Database::removeTour(int id) {
    int index = findIndexById(id);
    if (index != -1) {
        tours.removeAt(index);
        return true;
    }
    return false;
}

bool Database::removeTourByPosition(int position) {
    int index = findIndexByPosition(position);
    if (index != -1) {
        tours.removeAt(index);
        return true;
    }
    return false;
}

bool Database::editTour(int id) {
    int index = findIndexById(id);
    if (index == -1) {
        return false;
    }
    
    Tour& tour = tours[index];
    
    cout << "\n=== РЕДАКТИРОВАНИЕ ТУРА ===\n";
    cout << "Текущие данные:\n";
    cout << "Направление: " << tour.destination << "\n";
    cout << "Цена: " << fixed << setprecision(2) << tour.price << " руб\n";
    cout << "Длительность: " << tour.duration << " дней\n";
    
    cout << "\nВведите новые данные (оставьте пустым для сохранения текущего):\n";
    
    char input[256];
    double newPrice;
    int newDuration;
    
    cout << "Новое направление (" << tour.destination << "): ";
    cin.getline(input, 256);
    if (strlen(input) > 0) {
        strcpy(tour.destination, input);
    }
    
    cout << "Новая цена (" << tour.price << "): ";
    cin.getline(input, 256);
    if (strlen(input) > 0) {
        newPrice = atof(input);
        if (newPrice > 0) {
            tour.price = newPrice;
        }
    }
    
    cout << "Новая длительность (" << tour.duration << "): ";
    cin.getline(input, 256);
    if (strlen(input) > 0) {
        newDuration = atoi(input);
        if (newDuration > 0) {
            tour.duration = newDuration;
        }
    }
    
    return true;
}

bool Database::editTourByPosition(int position) {
    int index = findIndexByPosition(position);
    if (index == -1) {
        return false;
    }
    return editTour(tours[index].id);
}

void Database::searchMenu() const {
    if (tours.isEmpty()) {
        cout << "\nСписок туров пуст.\n";
        return;
    }
    
    cout << "\n=== ПОИСК ТУРОВ ===\n";
    cout << "1. По направлению\n";
    cout << "2. По максимальной цене\n";
    cout << "3. По минимальной длительности\n";
    cout << "Выберите критерий поиска: ";
    
    int choice;
    cin >> choice;
    tour_utils::clearInputStream();
    
    TourArray results;
    char query[256];
    double maxPrice;
    int minDuration;
    
    switch (choice) {
        case 1: {
tour_utils::getStringInput("Введите направление для поиска: ", query, 256);
            results = searchByDestination(query);
            break;
        }
        case 2: {
            maxPrice = tour_utils::getDoubleInput("Введите максимальную цену: ");
            results = searchByMaxPrice(maxPrice);
            break;
        }
        case 3: {
            minDuration = tour_utils::getIntInput("Введите минимальную длительность (дней): ");
            results = searchByMinDuration(minDuration);
            break;
        }
        default:
            cout << "Неверный выбор!\n";
            return;
    }
    
    if (results.isEmpty()) {
        cout << "Туры по заданным критериям не найдены.\n";
    } else {
        cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===\n";
        cout << "+-----+---------------------------------+-----------+----------+\n";
        cout << "| №   | Направление                     | Цена (руб)| Дней     |\n";
        cout << "+-----+---------------------------------+-----------+----------+\n";
        
        for (int i = 0; i < results.getSize(); ++i) {
            results[i].display(i + 1);
        }
        
        cout << "+-----+---------------------------------+-----------+----------+\n";
        cout << "Найдено туров: " << results.getSize() << "\n";
    }
}

TourArray Database::searchByDestination(const char* query) const {
    TourArray results;
    for (int i = 0; i < tours.getSize(); ++i) {
        if (strstr(tours[i].destination, query) != NULL) {
            results.pushBack(tours[i]);
        }
    }
    return results;
}

TourArray Database::searchByMaxPrice(double maxPrice) const {
    TourArray results;
    for (int i = 0; i < tours.getSize(); ++i) {
        if (tours[i].price <= maxPrice) {
            results.pushBack(tours[i]);
        }
    }
    return results;
}

TourArray Database::searchByMinDuration(int minDuration) const {
    TourArray results;
    for (int i = 0; i < tours.getSize(); ++i) {
        if (tours[i].duration >= minDuration) {
            results.pushBack(tours[i]);
        }
    }
    return results;
}


ostream& operator<<(ostream& os, const Database& db) {
    for (int i = 0; i < db.tours.getSize(); ++i) {
        os << db.tours[i] << "\n";
    }
    return os;
}

istream& operator>>(istream& is, Database& db) {
    db.tours.clear();
    Tour tour;
    while (is >> tour) {
        db.tours.pushBack(tour);
    }
    db.updateNextId();
    return is;
}

Tour& Database::operator[](int index) {
    return tours[index];
}

const Tour& Database::operator[](int index) const {
    return tours[index];
}

Tour* Database::operator()(int id) {
    int index = findIndexById(id);
    if (index != -1) {
        return &tours[index];
    }
    return nullptr;
}

const Tour* Database::operator()(int id) const {
    int index = findIndexById(id);
    if (index != -1) {
        return &tours[index];
    }
    return nullptr;
}


namespace tour_utils {
    
void displayMenu() {
    cout << "\n=== ТУРОПЕРАТОР - УПРАВЛЕНИЕ БАЗОЙ ДАННЫХ ===\n";
    cout << "1. Показать все туры\n";
    cout << "2. Добавить новый тур\n";
    cout << "3. Удалить тур\n";
    cout << "4. Редактировать тур\n";
    cout << "5. Поиск туров\n";
    cout << "6. Сохранить изменения в файл\n";
    cout << "0. Выход\n";
    cout << "Выберите действие: ";
}

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void getStringInput(const char* prompt, char* buffer, int maxLength) {
    cout << prompt;
    cin.getline(buffer, maxLength);
}

double getDoubleInput(const char* prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        cout <<"Ошибка! Введите число: ";
        clearInputStream();
    }
    clearInputStream();
    return value;
}

int getIntInput(const char* prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Ошибка! Введите число: ";
        clearInputStream();
    }
    clearInputStream();
    return value;
}

}
