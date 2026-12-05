#include <iostream>
#include <clocale>
#include <cstring>
#include <cstdio>
using namespace std;

struct Owner {
    char surname[50];
    char name[50];
    char patronymic[50];
    char number_car[20];      
    char tech_passport[30];   
    char registration[100];    
};
void InputOwner(Owner& owner) {
    cout << "Введите фамилию: ";
    cin >> owner.surname;
    cout << "Введите имя: ";
    cin >> owner.name;
    cout << "Введите отчество: ";
    cin >> owner.patronymic;
    cout << "Введите номер автомобиля (без пробелов): ";
    cin >> owner.number_car;
    cout << "Введите номер техпаспорта (без пробелов): ";
    cin >> owner.tech_passport;
    cout << "Введите отделение регистрации ГАИ (без пробелов): ";
    cin >> owner.registration;
}

void PrintOwner(const Owner& owner) {
    cout << "ФИО: " << owner.surname << " " << owner.name << " " << owner.patronymic << endl;
    cout << "Номер авто: " << owner.number_car << endl;
    cout << "Техпаспорт: " << owner.tech_passport << endl;
    cout << "Регистрация: " << owner.registration << endl;
}
void PrintFile(const char* filename){
    FILE* f = fopen(filename,"rb");
    if (!f) return;
    Owner owner;
    cout << "\n--- Содержимое файла ---\n";
    while (fread(&owner, sizeof(Owner), 1, f) == 1) {
        PrintOwner(owner);
    }
    fclose(f);
}
void DeleteByCarNumber(const char* filename, const char* carNumber) {
    FILE* f_in = fopen(filename, "rb");
    FILE* f_out = fopen("temp.bin", "wb");
    if (!f_in || !f_out) {
        cout << "Ошибка открытия файлов!" << endl;
        return;
    }
    Owner owner;
    bool deleted = false;
    while (fread(&owner, sizeof(Owner), 1, f_in) == 1) {
        if (strcmp(owner.number_car, carNumber) != 0) {
            fwrite(&owner, sizeof(Owner), 1, f_out); // пишем всех, кроме удаляемого
        } else {
            deleted = true;
        }
    }
    fclose(f_in);
    fclose(f_out);
    remove(filename);         // удаляем старый файл
    rename("temp.bin", filename); // переименовываем вспомогательный
    if (deleted) cout << "Элемент с номером " << carNumber << " удален.\n";
    else cout << "Элемент с номером " << carNumber << " не найден.\n";
}
void AddTwoBeforeSurname(const char* filename, const char* targetSurname) {
    FILE* f_in = fopen(filename, "rb");
    FILE* f_out = fopen("temp.bin", "wb");
    if (!f_in || !f_out) {
        cout << "Ошибка открытия файлов!" << endl;
        return;
    }
    Owner owner;
    bool found = false;
    while (fread(&owner, sizeof(Owner), 1, f_in) == 1) {
        if (!found && strcmp(owner.surname, targetSurname) == 0) {
            cout << "\n--- Ввод 1-го нового элемента ---\n";
            Owner newOwner1;
            InputOwner(newOwner1);
            fwrite(&newOwner1, sizeof(Owner), 1, f_out);
            cout << "--- Ввод 2-го нового элемента ---\n";
            Owner newOwner2;
            InputOwner(newOwner2);
            fwrite(&newOwner2, sizeof(Owner), 1, f_out);

            found = true;
        }
        fwrite(&owner, sizeof(Owner), 1, f_out);
    }
    fclose(f_in);
    fclose(f_out);
    remove(filename);
    rename("temp.bin", filename);
    if (found) cout << "2 элемента добавлены перед " << targetSurname << ".\n";
    else cout << "Владелец с фамилией " << targetSurname << " не найден.\n";
}
int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    const char* filename = "owners.bin";
    int N = 5;
    cout << "Введите данные для " << N << " владельцев:\n";
    FILE* f = fopen(filename, "wb");
    if (!f) {
        cout << "Ошибка создания файла!" << endl;
        return 1;
    }
    for (int i = 0; i < N; ++i) {
        cout << "\nВладелец №" << i + 1 << ":\n";
        Owner owner;
        InputOwner(owner);
        fwrite(&owner, sizeof(Owner), 1, f); // запись в файл
    }
    fclose(f);
    PrintFile(filename);
    char carToDelete[20];
    cout << "\nВведите номер автомобиля для удаления: ";
    cin >> carToDelete;
    DeleteByCarNumber(filename, carToDelete);
    char surnameToFind[50];
    cout << "\nВведите фамилию, ПЕРЕД которой нужно добавить 2 элемента: ";
    cin >> surnameToFind;
    AddTwoBeforeSurname(filename, surnameToFind);
    PrintFile(filename);
    return 0;
}
