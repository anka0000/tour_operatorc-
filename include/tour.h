#ifndef TOUR_H
#define TOUR_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <iomanip>

using namespace std;

const int MAX_DESTINATION_LENGTH = 100;
const int INITIAL_CAPACITY = 10;
const int CAPACITY_INCREMENT = 5;

struct Tour {
    int id;
    char destination[MAX_DESTINATION_LENGTH];
    double price;
    int duration;
    
    Tour();
    Tour(int _id, const char* _destination, double _price, int _duration);
    
    void copyFrom(const Tour& other);
    
    friend ostream& operator<<(ostream& os, const Tour& tour);
    friend istream& operator>>(istream& is, Tour& tour);
    
    void display(int index) const;
};

class TourArray {
private:
    Tour* data;
    int size;  
    int capacity;
    
    void resize();
    
public:
    TourArray();
    TourArray(const TourArray& other);
    ~TourArray();
    
    TourArray& operator=(const TourArray& other);
    
    void pushBack(const Tour& tour);
    void removeAt(int index);
    void clear();
    Tour& at(int index);
    const Tour& at(int index) const;
    int getSize() const;
    bool isEmpty() const;
    
    Tour& operator[](int index);
    const Tour& operator[](int index) const;
};

class Database {
private:
    TourArray tours;
    int nextId;
    char filename[256];
    

    void updateNextId();
    int findIndexById(int id) const;
    int findIndexByPosition(int position) const;
    
public:

    Database(const char* file = "tours.txt");
    ~Database();
    
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    
    bool loadFromFile();
    bool saveToFile() const;
    
    void displayAll() const;
    bool addTour(const char* destination, double price, int duration);
    bool removeTour(int id);
    bool removeTourByPosition(int position);
    bool editTour(int id);
    bool editTourByPosition(int position);
    
    void searchMenu() const;
    TourArray searchByDestination(const char* query) const;
    TourArray searchByMaxPrice(double maxPrice) const;
    TourArray searchByMinDuration(int minDuration) const;
    
    int getCount() const { return tours.getSize(); }
    bool isEmpty() const { return tours.isEmpty(); }
    
    friend ostream& operator<<(ostream& os, const Database& db);
    friend istream& operator>>(istream& is, Database& db);
    
    Tour& operator[](int index);
    const Tour& operator[](int index) const;
    
    Tour* operator()(int id);
    const Tour* operator()(int id) const;
};

namespace tour_utils {
    void displayMenu();
    void clearInputStream();
    void waitForEnter();
    void getStringInput(const char* prompt, char* buffer, int maxLength);
    double getDoubleInput(const char* prompt);
    int getIntInput(const char* prompt);
}

#endif
