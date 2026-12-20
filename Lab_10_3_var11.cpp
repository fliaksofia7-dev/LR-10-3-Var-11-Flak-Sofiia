#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

// Додає новий маршрут у кінець файлу
void AddRoute(const string& filename)
{
    ofstream file(filename, ios::app);
    if (!file)
    {
        cout << "Не вдалося відкрити файл для запису.\n";
        return;
    }

    string start, end;
    int number;

    cout << "Початковий пункт: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, start);
    cout << "Кінцевий пункт: ";
    getline(cin, end);
    cout << "Номер маршруту: ";
    cin >> number;

    file << start << "|" << end << "|" << number << "\n";
    file.close();
    cout << "Маршрут додано.\n";
}

// Виводить увесь список маршрутів
void ShowAllRoutes(const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Файл порожній або відсутній.\n";
        return;
    }

    string line;
    cout << "\nСписок маршрутів:\n";
    cout << "----------------------------------------\n";
    while (getline(file, line))
    {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 != string::npos && p2 != string::npos)
        {
            string start = line.substr(0, p1);
            string end = line.substr(p1 + 1, p2 - p1 - 1);
            string num = line.substr(p2 + 1);
            cout << "Маршрут " << num << ": " << start << " → " << end << "\n";
        }
    }
    file.close();
}

// Шукає маршрути, які починаються або закінчуються в заданому пункті
void FindRoutesByPoint(const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Файл порожній або відсутній.\n";
        return;
    }

    string point;
    cout << "Введіть назву пункту: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, point);

    bool found = false;
    string line;
    while (getline(file, line))
    {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 != string::npos && p2 != string::npos)
        {
            string start = line.substr(0, p1);
            string end = line.substr(p1 + 1, p2 - p1 - 1);
            string num = line.substr(p2 + 1);
            if (start == point || end == point)
            {
                cout << "Маршрут " << num << ": " << start << " → " << end << "\n";
                found = true;
            }
        }
    }
    if (!found)
        cout << "Маршрутів з пунктом \"" << point << "\" не знайдено.\n";
    file.close();
}

int main()
{
    string filename;
    cout << "Ім’я файлу: ";
    cin >> filename;

    int choice;
    do
    {
        cout << "\n--- Меню ---\n";
        cout << "1. Додати маршрут\n";
        cout << "2. Показати всі маршрути\n";
        cout << "3. Знайти маршрути за пунктом\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice)
        {
        case 1: AddRoute(filename); break;
        case 2: ShowAllRoutes(filename); break;
        case 3: FindRoutesByPoint(filename); break;
        case 0: cout << "Роботу завершено.\n"; break;
        default: cout << "Некоректний вибір.\n";
        }
    } while (choice != 0);

    return 0;
}
