#include <windows.h>
#include <iostream>
#include <string>
#include <deque>
#include <vector>
#include <algorithm>
#include <random>
#include <cstdlib>

using namespace std;

/**
 * @brief Класс, представляющий студента.
 */
class Student {
private:
    string name;            ///< Имя студента.
    double average_grade;   ///< Средний балл.

public:
    /**
     * @brief Конструктор студента.
     * @param n Имя.
     * @param g Средний балл.
     */
    Student(const string& n, double g) : name(n), average_grade(g) {}

    /**
     * @brief Получить имя студента.
     * @return Имя.
     */
    string getName() const { return name; }

    /**
     * @brief Получить средний балл.
     * @return Балл.
     */
    double getGrade() const { return average_grade; }

    /**
     * @brief Изменить средний балл.
     * @param g Новый балл.
     */
    void setGrade(double g) { average_grade = g; }

    /**
     * @brief Вывести информацию о студенте.
     */
    void print() const {
        cout << name << " (Балл: " << average_grade << ")\n";
    }
};

/**
 * @brief Функция высшего порядка для создания компаратора.
 *
 * Возвращает лямбда-функцию, которая сравнивает студентов по баллу
 * в зависимости от параметра ascending.
 *
 * @param ascending true — по возрастанию, false — по убыванию.
 * @return Лямбда-компаратор.
 */
auto createGradeComparator(bool ascending) {
    return [ascending](const Student& a, const Student& b) {
        if (ascending) {
            return a.getGrade() < b.getGrade();
        }
        else {
            return a.getGrade() > b.getGrade();
        }
        };
}

/**
 * @brief Точка входа в программу с интерактивным меню.
 * @return 0 при успешном завершении.
 */
int main() {
    system("chcp 65001 > nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    mt19937 gen(random_device{}());
    uniform_real_distribution<double> grade_dist(2.0, 5.0);
    vector<string> names = { "Анна", "Алексей", "Борис", "Виктор", "Галина",
                             "Дмитрий", "Елена", "Андрей", "Жанна", "Иван",
                             "Ксения", "Леонид", "Мария", "Николай", "Ольга",
                             "Павел", "Роман", "Светлана", "Татьяна", "Ульяна" };

    deque<Student> students;
    for (int i = 0; i < 20; ++i) {
        students.emplace_back(names[i], grade_dist(gen));
    }

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== МЕНЮ  =====\n";
        cout << "1. Показать исходный список \n";
        cout << "2. Отсортировать по убыванию балла \n";
        cout << "3. Найти первого 'А' с баллом > 4.0 \n";
        cout << "4. Скопировать отличников (> 4.5) в vector \n";
        cout << "5. Начислить надбавку \n";
        cout << "6. Сортировать отличников \n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear(); cin.ignore(10000, '\n'); continue;
        }

        if (choice == 1) {
            cout << "\n--- Исходный список ---\n";
            for (const auto& s : students) s.print();
        }
        else if (choice == 2) {
            cout << "\n--- Сортировка по убыванию балла ---\n";
            sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
                return a.getGrade() > b.getGrade();
                });
            for (const auto& s : students) s.print();
        }
        else if (choice == 3) {
            cout << "\n--- Поиск 'А' с баллом > 4.0 ---\n";
            auto it = find_if(students.begin(), students.end(), [](const Student& s) {
                return !s.getName().empty() && s.getName()[0] == 'А' && s.getGrade() > 4.0;
                });
            if (it != students.end()) {
                cout << "Найден: ";
                it->print();
            }
            else {
                cout << "Студент не найден.\n";
            }
        }
        else if (choice == 4) {
            cout << "\n--- Копирование отличников (> 4.5) ---\n";
            vector<Student> excellent_students;
            copy_if(students.begin(), students.end(), back_inserter(excellent_students), [](const Student& s) {
                return s.getGrade() > 4.5;
                });
            if (excellent_students.empty()) cout << "Отличников нет.\n";
            else {
                for (const auto& s : excellent_students) s.print();
            }
        }
        else if (choice == 5) {
            cout << "\n--- Начисление надбавки (+0.3) ---\n";
            double grade_bonus = 0.3;
            cout << "До надбавки:\n";
            for (const auto& s : students) s.print();

            auto applyBonus = [grade_bonus](Student& s) {
                s.setGrade(s.getGrade() + grade_bonus);
                };
            for_each(students.begin(), students.end(), applyBonus);

            cout << "\nПосле надбавки:\n";
            for (const auto& s : students) s.print();
        }
        else if (choice == 6) {
            cout << "\n--- Сортировка отличников (Функция высшего порядка) ---\n";
            vector<Student> excellent_students;
            copy_if(students.begin(), students.end(), back_inserter(excellent_students), [](const Student& s) {
                return s.getGrade() > 4.5;
                });

            if (excellent_students.empty()) {
                cout << "Отличников нет.\n";
            }
            else {
                bool asc;
                cout << "Сортировать по возрастанию? (1 - да, 0 - нет): ";
                cin >> asc;

                auto comparator = createGradeComparator(asc);
                sort(excellent_students.begin(), excellent_students.end(), comparator);

                for (const auto& s : excellent_students) s.print();
            }
        }
    }
    return 0;
}