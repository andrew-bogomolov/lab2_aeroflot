#include "AeroFlot.h"

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <stdexcept>
#include <cctype>
#include <limits>

// Чтение целого числа с клавиатуры
int readInt(const std::string& message, int minValue, int maxValue) {
    std::string line;
    int value;
    char extra;

    while (true) {
        std::cout << message;
        std::getline(std::cin, line);
        std::stringstream input(line);
        if ((input >> value) && !(input >> extra)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
        }
        std::cout << "Error input\n";
    }
}

// Чтение непустой строки
std::string readLine(const std::string& message) {
    std::string value;
    while (true) {
        std::cout << message;
        std::getline(std::cin, value);
        if (!value.empty()) {
            return value;
        }
        std::cout << "Error value is empty\n";
    }
}

void clearConsole() {
    system("cls");
}
void pauseConsole() {
    std::cout << "\nPress Enter to continue...";
    std::string pause;
    std::getline(std::cin, pause);
}

// Увеличение размера динамического массива
void increaseCapacity(AeroFlot**& flights, int& capacity, int count) {
    int newCapacity = capacity * 2;
    AeroFlot** newFlights = new AeroFlot * [newCapacity];
    for (int i = 0; i < count; i++) {
        newFlights[i] = flights[i];
    }
    delete[] flights;
    flights = newFlights;
    capacity = newCapacity;
}

// Сортировка вставками по возрастанию номера рейса
void sortFlights(AeroFlot** flights, int count) {
    for (int i = 1; i < count; i++) {
        AeroFlot* currentFlight = flights[i]; // Запоминаем указатель на текущий рейс
        int j = i - 1; // Начинаем сравнение с предыдущего элемента
        while (j >= 0 && flights[j] -> getFlightNumber() > currentFlight->getFlightNumber()) {
            // Сдвигаем элементы, номера которых больше текущего
            flights[j + 1] = flights[j];
            j--;
        }
        flights[j + 1] = currentFlight; // Вставляем текущий рейс на нужное место
    }
}

// Создание временного отсортированного списка рейсов
AeroFlot** createSortedView(AeroFlot** flights, int count) {
    AeroFlot** sortedFlights = new AeroFlot * [count];
    for (int i = 0; i < count; i++) { // Копируем указатели, а не сами объекты
        sortedFlights[i] = flights[i];
    }
    sortFlights(sortedFlights, count);
    return sortedFlights;
}

// Освобождение всей выделенной памяти
void clearFlights(AeroFlot** flights, int count) {
    for (int i = 0; i < count; i++) {
        delete flights[i];
    }
    delete[] flights;
}

// Добавление нового рейса
void addFlight(AeroFlot**& flights, int& count, int& capacity) {
    if (count == capacity) {
        increaseCapacity(flights, capacity, count);
    }
    std::cout << "\nAdded a new flight\n";
    int position = readInt("Enter position for insert (1 - " + std::to_string(count + 1) + "): ", 1, count + 1);
    AeroFlot* newFlight = new AeroFlot();
    try {
        std::cin >> *newFlight;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            delete newFlight;
            std::cout << "Input error\n";
            return;
        }

        for (int i = count; i >= position; i--) { // Освобождаем место для новой записи
            flights[i] = flights[i - 1];
        }
        flights[position - 1] = newFlight; // Вставляем рейс на выбранную позицию
        count++;
        std::cout << "Flight add successful\n";
    }
    catch (const std::exception& error) {
        delete newFlight;
        std::cout << "Error: " << error.what() << '\n';
        std::cout << "Flight was not added\n";
    }
}

// Вывод всех рейсов по возрастанию номера
void showFlights(AeroFlot** flights, int count) {
    std::cout << "\nFlight sorted list\n";
    if (count == 0) {
        std::cout << "Flight count = 0\n";
        return;
    }
    AeroFlot** sortedFlights = createSortedView(flights, count); // Создаём временный отсортированный список
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << *sortedFlights[i] << '\n';
    }
    delete[] sortedFlights; // Удаляем только временный массив указателей
}

// Редактирование рейса
void editFlight(AeroFlot** flights, int count) {
    if (count == 0) {
        std::cout << "Flight count = 0\n";
        return;
    }
    AeroFlot** sortedFlights = createSortedView(flights, count);
    std::cout << "\nFlight list\n";
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << *sortedFlights[i] << '\n';
    }
    int index = readInt("Enter number to edit: ", 1, count) - 1;
    AeroFlot* selectedFlight = sortedFlights[index]; // Получаем указатель на выбранный объект
    delete[] sortedFlights;
    std::cout << "\nEditing flight\n";
    std::cout << "1. Change destination\n";
    std::cout << "2. Change flight number\n";
    std::cout << "3. Change aircraft type\n";
    int choice = readInt("Choose: ", 1, 3);
    try {
        switch (choice) {
        case 1:
            selectedFlight->setDestination(
                readLine("Enter new destination: ")
            );
            break;

        case 2:
            selectedFlight->setFlightNumber(
                readInt("Enter new flight number: ", 1, 1000000)
            );
            break;

        case 3:
            selectedFlight->setAircraftType(
                readLine("Enter new aircraft type: ")
            );
            break;
        }
        std::cout << "Flight updated successfully.\n";
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
}

// Удаление рейса
void deleteFlight(AeroFlot** flights, int& count) {
    if (count == 0) {
        std::cout << "flights = 0\n";
        return;
    }
    AeroFlot** sortedFlights = createSortedView(flights, count);
    std::cout << "\nFlight list\n";
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << *sortedFlights[i] << '\n';
    }
    int index = readInt("Enter the record number to delete: ",1,count) - 1;
    // Запоминаем выбранный объект
    AeroFlot* selectedFlight = sortedFlights[index];
    delete[] sortedFlights;
    // Находим объект в основном массиве
    int originalIndex = 0;
    while (originalIndex < count && flights[originalIndex] != selectedFlight) {
        originalIndex++;
    }
    // Удаляем сам объект
    delete flights[originalIndex];
    // Сдвигаем оставшиеся указатели влево
    for (int i = originalIndex; i < count - 1; i++) {
        flights[i] = flights[i + 1];
    }
    count--;
    std::cout << "Flight deleted successfully.\n";
}

// Поиск рейсов по пункту назначения
void searchByDestination(AeroFlot** flights, int count) {
    if (count == 0) {
        std::cout << "There are no flights to search.\n";
        return;
    }
    std::string destination = readLine( "Enter destination to search: ");
    bool found = false;
    std::cout << "\nSearch results\n";
    for (int i = 0; i < count; i++) {
        if (flights[i]->getDestination() == destination) {
            std::cout << "Flight number: "<< flights[i]->getFlightNumber() << " | Aircraft: " << flights[i]->getAircraftType() << '\n';
            found = true;
        }
    }
    if (!found) {
        std::cout << "No flights found for destination: "<< destination << '\n';
    }
}

// Сохранение рейсов в текстовый файл
void saveFlights(AeroFlot** flights, int count) {
    std::ofstream file("flights.txt");
    if (!file.is_open()) {
        std::cout << "Cannot open file for writing.\n";
        return;
    }
    // Записываем количество рейсов
    file << count << '\n';
    // Записываем рейсы в исходном порядке
    for (int i = 0; i < count; i++) {
        file << std::quoted(flights[i]->getDestination()) << ' '
            << flights[i]->getFlightNumber() << ' '
            << std::quoted(flights[i]->getAircraftType()) << '\n';
    }
    file.close();
    if (!file.fail()) {
        std::cout << "Flights saved successfully to flights.txt.\n";
    }
    else {
        std::cout << "Error while saving the file.\n";
    }
}

// Загрузка рейсов из текстового файла
void loadFlights(AeroFlot**& flights, int& count, int& capacity) {
    std::ifstream file("flights.txt");
    if (!file.is_open()) {
        std::cout << "Cannot open flights.txt.\n";
        return;
    }
    int fileCount;
    if (!(file >> fileCount) || fileCount < 0 || fileCount > 100000) {
        std::cout << "Invalid file format.\n";
        return;
    }
    int newCapacity = fileCount > 2 ? fileCount : 2;
    // Создаём временный массив
    AeroFlot** newFlights = new AeroFlot * [newCapacity];
    int loadedCount = 0;
    try {
        for (int i = 0; i < fileCount; i++) {
            std::string destination;
            std::string aircraftType;
            int flightNumber;
            if (!(file >> std::quoted(destination)
                >> flightNumber
                >> std::quoted(aircraftType))) {
                throw std::runtime_error( "Incorrect data in flights.txt.");
            }
            // Создаём объект из данных файла
            newFlights[loadedCount] = new AeroFlot( destination,flightNumber,aircraftType );
            loadedCount++;
        }
        // Удаляем старые данные после успешной загрузки
        clearFlights(flights, count);
        flights = newFlights;
        count = loadedCount;
        capacity = newCapacity;
        std::cout << "Flights loaded successfully from flights.txt.\n";
    }
    catch (const std::exception& error) {
        // Удаляем объекты, которые успели загрузиться
        clearFlights(newFlights, loadedCount);
        std::cout << "Loading error: " << error.what() << '\n';
        std::cout << "Previous flight list was not changed.\n";
    }
}
// Проверка, является ли буква гласной
bool isVowel(char letter) {
    letter = static_cast<char>( std::tolower(static_cast<unsigned char>(letter)));
    return letter == 'a' || letter == 'e' || letter == 'i' || letter == 'o' || letter == 'y' || letter == 'u';
}

// Поиск слов, начинающихся с гласных букв
void findWordsStartingWithVowels() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cout << "Error: input.txt could not be opened.\n";
        return;
    }
    std::string line;
    bool found = false;
    std::cout << "Result:\n\n";
    // Читаем файл построчно
    while (std::getline(file, line)) {
        std::stringstream lineStream(line);
        std::string word;
        // Разделяем строку на отдельные слова
        while (lineStream >> word) {
            // Пропускаем знаки препинания в начале слова
            size_t firstLetter = 0;
            while (firstLetter < word.length() &&
                std::ispunct( static_cast<unsigned char>(word[firstLetter]))) {
                firstLetter++;
            }
            // Проверяем первую букву слова
            if (firstLetter < word.length() && isVowel(word[firstLetter])) {
                std::cout << word << '\n';
                found = true;
            }
        }
    }
    if (!found) {
        std::cout << "No words\n";
    }
    if (file.bad()) {
        std::cout << "Error while reading the file.\n";
    }
    file.close();
}

// 1 задание
void runFlightTask() {
    int capacity = 2;
    int count = 0;
    // Создаём динамический массив указателей
    AeroFlot** flights = new AeroFlot * [capacity];
    int choice;
    do {
        clearConsole();
        std::cout << "AIRLINE DATABASE\n";
        std::cout << "1. Add flight\n";
        std::cout << "2. Show all flights\n";
        std::cout << "3. Edit flight\n";
        std::cout << "4. Delete flight\n";
        std::cout << "5. Search by destination\n";
        std::cout << "6. Save flights to file\n";
        std::cout << "7. Load flights from file\n";
        std::cout << "0. Exit\n";
        choice = readInt("Choose: ", 0, 7);
        switch (choice) {
        case 1:
            addFlight(flights, count, capacity);
            break;
        case 2:
            showFlights(flights, count);
            break;
        case 3:
            editFlight(flights, count);
            break;
        case 4:
            deleteFlight(flights, count);
            break;
        case 5:
            searchByDestination(flights, count);
            break;
        case 6:
            saveFlights(flights, count);
            break;
        case 7:
            loadFlights(flights, count, capacity);
            break;
        case 0:
            std::cout << "Exiting the program...\n";
            break;
        }
        if (choice != 0) {
            pauseConsole();
        }
    } while (choice != 0);
    // Освобождаем память перед завершением программы
    clearFlights(flights, count);
    return;
}

int main() {
    int choice;
    while (true) {
        system("cls");
        std::cout << "1. Flight management\n";
        std::cout << "2. Text file processing\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose a task: ";
        if (!(std::cin >> choice)) {std::cin.clear(); std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );
            std::cout << "\nInvalid input. Enter a number.\n";
            system("pause");
            continue;
        }
        std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );
        switch (choice) {
        case 1:
            runFlightTask();
            break;
        case 2:
            system("cls");
            findWordsStartingWithVowels();
            std::cout << "\n";
            system("pause");
            break;
        case 0:
            std::cout << "Program finished.\n";
            return 0;
        default:
            std::cout << "\nInvalid menu option.\n";
            system("pause");
            break;
        }
    }
}