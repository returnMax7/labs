#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <sstream>
#include <string>
#include "OneList.h"
#include "DoubleList.h"

using namespace std;

const char* Svyaz(const OneList<char>&) { return " -> "; }
const char* Svyaz(const DoubleList<char>&) { return " <-> "; }
const char* TipSpiska(const OneList<char>&) { return "Односвязный список"; }
const char* TipSpiska(const DoubleList<char>&) { return "Двухсвязный список"; }

void PokazatAdres(const char* nazvanie, const void* adres)
{
    cout << nazvanie;
    if (adres == nullptr)
        cout << "nullptr";
    else
        cout << adres;
    cout << "\n";
}

void PokazatAdresa(const OneList<char>& stroka, int index)
{
    PokazatAdres("Адрес текущего узла: ", stroka.nodeAddress(index));
    PokazatAdres("next (следующий узел): ", stroka.nextAddress(index));
}

void PokazatAdresa(const DoubleList<char>& stroka, int index)
{
    PokazatAdres("Адрес текущего узла: ", stroka.nodeAddress(index));
    PokazatAdres("prev (предыдущий узел): ", stroka.previousAddress(index));
    PokazatAdres("next (следующий узел): ", stroka.nextAddress(index));
}

string VidSimvola(char bukva)
{
    if (bukva == '\t') return "\\t";
    if (bukva == '\r') return "\\r";
    if (bukva == '\n') return "\\n";
    if (bukva == '\\') return "\\\\";
    if (bukva == '"') return "\\\"";
    return string(1, bukva);
}

template<typename ListType>
void PokazatSostoyanie(const ListType& stroka, const char* operation, int index)
{
    if (stroka.empty())
    {
        cout << "\n" << operation << "\n";
        cout << "{}\nСписок пуст, текущего элемента нет.\n";
        return;
    }

    string vid = "{";
    size_t ukazatel = string::npos;
    for (int i = 0; i < stroka.size(); i++)
    {
        if (i != 0)
            vid += Svyaz(stroka);
        if (i == index)
        {
            ukazatel = vid.size() + 2;
            vid += "{";
        }
        vid += "\"" + VidSimvola(stroka[i]) + "\"";
        if (i == index)
            vid += "}";
    }
    vid += "}";
    if (index == stroka.size())
    {
        ukazatel = vid.size() + 1;
        vid += " iterator_end()";
    }

    cout << "\n" << operation << "\n";
    if (ukazatel != string::npos)
        cout << string(ukazatel, ' ') << "v\n";
    cout << vid << "\n";
    if (index >= 0 && index < stroka.size())
        PokazatAdresa(stroka, index);
    else if (index == stroka.size())
        cout << "Итератор в iterator_end(), текущего узла нет.\n";
}

bool ProchitatChislo(const char* podskazka, int& chislo)
{
    string vvod;
    while (true)
    {
        cout << podskazka;
        if (!getline(cin, vvod))
            return false;
        istringstream potok(vvod);
        if (potok >> chislo)
        {
            potok >> ws;
            if (potok.eof())
                return true;
        }
        cout << "Ошибка: введите целое число.\n";
    }
}

bool ProchitatSimvol(char& bukva)
{
    string vvod;
    while (true)
    {
        cout << "Введите один символ (пробел тоже допустим): ";
        if (!getline(cin, vvod))
            return false;
        if (vvod.size() == 1)
        {
            bukva = vvod[0];
            return true;
        }
        cout << "Ошибка: требуется ровно один символ.\n";
    }
}

char Strochnaya(char bukva)
{
    if ((bukva >= 'A' && bukva <= 'Z') || (bukva >= 'А' && bukva <= 'Я'))
        return char(bukva + 32);
    if (bukva == 'Ё')
        return 'ё';
    return bukva;
}

char Zaglavnaya(char bukva)
{
    if ((bukva >= 'a' && bukva <= 'z') || (bukva >= 'а' && bukva <= 'я'))
        return char(bukva - 32);
    if (bukva == 'ё')
        return 'Ё';
    return bukva;
}

bool Glasnaya(char bukva)
{
    bukva = Strochnaya(bukva);
    return bukva == 'a' || bukva == 'e' || bukva == 'i' ||
           bukva == 'o' || bukva == 'u' || bukva == 'y' ||
           bukva == 'а' || bukva == 'е' || bukva == 'ё' ||
           bukva == 'и' || bukva == 'о' || bukva == 'у' ||
           bukva == 'ы' || bukva == 'э' || bukva == 'ю' || bukva == 'я';
}


template<typename ListType>
void ObrabotatStroku(ListType& stroka)
{
    int kolichestvo = 0;
    for (int i = 0; i < stroka.size(); i++)
    {
        if (Glasnaya(stroka[i]))
            kolichestvo++;
    }
    cout << "Количество гласных: " << kolichestvo << "\n";

    if (kolichestvo < 5)
    {
        for (int index = 0; index < stroka.size(); )
        {
            if (Glasnaya(stroka[index]))
                stroka.removeAt(index);
            else
                index++;
        }
    }
    else if (kolichestvo > 5)
    {
        for (int index = 0; index < stroka.size(); )
        {
            char bukva = stroka[index];
            if (Glasnaya(bukva))
            {
                stroka.insert(index + 1, Strochnaya(bukva));
                stroka[index] = Zaglavnaya(bukva);
                index += 2; 
            }
            else
                index++;
        }
    }
    else
        cout << "Ровно 5 гласных: строка остаётся без изменений.\n";
}

template<typename ListType>
void VypolnitZadanie(ListType& stroka)
{
    cout << "Введите строку и нажмите Enter:\n";
    char bukva;
    while (cin.get(bukva) && bukva != '\n')
    {
        stroka.push_back(bukva);
    }
    if (!cin)
        return;

    PokazatSostoyanie(stroka, "Исходное состояние после ввода строки:", 0);
    typename ListType::Iterator tekushiy = stroka.iterator_begin();
    int poziciya = 0;

    while (true)
    {
        cout << "\n" << TipSpiska(stroka) << " — доступные операции\n";
        cout << "1. Добавить в начало — push_front(T)\n";
        cout << "2. Добавить в конец — push_back(T)\n";
        cout << "3. Вставить по индексу — insert(int, T)\n";
        cout << "4. Удалить последний — pop_back()\n";
        cout << "5. Удалить первый — pop_front()\n";
        cout << "6. Удалить все совпадающие значения — remove(T)\n";
        cout << "7. Количество элементов — size()\n";
        cout << "8. Первый элемент — front()\n";
        cout << "9. Последний элемент — back()\n";
        cout << "10. Проверить пустоту — empty()\n";
        cout << "11. Удалить по индексу — removeAt(int)\n";
        cout << "12. Очистить список — clear()\n";
        cout << "13. Итератор ++ — к следующему элементу\n";
        cout << "14. Итератор -- — к предыдущему элементу\n";
        cout << "15. Применить вариант обработки гласных\n";
        cout << "16. Ввести строку заново\n";
        cout << "0. Выход\n";

        int operation;
        if (!ProchitatChislo("Ваш выбор: ", operation) || operation == 0)
            return;
        if (operation < 1 || operation > 16)
        {
            cout << "Ошибка: выберите пункт от 0 до 16.\n";
            continue;
        }



        int index;
        switch (operation)
        {
        case 1:
        case 2:
            if (!ProchitatSimvol(bukva))
                return;
            if (operation == 1)
                stroka.push_front(bukva);
            else
                stroka.push_back(bukva);
            break;
        case 3:
            if (!ProchitatChislo("Индекс вставки (от 0 до size): ", index))
                return;
            if (index < 0 || index > stroka.size())
            {
                cout << "Ошибка: индекс вне списка.\n";
                continue;
            }
            if (!ProchitatSimvol(bukva))
                return;
            stroka.insert(index, bukva);
            break;
        case 4:
        case 5:
        case 8:
        case 9:
            if (stroka.empty())
            {
                cout << "Список пуст.\n";
                PokazatSostoyanie(stroka, "Текущее состояние:", 0);
                continue;
            }
            if (operation == 4)
                stroka.pop_back();
            else if (operation == 5)
                stroka.pop_front();
            else if (operation == 8)
            {
                bukva = stroka.front();
                cout << "Первый элемент: \"" << VidSimvola(bukva) << "\"\n";
            }
            else
            {
                bukva = stroka.back();
                cout << "Последний элемент: \"" << VidSimvola(bukva) << "\"\n";
            }
            break;
        case 6:
            if (!ProchitatSimvol(bukva))
                return;
            stroka.remove(bukva);
            break;
        case 7:
            cout << "Количество элементов: " << stroka.size() << "\n";
            break;
        case 10:
            cout << (stroka.empty() ? "Список пуст.\n" : "Список не пуст.\n");
            break;
        case 11:
            if (!ProchitatChislo("Индекс удаляемого элемента: ", index))
                return;
            if (index < 0 || index >= stroka.size())
            {
                cout << "Ошибка: индекс вне списка.\n";
                continue;
            }
            stroka.removeAt(index);
            break;
        case 12:
            stroka.clear();
            break;
        case 13:
            if (stroka.empty())
            {
                cout << "Список пуст, текущего элемента нет.\n";
                continue;
            }
            if (poziciya == stroka.size())
            {
                cout << "Итератор уже находится в iterator_end().\n";
                continue;
            }
            ++tekushiy;
            poziciya++;
            break;
        case 14:
            if (stroka.empty())
            {
                cout << "Список пуст, текущего элемента нет.\n";
                continue;
            }
            if (poziciya == 0)
            {
                cout << "Переход назад невозможен: достигнуто начало списка.\n";
                continue;
            }
            --tekushiy;
            poziciya--;
            break;
        case 15:
            ObrabotatStroku(stroka);
            break;
        case 16:
            stroka.clear();
            cout << "Введите новую строку и нажмите Enter:\n";
            while (cin.get(bukva) && bukva != '\n')
            {
                stroka.push_back(bukva);
            }
            if (!cin)
                return;
            break;
        }

        if ((operation >= 1 && operation <= 6) ||
            operation == 11 || operation == 12 || operation == 15 || operation == 16)
        {
            tekushiy = stroka.iterator_begin();
            poziciya = 0;
            if (!stroka.empty())
                cout << "Итератор установлен в начало списка.\n";
        }
        PokazatSostoyanie(stroka, "Состояние после операции:", poziciya);
        const ListType& rezultat = stroka;
        cout << "Текущая строка: ";
        for (int i = 0; i < rezultat.size(); i++)
            cout << rezultat[i];
        cout << "\n";
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    int variant;
    while (true)
    {
        cout << "1. Односвязный список\n";
        cout << "2. Двухсвязный список\n";
        cout << "0. Выход\n";
        if (!ProchitatChislo("Выберите тип списка: ", variant) || variant == 0)
            return 0;
        if (variant == 1 || variant == 2)
            break;
        cout << "Ошибка: введите 0, 1 или 2.\n";
    }

    if (variant == 1)
    {
        OneList<char> stroka;
        VypolnitZadanie(stroka);
    }
    else
    {
        DoubleList<char> stroka;
        VypolnitZadanie(stroka);
    }
    return 0;
}
