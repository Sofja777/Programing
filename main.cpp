#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <windows.h>

using namespace std;

/**
 * @brief Календарная дата.
 */
struct Date {
    int day;
    int month;
    int year;
};

/**
 * @brief Тип медиафайла.
 */
enum MediaType { AUDIO = 0, VIDEO = 1, IMAGE = 2, DOCUMENT = 3 };

/**
 * @brief Медиафайл с метаданными.
 */
struct MediaFile {
    int id;
    string filename;
    double size;
    MediaType type;
    Date creation_date;
};

/**
 * @brief Возвращает строковое имя типа.
 * @param t Тип медиафайла.
 * @return "Audio", "Video", "Image" или "Document".
 */
string typeToString(MediaType t) {
    if (t == AUDIO)    return "Audio";
    if (t == VIDEO)    return "Video";
    if (t == IMAGE)    return "Image";
    return "Document";
}

/**
 * @brief Генерирует N случайных медиафайлов.
 * @param n Количество файлов.
 * @return Вектор сгенерированных файлов.
 */
vector<MediaFile> generateFiles(int n) {
    string names[5] = { "song", "movie", "photo", "report", "clip" };
    string exts[5] = { ".mp3", ".mp4", ".png", ".pdf", ".wav" };

    vector<MediaFile> files;

    for (int i = 0; i < n; i++) {
        MediaFile f;
        f.id = i + 1;
        f.filename = names[rand() % 5] + to_string(i + 1) + exts[rand() % 5];
        f.size = 0.1 + (rand() % 20400) / 10.0;   // 0.1 .. 2040.0 МБ
        f.type = (MediaType)(rand() % 4);
        f.creation_date.day = 1 + rand() % 28;
        f.creation_date.month = 1 + rand() % 12;
        f.creation_date.year = 2000 + rand() % 25;   // 2000..2024
        files.push_back(f);
    }
    return files;
}

/**
 * @brief Печатает список файлов в консоль.
 * @param files Вектор файлов.
 */
void printFiles(vector<MediaFile> files) {
    if (files.empty()) {
        cout << "  (пусто)" << endl;
        return;
    }
    for (int i = 0; i < (int)files.size(); i++) {
        MediaFile f = files[i];
        cout << left
            << setw(4) << f.id
            << setw(18) << f.filename
            << setw(10) << typeToString(f.type)
            << setw(10) << fixed << setprecision(2) << f.size
            << f.creation_date.day << "."
            << f.creation_date.month << "."
            << f.creation_date.year << endl;
    }
}

/**
 * @brief Ищет файлы, имя которых содержит подстроку (без учёта регистра).
 * @param files Вектор файлов.
 * @param q Подстрока для поиска.
 * @return Вектор найденных файлов.
 */
vector<MediaFile> searchByName(vector<MediaFile> files, string q) {
    vector<MediaFile> res;

    string needle = q;
    for (int i = 0; i < (int)needle.size(); i++)
        needle[i] = tolower(needle[i]);

    for (int i = 0; i < (int)files.size(); i++) {
        string lower = files[i].filename;
        for (int j = 0; j < (int)lower.size(); j++)
            lower[j] = tolower(lower[j]);

        if (lower.find(needle) != string::npos)
            res.push_back(files[i]);
    }
    return res;
}

/**
 * @brief Фильтрует файлы по типу и минимальному размеру.
 * @param files Вектор файлов.
 * @param t Требуемый тип.
 * @param minSize Минимальный размер в МБ.
 * @return Вектор подходящих файлов.
 */
vector<MediaFile> filterFiles(vector<MediaFile> files, MediaType t, double minSize) {
    vector<MediaFile> res;
    for (int i = 0; i < (int)files.size(); i++) {
        if (files[i].type == t && files[i].size > minSize)
            res.push_back(files[i]);
    }
    return res;
}

/**
 * @brief Выводит количество, суммарный размер и распределение по типам.
 * @param files Вектор файлов.
 */
void printStats(vector<MediaFile> files) {
    double total = 0;
    int counts[4] = { 0, 0, 0, 0 };

    for (int i = 0; i < (int)files.size(); i++) {
        total += files[i].size;
        counts[(int)files[i].type]++;
    }

    cout << "Всего файлов: " << files.size() << endl
        << fixed << setprecision(2)
        << "Суммарный размер: " << total << " МБ" << endl
        << "Распределение по типам:" << endl
        << "  Audio:    " << counts[0] << endl
        << "  Video:    " << counts[1] << endl
        << "  Image:    " << counts[2] << endl
        << "  Document: " << counts[3] << endl;
}

/**
 * @brief Функция-компаратор: сначала по году (убыв.), затем месяц,
 *        день (убыв.), затем по имени (возр.).
 * @param a Первый файл.
 * @param b Второй файл.
 * @return true, если a должен идти раньше b.
 */
bool compareFiles(MediaFile a, MediaFile b) {
    if (a.creation_date.year != b.creation_date.year)
        return a.creation_date.year > b.creation_date.year;
    if (a.creation_date.month != b.creation_date.month)
        return a.creation_date.month > b.creation_date.month;
    if (a.creation_date.day != b.creation_date.day)
        return a.creation_date.day > b.creation_date.day;
    return a.filename < b.filename;
}

/**
 * @brief Сортирует файлы по дате (новые раньше), при совпадении — по имени.
 * @param files Вектор для сортировки.
 */
void sortFiles(vector<MediaFile>& files) {
    sort(files.begin(), files.end(), compareFiles);
}

/**
 * @brief Сохраняет массив файлов в текстовый файл.
 * @param files Вектор файлов.
 * @param path Путь к файлу.
 */
void saveToFile(vector<MediaFile> files, string path) {
    ofstream out(path);
    for (int i = 0; i < (int)files.size(); i++) {
        MediaFile f = files[i];
        out << f.id << "|" << f.filename << "|" << f.size << "|"
            << typeToString(f.type) << "|"
            << f.creation_date.day << "|"
            << f.creation_date.month << "|"
            << f.creation_date.year << endl;
    }
}

/**
 * @brief Загружает массив файлов из текстового файла.
 * @param path Путь к файлу.
 * @return Вектор загруженных файлов.
 */
vector<MediaFile> loadFromFile(string path) {
    vector<MediaFile> files;
    ifstream in(path);
    string line;

    while (getline(in, line)) {
        if (line.empty()) continue;

        MediaFile f;
        int pos = 0;
        string parts[7];
        int partIndex = 0;

        for (int i = 0; i < (int)line.size(); i++) {
            if (line[i] == '|') {
                partIndex++;
                pos = i + 1;
            }
            else if (partIndex < 7) {
                parts[partIndex] += line[i];
            }
        }

        f.id = stoi(parts[0]);
        f.filename = parts[1];
        f.size = stod(parts[2]);
        if (parts[3] == "Audio")         f.type = AUDIO;
        else if (parts[3] == "Video")    f.type = VIDEO;
        else if (parts[3] == "Image")    f.type = IMAGE;
        else                              f.type = DOCUMENT;
        f.creation_date.day = stoi(parts[4]);
        f.creation_date.month = stoi(parts[5]);
        f.creation_date.year = stoi(parts[6]);

        files.push_back(f);
    }
    return files;
}

/**
 * @brief Точка входа: ввод N, генерация, все 5 действий.
 * @return 0 при успехе.
 */
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    srand(time(0));

    int n;
    cout << "Сколько файлов? ";
    cin >> n;

    vector<MediaFile> files = generateFiles(n);
    cout << "\nВсе файлы:" << endl;
    printFiles(files);

    cin.ignore(10000, '\n');
    string q;
    cout << "\nПодстрока: ";
    getline(cin, q);
    vector<MediaFile> found = searchByName(files, q);
    cout << "Найдено: " << found.size() << endl;
    printFiles(found);

    string ts;
    cout << "\nТип (Audio/Video/Image/Document): ";
    cin >> ts;
    MediaType t = AUDIO;
    if (ts == "Video")         t = VIDEO;
    else if (ts == "Image")    t = IMAGE;
    else if (ts == "Document") t = DOCUMENT;

    double ms;
    cout << "Мин. размер (МБ): ";
    cin >> ms;

    vector<MediaFile> filtered = filterFiles(files, t, ms);
    cout << "Совпало: " << filtered.size() << endl;
    printFiles(filtered);

    cout << "\nСтатистика:" << endl;
    printStats(files);

    cout << "\nПосле сортировки (новые сверху):" << endl;
    sortFiles(files);
    printFiles(files);

    saveToFile(files, "media_files.txt");
    cout << "\nСохранено в media_files.txt" << endl;

    vector<MediaFile> loaded = loadFromFile("media_files.txt");
    cout << "Загружено: " << loaded.size() << " файл(ов)" << endl;
    printFiles(loaded);

    return 0;
}
 