#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Фото — часть, живёт независимо от альбома (агрегация)
class Photo {
    string title, date;
    double size;
    static int count; // счётчик всех фото

public:
    Photo(string t, string d, double s) : title(t), date(d), size(s) {
        count++;
        cout << "Создано фото: " << title << endl;
    }
    ~Photo() {
        count--;
        cout << "Удалено фото: " << title << endl;
    }
    static int getCount() { return count; }
    string getTitle() const { return title; }
    void print() const {
        cout << " - " << title << ", " << date << ", " << size << " МБ" << endl;
    }
};

int Photo::count = 0;

// Альбом хранит указатели на фото, сам их не удаляет
class Album {
    string name;
    vector<Photo*> photos; // агрегация

public:
    Album(string n) : name(n) {
        cout << "Создан альбом: " << name << endl;
    }
    ~Album() {
        cout << "Удалён альбом: " << name << endl;
        // фото не удаляем
    }
    void addPhoto(Photo* p) {
        photos.push_back(p);
    }
    void print() const {
        cout << "Альбом \"" << name << "\":" << endl;
        for (auto* p : photos) p->print();
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    Photo p1("Фотозаглушка 1", "01.01.1999", 1.2);
    Photo p2("Фотозаглушка 2", "02.01.1999", 1.5);
    Photo p3("Фотозаглушка 3", "03.01.1999", 1.8);

    cout << "Фото: " << Photo::getCount() << endl << endl;

    // альбом в блоке, чтобы он удалился раньше фото
    {
        Album album("Мой альбом");
        album.addPhoto(&p1);
        album.addPhoto(&p2);
        album.addPhoto(&p3);
        album.print();
    }

    // проверка агрегации: фото живы после удаления альбома
    cout << "\nПосле удаления альбома фото: " << Photo::getCount() << endl;
    p1.print();
    p2.print();
    p3.print();

    return 0;
}