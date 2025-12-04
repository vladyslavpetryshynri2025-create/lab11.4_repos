#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h> 

using namespace std;

struct CheckResult {
    bool isValid;
    int finalBalance;
    string message;
};

void Menu(const char* inputFile, const char* outputFile);
void CreateInputFile(const char* filename);
void ProcessFiles(const char* inputFile, const char* outputFile);

string InputLine();
CheckResult CheckBraces(const char* filename);
void WriteCheckResult(ofstream& f, const CheckResult& res);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char inputFile[100];
    char outputFile[100] = "result.txt";

    cout << "Введіть ім'я вхідного файлу (наприклад, code.c): ";
    cin.getline(inputFile, 99);

    Menu(inputFile, outputFile);

    return 0;
}

void Menu(const char* inputFile, const char* outputFile)
{
    int menuItem;
    do {
        cout << endl << "Виберіть дію:" << endl;
        cout << " [1] - Створити вхідний файл" << endl;
        cout << " [2] - Обробити файл" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "=====================================" << endl;
        cout << "Введіть номер пункту: ";
        cin >> menuItem;
        cin.ignore();

        switch (menuItem)
        {
        case 1:
            CreateInputFile(inputFile);
            break;
        case 2:
            ProcessFiles(inputFile, outputFile);
            break;
        case 0:
            cout << "Робота завершена." << endl;
            break;
        default:
            cout << "Помилка: Невірний пункт меню" << endl;
        }
    } while (menuItem != 0);
}

string InputLine()
{
    string line;
    cout << "Введіть рядок коду: ";
    getline(cin, line);
    return line;
}

void CreateInputFile(const char* filename)
{
    ofstream fout(filename);
    if (!fout.is_open()) {
        cerr << "Помилка відкриття файлу для запису" << endl;
        return;
    }

    char ch;
    cout << endl << "--- Створення файлу з кодом ---" << endl;
    do {
        string line = InputLine();
        fout << line << endl;

        cout << "Додати ще рядок? (y/n): ";
        cin >> ch;
        cin.ignore();
    } while (ch == 'y' || ch == 'Y');

    fout.close();
    cout << "Вхідний файл успішно сформовано." << endl;
}

CheckResult CheckBraces(const char* filename)
{
    CheckResult res;
    res.isValid = true;
    res.finalBalance = 0;

    ifstream fin(filename);
    if (!fin.is_open()) {
        res.isValid = false;
        res.message = "Не вдалося відкрити файл для перевірки.";
        return res;
    }

    char ch;
    int lineNum = 1;

    while (fin.get(ch)) {
        if (ch == '\n') {
            lineNum++;
        }
        if (ch == '{') {
            res.finalBalance++;
        }
        else if (ch == '}') {
            res.finalBalance--;
            if (res.finalBalance < 0) {
                res.isValid = false;
                res.message = "Помилка: зайва закриваюча дужка '}' у рядку " + to_string(lineNum);
                fin.close();
                return res;
            }
        }
    }
    fin.close();

    if (res.finalBalance == 0) {
        res.isValid = true;
        res.message = "Дужки розставлені правильно.";
    }
    else {
        res.isValid = false;
        res.message = "Помилка: не вистачає закриваючих дужок (незакриті '{').";
    }

    return res;
}

void WriteCheckResult(ofstream& f, const CheckResult& res)
{
    f << "--- Звіт перевірки ---" << endl;
    f << "Статус: " << (res.isValid ? "OK" : "ERROR") << endl;
    f << "Деталі: " << res.message << endl;
    if (!res.isValid && res.finalBalance > 0) {
        f << "Кількість незакритих дужок: " << res.finalBalance << endl;
    }
}

void ProcessFiles(const char* inputFile, const char* outputFile)
{
    CheckResult result = CheckBraces(inputFile);

    ofstream fout(outputFile);
    if (!fout.is_open()) {
        cerr << "Помилка: Не вдалося створити вихідний файл (" << outputFile << ")" << endl;
        return;
    }

    cout << endl << "Результат аналізу:" << endl;
    cout << result.message << endl;

    WriteCheckResult(fout, result);

    fout.close();
    cout << "Результати збережено у файл: " << outputFile << endl;
}