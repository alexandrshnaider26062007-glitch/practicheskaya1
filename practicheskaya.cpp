#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class Adventurer {
 private:
  int id;
  std::string name;
  std::string surname;
  std::string role;
  unsigned int level;
  int reputation;
  std::string rank;

  std::string calculateRank(int rep) {
    if (rep >= 400) return "Легенда";
    if (rep >= 350) return "Прославленный герой";
    if (rep >= 300) return "Герой";
    if (rep >= 200) return "Ветеран";
    if (rep >= 100) return "Страж";
    if (rep >= 50) return "Авантюрист";
    return "Новичок";
  }

  std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
  }

 public:
  Adventurer() : id(0), level(0), reputation(0), rank("Новичок") {}

  static std::string calculateRankStatic(int rep) {
    if (rep >= 400) return "Легенда";
    if (rep >= 350) return "Прославленный герой";
    if (rep >= 300) return "Герой";
    if (rep >= 200) return "Ветеран";
    if (rep >= 100) return "Страж";
    if (rep >= 50) return "Авантюрист";
    return "Новичок";
  }

  int getId() const { return id; }
  std::string getName() const { return name; }
  std::string getSurname() const { return surname; }
  std::string getRole() const { return role; }
  unsigned int getLevel() const { return level; }
  int getReputation() const { return reputation; }
  std::string getRank() const { return rank; }

  static std::vector<Adventurer> searchAdventurers(
      const std::string& filename, int searchType,
      const std::string& searchValue) {
    std::vector<Adventurer> results;
    std::ifstream file(filename);

    if (!file.is_open()) {
      std::cout << "Ошибка открытия файла для поиска." << std::endl;
      return results;
    }

    std::string line;
    Adventurer current;
    int fieldCount = 0;
    bool matchFound = false;

    while (std::getline(file, line)) {
      if (line.find("------------------------") != std::string::npos) {
        if (matchFound) {
          results.push_back(current);
        }
        current = Adventurer();
        fieldCount = 0;
        matchFound = false;
        continue;
      }

      if (line.find("id: ") == 0) {
        current.id = std::stoi(line.substr(4));
        fieldCount = 1;
      } else if (line.find("Имя: ") == 0 && fieldCount == 1) {
        current.name = line.substr(5);
        fieldCount = 2;
      } else if (line.find("Фамилия: ") == 0 && fieldCount == 2) {
        current.surname = line.substr(9);
        fieldCount = 3;
      } else if (line.find("Роль: ") == 0 && fieldCount == 3) {
        current.role = line.substr(6);
        fieldCount = 4;
      } else if (line.find("Уровень: ") == 0 && fieldCount == 4) {
        current.level = std::stoi(line.substr(9));
        fieldCount = 5;
      } else if (line.find("Репутация: ") == 0 && fieldCount == 5) {
        current.reputation = std::stoi(line.substr(11));
        fieldCount = 6;
      } else if (line.find("Ранг: ") == 0 && fieldCount == 6) {
        current.rank = line.substr(6);
        fieldCount = 7;

        switch (searchType) {
          case 1:
            if (current.id == std::stoi(searchValue)) matchFound = true;
            break;
          case 2:
            if (current.toLower(current.name)
                        .find(current.toLower(searchValue)) !=
                    std::string::npos ||
                current.toLower(current.surname)
                        .find(current.toLower(searchValue)) !=
                    std::string::npos) {
              matchFound = true;
            }
            break;

          case 3:
            if (current.toLower(current.role)
                    .find(current.toLower(searchValue)) != std::string::npos)
              matchFound = true;
            break;
          case 4:
            if (current.level == std::stoi(searchValue)) matchFound = true;
            break;
          case 5:
            if (current.reputation == std::stoi(searchValue)) matchFound = true;
            break;
          case 6:
            if (current.toLower(current.rank)
                    .find(current.toLower(searchValue)) != std::string::npos)
              matchFound = true;
            break;
        }
      }
    }

    if (matchFound) {
      results.push_back(current);
    }

    file.close();
    return results;
  }

  void display() const {
    std::cout << "id: " << id << std::endl;
    std::cout << "Имя: " << name << std::endl;
    std::cout << "Фамилия: " << surname << std::endl;
    std::cout << "Роль: " << role << std::endl;
    std::cout << "Уровень: " << level << std::endl;
    std::cout << "Репутация: " << reputation << std::endl;
    std::cout << "Ранг: " << rank << std::endl;
    std::cout << "------------------------" << std::endl;
  }

  void inputData() {
    std::cout << "Введите id: ";
    std::cin >> id;
    std::cout << "Введите Имя(eng): ";
    std::cin >> name;
    std::cout << "Введите Фамилию(eng): ";
    std::cin >> surname;
    std::cout << "Введите роль(eng): ";
    std::cin >> role;
    std::cout << "Введите уровень: ";
    std::cin >> level;
    std::cout << "Введите репутацию: ";
    std::cin >> reputation;
    rank = calculateRank(reputation);
  }

  void saveToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
      std::cout << "Ошибка открытия файла" << std::endl;
      return;
    }

    file << "id: " << id << std::endl;
    file << "Имя: " << name << std::endl;
    file << "Фамилия: " << surname << std::endl;
    file << "Роль: " << role << std::endl;
    file << "Уровень: " << level << std::endl;
    file << "Репутация: " << reputation << std::endl;
    file << "Ранг: " << rank << std::endl;
    file << "------------------------" << std::endl;

    file.close();
  }
};

bool updateReputationById(const std::string& filename, int targetId,
                          int addReputation) {
  std::ifstream inFile(filename);
  if (!inFile.is_open()) {
    std::cout << "Ошибка открытия файла для чтения." << std::endl;
    return false;
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(inFile, line)) {
    lines.push_back(line);
  }
  inFile.close();

  bool found = false;
  size_t i = 0;

  while (i < lines.size()) {
    if (lines[i].find("id: ") == 0) {
      int id = std::stoi(lines[i].substr(4));
      if (id == targetId) {
        found = true;
        size_t repLineIdx = i + 5;
        if (repLineIdx >= lines.size()) {
          std::cout << "Ошибка: неполные данные персонажа." << std::endl;
          return false;
        }

        std::string repLine = lines[repLineIdx];
        int currentRep = std::stoi(repLine.substr(repLine.find(": ") + 2));
        int newRep = currentRep + addReputation;
        if (newRep < 0) newRep = 0;

        std::string newRank = Adventurer::calculateRankStatic(newRep);
        lines[repLineIdx] = "Репутация: " + std::to_string(newRep);
        lines[i + 6] = "Ранг: " + newRank;

        std::cout << "Репутация обновлена!\n"
                  << "ID: " << targetId << "\n"
                  << "Новая репутация: " << newRep << "\n"
                  << "Новый ранг: " << newRank << std::endl;
        break;
      }
    }
    i++;
  }

  if (!found) {
    std::cout << "Персонаж с id=" << targetId << " не найден." << std::endl;
    return false;
  }

  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    std::cout << "Ошибка открытия файла для записи." << std::endl;
    return false;
  }

  for (const auto& l : lines) {
    outFile << l << std::endl;
  }
  outFile.close();

  return true;
}

bool removeAdventurerById(const std::string& filename, int targetId) {
  std::ifstream inFile(filename);
  if (!inFile.is_open()) {
    std::cout << "Ошибка открытия файла для чтения." << std::endl;
    return false;
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(inFile, line)) {
    lines.push_back(line);
  }
  inFile.close();

  bool found = false;
  size_t i = 0;

  while (i < lines.size()) {
    if (lines[i].find("id: ") == 0) {
      int id = std::stoi(lines[i].substr(4));
      if (id == targetId) {
        found = true;
        size_t end = std::min(i + 8, lines.size());
        lines.erase(lines.begin() + i, lines.begin() + end);
        break;
      }
    }
    i++;
  }

  if (!found) {
    std::cout << "Персонаж с id=" << targetId << " не найден." << std::endl;
    return false;
  }

  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    std::cout << "Ошибка открытия файла для записи." << std::endl;
    return false;
  }

  for (const auto& l : lines) {
    outFile << l << std::endl;
  }
  outFile.close();

  std::cout << "Персонаж с id=" << targetId << " успешно исключён из гильдии."
            << std::endl;
  return true;
}

void searchAdventurersMenu(const std::string& filename) {
  int searchType;
  std::string searchValue;

  std::cout << "\n=== ВЫБОР КРИТЕРИЯ ПОИСКА ===" << std::endl;
  std::cout << "(1) По ID" << std::endl;
  std::cout << "(2) По имени/фамилии" << std::endl;
  std::cout << "(3) По роли" << std::endl;
  std::cout << "(4) По уровню" << std::endl;
  std::cout << "(5) По репутации" << std::endl;
  std::cout << "(6) По званию" << std::endl;
  std::cout << "Выберите критерий поиска: ";
  std::cin >> searchType;

  std::cin.ignore();

  switch (searchType) {
    case 1:
      std::cout << "Введите ID для поиска: ";
      break;
    case 2:
      std::cout << "Введите имя или фамилию для поиска: ";
      break;
    case 3:
      std::cout << "Введите роль для поиска: ";
      break;
    case 4:
      std::cout << "Введите уровень для поиска: ";
      break;
    case 5:
      std::cout << "Введите репутацию для поиска: ";
      break;
    case 6:
      std::cout << "Введите звание для поиска: ";
      break;
    default:
      std::cout << "Некорректный выбор." << std::endl;
      return;
  }

  std::getline(std::cin, searchValue);

  std::vector<Adventurer> results =
      Adventurer::searchAdventurers(filename, searchType, searchValue);

  if (results.empty()) {
    std::cout << "\nПерсонажи по заданному критерию не найдены." << std::endl;
  } else {
    std::cout << "\n=== НАЙДЕНО ПЕРСОНАЖЕЙ: " << results.size()
              << " ===" << std::endl;
    for (const auto& adventurer : results) {
      adventurer.display();
    }
  }
}

int main() {
  system("chcp 1251>nul");
  int choose = 1;
  std::string fileName = "data_base.txt";

  while (choose != 0) {
    std::cout << "==ГЛАВНОЕ МЕНЮ==" << std::endl;
    std::cout << "(1) Регистрация нового члена" << std::endl;
    std::cout << "(2) Обзор записей" << std::endl;
    std::cout << "(3) Поиск персонажей" << std::endl;
    std::cout << "(4) Исключение из гильдии по id" << std::endl;
    std::cout << "(5) Начисление репутации по id" << std::endl;
    std::cout << "(0) Выход" << std::endl;
    std::cout << "Выберите действие: ";
    std::cin >> choose;

    if (choose == 1) {
      Adventurer adventurer;
      adventurer.inputData();
      adventurer.saveToFile(fileName);
      std::cout << "Данные успешно сохранены в файл!" << std::endl;
    } else if (choose == 2) {
      std::ifstream inFile(fileName);
      if (!inFile) {
        std::cout << "Ошибка открытия файла." << std::endl;
        continue;
      }
      std::string line;
      while (std::getline(inFile, line)) {
        std::cout << line << '\n';
      }
      inFile.close();
    } else if (choose == 3) {
      searchAdventurersMenu(fileName);
    } else if (choose == 4) {
      int removeId;
      std::cout << "Введите id персонажа для исключения из гильдии: ";
      std::cin >> removeId;
      removeAdventurerById(fileName, removeId);
    } else if (choose == 5) {
      int targetId, addRep;
      std::cout << "Введите id персонажа: ";
      std::cin >> targetId;
      std::cout << "Введите количество репутации для начисления: ";
      std::cin >> addRep;
      updateReputationById(fileName, targetId, addRep);
    } else if (choose == 0) {
      break;
    } else {
      std::cout << "Некорректный выбор. Попробуйте снова." << std::endl;
    }
  }

  return 0;
}
