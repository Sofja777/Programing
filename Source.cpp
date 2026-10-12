#include <windows.h>
#include <iostream>
#include <string>

/**
 * @brief Умная лампа: яркость и флаг включения.
 */
struct Light {
    int brightness;
    bool is_on;
};

/**
 * @brief Умный термостат: целевая температура и флаг нагрева.
 */
struct Thermostat {
    double target_temp;
    bool is_heating;
};

/**
 * @brief Умная камера: разрешение и флаг записи.
 */
struct SecurityCamera {
    int resolution;
    bool is_recording;
};

/**
 * @brief Тип устройства: LIGHT, THERMOSTAT, CAMERA.
 */
enum class DeviceType { LIGHT, THERMOSTAT, CAMERA };

/**
 * @brief Возвращает название типа строкой.
 */
std::string type_to_string(DeviceType t) {
    if (t == DeviceType::LIGHT)      return "Light";
    if (t == DeviceType::THERMOSTAT) return "Thermostat";
    return "Camera";
}

/**
 * @brief Умное устройство.
 *
 * Хранит void*-указатель на данные, тип, флаг online и id.
 * Полиморфизм эмулируется через void* + enum + if/else.
 */
class SmartDevice {
private:
    void* device_data;
    DeviceType type;
    bool is_online;
    int id;

public:
    /**
     * @brief Конструктор по умолчанию. Пустое устройство.
     */
    SmartDevice()
        : device_data(nullptr), type(DeviceType::LIGHT),
        is_online(false), id(0) {
    }

    /**
     * @brief Конструктор с параметрами. Устройство с данными.
     */
    SmartDevice(void* data, DeviceType t, bool online, int device_id)
        : device_data(data), type(t), is_online(online), id(device_id) {
    }

    /**
     * @brief Конструктор копирования — глубокое копирование через new.
     */
    SmartDevice(const SmartDevice& other)
        : device_data(nullptr), type(other.type),
        is_online(other.is_online), id(other.id) {
        if (other.device_data == nullptr) return;
        if (other.type == DeviceType::LIGHT)
            device_data = new Light(*(Light*)other.device_data);
        else if (other.type == DeviceType::THERMOSTAT)
            device_data = new Thermostat(*(Thermostat*)other.device_data);
        else
            device_data = new SecurityCamera(*(SecurityCamera*)other.device_data);
    }

    /**
     * @brief Оператор копирующего присваивания. Защита от a = a.
     */
    SmartDevice& operator=(const SmartDevice& other) {
        if (this == &other) return *this;
        clear();
        type = other.type;
        is_online = other.is_online;
        id = other.id;
        if (other.device_data == nullptr) return *this;
        if (other.type == DeviceType::LIGHT)
            device_data = new Light(*(Light*)other.device_data);
        else if (other.type == DeviceType::THERMOSTAT)
            device_data = new Thermostat(*(Thermostat*)other.device_data);
        else
            device_data = new SecurityCamera(*(SecurityCamera*)other.device_data);
        return *this;
    }

    /**
     * @brief Конструктор перемещения — забирает указатель, обнуляет источник.
     */
    SmartDevice(SmartDevice&& other)
        : device_data(other.device_data), type(other.type),
        is_online(other.is_online), id(other.id) {
        other.device_data = nullptr;
    }

    /**
     * @brief Оператор перемещающего присваивания.
     */
    SmartDevice& operator=(SmartDevice&& other) {
        if (this == &other) return *this;
        clear();
        device_data = other.device_data;
        type = other.type;
        is_online = other.is_online;
        id = other.id;
        other.device_data = nullptr;
        return *this;
    }

    /**
     * @brief Деструктор — освобождает память.
     */
    ~SmartDevice() { clear(); }

    /**
     * @brief Отправляет команду устройству (полиморфизм через тип).
     */
    void send_command(const std::string& command) {
        if (!is_online) {
            std::cout << "  [!] Устройство #" << id << " не в сети\n";
            return;
        }
        if (type == DeviceType::LIGHT) {
            Light* l = (Light*)device_data;
            if (command == "on") { l->is_on = true;  std::cout << "  Лампа #" << id << " включена\n"; }
            if (command == "off") { l->is_on = false; std::cout << "  Лампа #" << id << " выключена\n"; }
        }
        else if (type == DeviceType::THERMOSTAT) {
            Thermostat* t = (Thermostat*)device_data;
            if (command == "on") { t->is_heating = true; std::cout << "  Термостат #" << id << " включён\n"; }
            if (command == "heat") { t->target_temp = 25.0; t->is_heating = true; std::cout << "  Температура #" << id << " = 25.0\n"; }
        }
        else {
            SecurityCamera* c = (SecurityCamera*)device_data;
            if (command == "on") { c->is_recording = true;  std::cout << "  Камера #" << id << " записывает\n"; }
            if (command == "off") { c->is_recording = false; std::cout << "  Камера #" << id << " остановлена\n"; }
        }
    }

    /**
     * @brief Печатает статус устройства (полиморфизм через тип).
     */
    void print_status() const {
        std::cout << "  #" << id << " [" << type_to_string(type) << "] "
            << (is_online ? "online" : "offline");
        if (type == DeviceType::LIGHT) {
            Light* l = (Light*)device_data;
            std::cout << " | on=" << (l->is_on ? "yes" : "no")
                << " | brightness=" << l->brightness;
        }
        else if (type == DeviceType::THERMOSTAT) {
            Thermostat* t = (Thermostat*)device_data;
            std::cout << " | heating=" << (t->is_heating ? "yes" : "no")
                << " | target=" << t->target_temp;
        }
        else {
            SecurityCamera* c = (SecurityCamera*)device_data;
            std::cout << " | recording=" << (c->is_recording ? "yes" : "no")
                << " | resolution=" << c->resolution;
        }
        std::cout << "\n";
    }

    /** @brief Геттеры. */
    DeviceType get_type()   const { return type; }
    bool       get_online() const { return is_online; }
    int        get_id()     const { return id; }

private:
    /**
     * @brief Освобождает память по правильному типу.
     */
    void clear() {
        if (device_data == nullptr) return;
        if (type == DeviceType::LIGHT)      delete (Light*)device_data;
        else if (type == DeviceType::THERMOSTAT) delete (Thermostat*)device_data;
        else                                delete (SecurityCamera*)device_data;
        device_data = nullptr;
    }
};

/**
 * @brief Менеджер умного дома: массив устройств.
 */
class SmartHome {
private:
    SmartDevice* devices;
    int count;
    int capacity;

public:
    /** @brief Конструктор по умолчанию — пустой дом. */
    SmartHome() : devices(nullptr), count(0), capacity(0) {}

    /** @brief Конструктор с параметрами — дом */
    SmartHome(int cap) : devices(nullptr), count(0), capacity(cap) {
        if (capacity > 0) devices = new SmartDevice[capacity];
        else capacity = 0;
    }

    /** @brief Конструктор копирования — глубоко копирует массив. */
    SmartHome(const SmartHome& other)
        : devices(nullptr), count(other.count), capacity(other.capacity) {
        if (capacity > 0) {
            devices = new SmartDevice[capacity];
            for (int i = 0; i < count; ++i)
                devices[i] = other.devices[i];
        }
    }

    /** @brief Оператор копирующего присваивания. */
    SmartHome& operator=(const SmartHome& other) {
        if (this == &other) return *this;
        delete[] devices;
        count = other.count;
        capacity = other.capacity;
        devices = nullptr;
        if (capacity > 0) {
            devices = new SmartDevice[capacity];
            for (int i = 0; i < count; ++i)
                devices[i] = other.devices[i];
        }
        return *this;
    }

    /** @brief Конструктор перемещения — забирает массив. */
    SmartHome(SmartHome&& other)
        : devices(other.devices), count(other.count), capacity(other.capacity) {
        other.devices = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    /** @brief Оператор перемещающего присваивания. */
    SmartHome& operator=(SmartHome&& other) {
        if (this == &other) return *this;
        delete[] devices;
        devices = other.devices;
        count = other.count;
        capacity = other.capacity;
        other.devices = nullptr;
        other.count = 0;
        other.capacity = 0;
        return *this;
    }

    /** @brief Деструктор — освобождает массив. */
    ~SmartHome() { delete[] devices; }

    /** @brief Добавляет устройство в дом. */
    void add_device(void* data, DeviceType t, bool online) {
        if (count >= capacity) {
            std::cout << "[!] Мест нет — устройство не добавлено\n";
            return;
        }
        devices[count] = SmartDevice(data, t, online, count + 1);
        ++count;
    }

    /** @brief Отправляет команду устройству по id. */
    void send_command(int id, const std::string& command) {
        for (int i = 0; i < count; ++i) {
            if (devices[i].get_id() == id) {
                devices[i].send_command(command);
                return;
            }
        }
        std::cout << "  Устройство #" << id << " не найдено\n";
    }

    /** @brief Печатает статус всех устройств. */
    void check_status() const {
        std::cout << "Устройств в доме: " << count << "\n";
        for (int i = 0; i < count; ++i)
            devices[i].print_status();
    }

    /** @brief Ищет устройства по типу, возвращает количество. */
    int find_by_type(DeviceType t) const {
        int found = 0;
        std::cout << "Устройства типа " << type_to_string(t) << ":\n";
        for (int i = 0; i < count; ++i) {
            if (devices[i].get_type() == t) {
                devices[i].print_status();
                ++found;
            }
        }
        if (found == 0) std::cout << "  (не найдено)\n";
        return found;
    }

    /** @brief Считает устройства в сети. */
    int count_online() const {
        int online = 0;
        for (int i = 0; i < count; ++i)
            if (devices[i].get_online()) ++online;
        return online;
    }

    /** @brief Удаляет устройство по id со сдвигом. */
    bool remove_device(int id) {
        for (int i = 0; i < count; ++i) {
            if (devices[i].get_id() == id) {
                for (int j = i; j < count - 1; ++j)
                    devices[j] = devices[j + 1];
                --count;
                return true;
            }
        }
        return false;
    }
};

/**
 * @brief Точка входа: демонстрация работы классов.
 */
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "===== Умный дом =====\n\n";

    SmartHome home(3);

    Light* lamp = new Light{ 50, false };
    home.add_device(lamp, DeviceType::LIGHT, true);

    Thermostat* thermo = new Thermostat{ 22.0, false };
    home.add_device(thermo, DeviceType::THERMOSTAT, true);

    SecurityCamera* cam = new SecurityCamera{ 1080, false };
    home.add_device(cam, DeviceType::CAMERA, false);

    std::cout << "--- Начальный статус ---\n";
    home.check_status();

    std::cout << "\n--- Отправка команд ---\n";
    home.send_command(1, "on");
    home.send_command(2, "heat");
    home.send_command(3, "on");

    std::cout << "\n--- Статус после команд ---\n";
    home.check_status();

    std::cout << "\n--- Поиск LIGHT ---\n";
    home.find_by_type(DeviceType::LIGHT);

    std::cout << "\nУстройств в сети: " << home.count_online() << "\n";

    std::cout << "\n--- Удаление #2 ---\n";
    if (home.remove_device(2)) std::cout << "  Удалено успешно\n";
    home.check_status();

    std::cout << "\n--- Копирование дома ---\n";
    SmartHome copy = home;
    std::cout << "  Копия online: " << copy.count_online() << "\n";

    std::cout << "\n--- Перемещение дома ---\n";
    SmartHome moved = std::move(home);
    std::cout << "  moved online: " << moved.count_online() << "\n";
    std::cout << "  home online (0): " << home.count_online() << "\n";

    std::cout << "\n===== Готово =====\n";
    return 0;
}