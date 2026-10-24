#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <map>
#include <algorithm>

using namespace std;

mt19937 gen(random_device{}());

/**
 * @brief Генерирует случайное целое число в диапазоне [a, b].
 * @param a Нижняя граница.
 * @param b Верхняя граница.
 * @return Случайное целое число.
 */
int rand_int(int a, int b) {
    uniform_int_distribution<int> d(a, b);
    return d(gen);
}

/**
 * @brief Генерирует случайное вещественное число в диапазоне [a, b].
 * @param a Нижняя граница.
 * @param b Верхняя граница.
 * @return Случайное вещественное число.
 */
double rand_double(double a, double b) {
    uniform_real_distribution<double> d(a, b);
    return d(gen);
}

/**
 * @brief Базовый класс медицинского препарата.
 *
 * Содержит общие поля для всех типов препаратов. Поля инкапсулированы (protected),
 * чтобы наследники могли иметь к ним прямой доступ, но снаружи они скрыты.
 * Используются виртуальные методы для реализации полиморфизма.
 */
class Medicine {
protected:
    string name;            
    int shelf_life;         
    double price;           
    int quantity;           
    int initial_quantity;   
    int production_day;     
    string storage_rule;    

public:
    /**
     * @brief Конструктор с параметрами для создания препарата.
     * @param n Название.
     * @param life Срок годности.
     * @param p Цена.
     * @param qty Начальное количество.
     * @param prod_day День производства.
     */
    Medicine(const string& n, int life, double p, int qty, int prod_day)
        : name(n), shelf_life(life), price(p), quantity(qty),
        initial_quantity(qty), production_day(prod_day) {
    }

    /**
     * @brief Виртуальный деструктор.
     *
     * Необходим, чтобы при удалении объекта через указатель базового класса
     * корректно вызывался деструктор наследника (иначе будет утечка памяти).
     */
    virtual ~Medicine() {}

    /**
     * @brief Применяет препарат (виртуальный метод).
     *
     
     */
    virtual void apply() const {
        cout << "Применён препарат: " << name << "\n";
    }

    /**
     * @brief Проверяет, просрочен ли препарат на текущий день.
     *
     * Срок годности истек, если (текущий день - день производства) >= срок годности.
     *
     * @param current_day Текущий день симуляции.
     * @return true, если препарат просрочен, иначе false.
     */
    virtual bool is_expired(int current_day) const {
        return (current_day - production_day) >= shelf_life;
    }

    /**
     * @brief Возвращает правило хранения препарата.
     * @return Строка с правилами хранения.
     */
    virtual string get_storage_rule() const { return storage_rule; }

    /**
     * @brief Выводит информацию о препарате в консоль.
     */
    virtual void print_info() const {
        cout << name << " | срок: " << shelf_life
            << " дн | цена: " << price
            << " | кол-во: " << quantity
            << " | произв. день: " << production_day;
    }

    string get_name() const { return name; }
    int get_quantity() const { return quantity; }
    int get_initial_quantity() const { return initial_quantity; }
    double get_price() const { return price; }
    int get_production_day() const { return production_day; }
    int get_shelf_life() const { return shelf_life; }

    void set_quantity(int q) { quantity = q; }
    void reduce(int amount) { quantity -= amount; }
};

/**
 * @brief Класс Таблетки (наследник Medicine).
 *
 * Имеет специфическое поле "дозировка".
 */
class Pill : public Medicine { 
private:
    double dosage;  

public:
    /**
     * @brief Конструктор таблеток.
     * @param dose Специфический параметр — дозировка.
     */
    Pill(const string& n, int life, double p, int qty, int prod_day, double dose)
        : Medicine(n, life, p, qty, prod_day), dosage(dose) {
        storage_rule = "Хранить при 15-25 C, в сухом месте";
    }

    /**
     * @brief Применение таблетки.
     */
    void apply() const override {
        cout << "Принята таблетка " << name << " (" << dosage << " мг)\n";
    }

    /**
     * @brief Печать информации о таблетках (переопределение).
     */
    void print_info() const override {
        Medicine::print_info();
        cout << " | дозировка: " << dosage << " мг [Таблетки]\n";
    }
};


/**
 * @brief Класс Сироп (наследник Medicine).
 *
 * Имеет специфическое поле "объем". Правило хранения: при 5-15 C, не замораживать.
 */
class Syrup : public Medicine {
private:
    double volume;  

public:
    /**
     * @brief Конструктор сиропа.
     * @param vol Специфический параметр — объем.
     */
    Syrup(const string& n, int life, double p, int qty, int prod_day, double vol)
        : Medicine(n, life, p, qty, prod_day), volume(vol) {
        storage_rule = "Хранить при 5-15 C, не замораживать";
    }

    /**
     * @brief Применение сиропа (переопределение).
     */
    void apply() const override {
        cout << "Выпит сироп " << name << " (" << volume << " мл)\n";
    }

    /**
     * @brief Печать информации о сиропе (переопределение).
     */
    void print_info() const override {
        Medicine::print_info();
        cout << " | объём: " << volume << " мл [Сироп]\n";
    }
};

/**
 * @brief Класс Мазь (наследник Medicine).
 *
 * Имеет специфическое поле "вес". Правило хранения: при 5-20 C, в тёмном месте.
 */
class Ointment : public Medicine {
private:
    double weight;  

public:
    /**
     * @brief Конструктор мази.
     * @param w Специфический параметр — вес.
     */
    Ointment(const string& n, int life, double p, int qty, int prod_day, double w)
        : Medicine(n, life, p, qty, prod_day), weight(w) {
        storage_rule = "Хранить при 5-20 C, в тёмном месте";
    }

    /**
     * @brief Применение мази (переопределение).
     */
    void apply() const override {
        cout << "Нанесена мазь " << name << " (" << weight << " г)\n";
    }

    /**
     * @brief Печать информации о мази (переопределение).
     */
    void print_info() const override {
        Medicine::print_info();
        cout << " | вес: " << weight << " г [Мазь]\n";
    }
};

/**
 * @brief Класс Аптека. Управляет складом, продажами и отчетностью.
 *
 * Хранит вектор указателей на базовый класс Medicine (полиморфизм),
 * ведет учет баланса, ежедневной выручки, истории продаж и просрочек.
 */
class Pharmacy {
private:
    vector<Medicine*> medicines;    
    double balance;                 
    double daily_revenue;           
    vector<string> sold_today;      
    vector<string> expired_today;   
    map<string, pair<int, double>> stats; 

public:
    /**
     * @brief Конструктор аптеки.
     * Устанавливает начальный баланс 50 000 руб.
     */
    Pharmacy() : balance(50000.0), daily_revenue(0.0) {}

    /**
     * @brief Деструктор аптеки.
     * Освобождает память, выделенную под каждый препарат.
     */
    ~Pharmacy() {
        for (auto* m : medicines) delete m;
    }

    /**
     * @brief Добавляет новый препарат на склад.
     * @param m Указатель на созданный препарат.
     */
    void add(Medicine* m) { medicines.push_back(m); }

    /**
     * @brief Автоматически списывает все просроченные препараты.
     * @param current_day Текущий день симуляции.
     */
    void remove_expired(int current_day) {
        for (auto it = medicines.begin(); it != medicines.end(); ) {
            if ((*it)->is_expired(current_day)) {
                expired_today.push_back((*it)->get_name());
                delete* it;
                it = medicines.erase(it);
            }
            else ++it;
        }
    }

    /**
     * @brief Продажа препарата по индексу.
     * Проверяет срок годности и наличие. Уменьшает остаток, пополняет баланс.
     * @param index Индекс препарата в векторе.
     * @param amount Количество для продажи.
     * @param discount Скидка в процентах (0, если нет).
     * @param current_day Текущий день (для проверки срока).
     * @return true, если продажа успешна, false в противном случае.
     */
    bool sell(int index, int amount, double discount, int current_day) {
        if (index < 0 || index >= (int)medicines.size()) return false;
        Medicine* m = medicines[index];
        if (m->is_expired(current_day)) return false;
        if (m->get_quantity() < amount) return false;

        double cost = m->get_price() * amount * (1.0 - discount / 100.0);
        m->reduce(amount);
        balance += cost;
        daily_revenue += cost;

        stats[m->get_name()].first += amount;
        stats[m->get_name()].second += cost;

        sold_today.push_back(m->get_name() + " x" + to_string(amount)
            + " = " + to_string((int)cost) + " руб");
        return true;
    }

    /**
     * @brief Сбрасывает статистику текущего дня.
     */
    void reset_daily() {
        daily_revenue = 0.0;
        sold_today.clear();
        expired_today.clear();
    }

    /**
     * @brief Выводит отчет за конкретный день.
     * @param day Номер дня.
     */
    void print_report(int day) {
        cout << "\n=== День " << day << " ===\n";
        cout << "Продано: ";
        if (sold_today.empty()) cout << "(никого)";
        else for (auto& s : sold_today) cout << "\n  - " << s;
        cout << "\nПросрочено (списано): ";
        if (expired_today.empty()) cout << "(нет)";
        else for (auto& e : expired_today) cout << "\n  - " << e;
        cout << "\nВыручка за день: " << (int)daily_revenue << " руб\n";
        cout << "Остаток на складе: " << medicines.size() << " препаратов\n";
        cout << "Баланс: " << (int)balance << " руб\n";
    }

    /**
     * @brief Возвращает общее количество единиц товара на складе.
     */
    int total_items() const {
        int total = 0;
        for (auto* m : medicines) total += m->get_quantity();
        return total;
    }

    /**
     * @brief Печатает информацию о всех препаратах на складе.
     */
    void print_all() const {
        for (auto* m : medicines) m->print_info();
    }

    /**
     * @brief Возвращает ссылку на вектор препаратов (для симуляции).
     */
    vector<Medicine*>& get_medicines() { return medicines; }

    /**
     * @brief Пополняет запас препарата, если его остаток упал ниже 10% от начального.
     * @param day Текущий день (для логов).
     */
    void restock_if_needed(int day) {
        for (auto* m : medicines) {
            if (m->get_quantity() < m->get_initial_quantity() * 0.1) {
                m->set_quantity(m->get_initial_quantity());
                cout << "  [Пополнение] " << m->get_name() << " до "
                    << m->get_initial_quantity() << " шт\n";
            }
        }
    }

    /**
     * @brief Печатает анализ рентабельности (сколько продано и выручено по каждому).
     */
    void print_profitability() const {
        cout << "\n=== Анализ рентабельности ===\n";
        for (auto& p : stats) {
            cout << p.first << ": продано " << p.second.first
                << " шт, выручка " << (int)p.second.second << " руб\n";
        }
    }

    /**
     * @brief Возвращает текущий баланс.
     */
    double get_balance() const { return balance; }
};

/**
 * @brief Проверяет, является ли день зимним (в контексте симуляции).
 * Зима моделируется как дни 1-30 и 61-90.
 * @param day Номер дня.
 * @return true, если зима.
 */
bool is_winter(int day) {
    return (day <= 30) || (day >= 61 && day <= 90);
}

/**
 * @brief Генерирует случайный объект "Таблетки".
 */
Medicine* create_random_pill(int day) {
    vector<string> names = { "Аспирин", "Парацетамол", "Ибупрофен", "Анальгин" };
    string n = names[rand_int(0, names.size() - 1)];
    return new Pill(n, rand_int(30, 365), rand_double(50, 500),
        rand_int(20, 50), rand_int(1, max(1, day)),
        rand_double(100, 500));
}

/**
 * @brief Генерирует случайный объект "Сироп".
 */
Medicine* create_random_syrup(int day) {
    vector<string> names = { "Кашель-Стоп", "ТераФлю", "Бронхолитин", "Грипп-Стоп" };
    string n = names[rand_int(0, names.size() - 1)];
    return new Syrup(n, rand_int(30, 365), rand_double(100, 600),
        rand_int(20, 50), rand_int(1, max(1, day)),
        rand_double(100, 500));
}

/**
 * @brief Генерирует случайный объект "Мазь".
 */
Medicine* create_random_ointment(int day) {
    vector<string> names = { "Гепарин", "Левомеколь", "Вишневского", "Спасатель" };
    string n = names[rand_int(0, names.size() - 1)];
    return new Ointment(n, rand_int(30, 365), rand_double(50, 400),
        rand_int(20, 50), rand_int(1, max(1, day)),
        rand_double(20, 100));
}

/**
 * @brief Запрашивает у пользователя параметры симуляции.
 * @param days Сюда запишется количество дней (по ссылке).
 * @param report_freq Сюда запишется частота вывода отчетов.
 */
void ask_simulation_params(int& days, int& report_freq) {
    cout << "Введите количество дней для симуляции (рекомендуется 90): ";
    cin >> days;
    if (days <= 0 || days > 1000) {
        days = 90;
        cout << "Некорректный ввод. Установлено 90 дней.\n";
    }

    cout << "Как часто выводить отчет? (1 - каждый день, 10 - раз в 10 дней): ";
    cin >> report_freq;
    if (report_freq <= 0) report_freq = 10;
}

/**
 * @brief Запускает интерактивную симуляцию аптеки.
 *
 * Пользователь вводит количество дней и частоту отчетов.
 * Программа сама генерирует препараты, покупателей и ведет учет.
 */
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Pharmacy pharmacy;

    
    
    int sim_days = 90;
    int report_freq = 10;
    ask_simulation_params(sim_days, report_freq);

    
    cout << "\nХотите добавить свой препарат перед стартом? (1 - да, 0 - нет): ";
    int add_custom;
    cin >> add_custom;
    if (add_custom == 1) {
        string name;
        int life, qty, prod_day;
        double price;
        cout << "Введите название: "; cin >> name;
        cout << "Введите срок годности (дней): "; cin >> life;
        cout << "Введите цену: "; cin >> price;
        cout << "Введите количество: "; cin >> qty;
        cout << "Введите день производства: "; cin >> prod_day;

        
        pharmacy.add(new Pill(name, life, price, qty, prod_day, 500));
        cout << "Препарат успешно добавлен!\n";
    }

    
    int pills_count = rand_int(15, 30);
    int syrups_count = rand_int(15, 30);
    int ointments_count = rand_int(15, 30);

    for (int i = 0; i < pills_count; ++i)     pharmacy.add(create_random_pill(1));
    for (int i = 0; i < syrups_count; ++i)    pharmacy.add(create_random_syrup(1));
    for (int i = 0; i < ointments_count; ++i) pharmacy.add(create_random_ointment(1));

    cout << "\nСгенерировано препаратов: Таблеток - " << pills_count
        << ", Сиропов - " << syrups_count << ", Мази - " << ointments_count << "\n";
    cout << "Нажмите Enter для старта симуляции...\n";
    cin.ignore(10000, '\n');
    cin.get();

    
    for (int day = 1; day <= sim_days; ++day) {
        pharmacy.reset_daily();
        pharmacy.remove_expired(day);

        int buyers = is_winter(day) ? rand_int(10, 20) : rand_int(5, 20);

        for (int b = 0; b < buyers; ++b) {
            int items = rand_int(1, 3);
            for (int it = 0; it < items; ++it) {
                auto& meds = pharmacy.get_medicines();
                if (meds.empty()) break;
                int idx = rand_int(0, meds.size() - 1);
                int amount = rand_int(1, 3);
                double discount = (rand_int(0, 100) < 30) ? rand_int(5, 15) : 0;
                pharmacy.sell(idx, amount, discount, day);
            }
        }

        pharmacy.restock_if_needed(day);

        if (day % report_freq == 0 || day == 1 || day == sim_days) {
            pharmacy.print_report(day);
        }
    }

    
    cout << "\n===== ИТОГ СИМУЛЯЦИИ =====\n";
    cout << "Финальный баланс: " << (int)pharmacy.get_balance() << " руб\n";
    pharmacy.print_profitability();

    return 0;
}