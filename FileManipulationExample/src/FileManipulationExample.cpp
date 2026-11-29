#include "../headers/FileManipulationExample.h"

struct Student {
    std::string fullName;
    int birthYear;
    int height; 
    int weight; 
};

bool endsWith(const std::string& str, const std::string& suffix) {
    if (str.length() < suffix.length()) return false;
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::ifstream file("students.txt");

    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл\n";
        return 1;
    }

    std::vector<Student> students;
    std::string line;

    std::regex dateRegex(R"(\d{4}-\d{2}-\d{2})");
    std::regex hWeightRegex(R"(;\s*(\d+)\s*;\s*(\d+)\s*$)");

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (line.find("Фамилия") != std::string::npos) continue;

        std::smatch dateMatch, hWeightMatch;

        if (regex_search(line, dateMatch, dateRegex) &&
            regex_search(line, hWeightMatch, hWeightRegex)) {

            int birthYear = stoi(dateMatch[0].str().substr(0, 4));
            int height = stoi(hWeightMatch[1].str());
            int weight = stoi(hWeightMatch[2].str());

            size_t semicolonPos = line.find(';');
            std::string namePart = line.substr(0, semicolonPos);

            std::stringstream ss(namePart);
            std::string lastName, firstName, patronymic;
            ss >> lastName >> firstName >> patronymic;

            if (!lastName.empty() && !firstName.empty()) {
                Student s;
                s.fullName = lastName + " " + firstName + (patronymic.empty() ? "" : " " + patronymic);
                s.birthYear = birthYear;
                s.height = height;
                s.weight = weight;
                students.push_back(s);
            }
        }
    }
    file.close();

    if (students.empty()) {
        std::cout << "Файл не содержит корректных данных о студентах.\n";
        return 0;
    }

    auto isFemale = [](const std::string& s) {
        return endsWith(s, "евна") || endsWith(s, "овна") || endsWith(s, "ична");
        };

    Student youngestFemale;
    bool foundFemale = false;
    int maxY = -1;

    for (const auto& s : students) {
        if (isFemale(s.fullName)) {
            if (s.birthYear > maxY) {
                maxY = s.birthYear;
                youngestFemale = s;
                foundFemale = true;
            }
        }
    }

    std::cout << "Самый молодой студент-девушка: " << (foundFemale ? youngestFemale.fullName : "Не найдена") << "\n\n";

    std::cout << "ФИО - Вес" << std::endl;
    for (const auto& s : students) {
        std::cout << s.fullName << " - " << s.weight << " кг\n";
    }
    std::cout << std::endl;

    double maxBMI = -1.0;
    Student maxBMIStudent = students[0];

    for (const auto& s : students) {
        double heightM = s.height / 100.0;
        if (heightM > 0) {
            double bmi = static_cast<double>(s.weight) / (heightM * heightM);

            if (bmi > maxBMI) {
                maxBMI = bmi;
                maxBMIStudent = s;
            }
        }
    }

    std::cout << "Максимальный ИМТ: " << maxBMIStudent.fullName << " - " << std::fixed << std::setprecision(2) << maxBMI << std::endl;

    return 0;
}