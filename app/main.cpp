#include "scene.hpp"

#include <iostream>
#include <sstream>

namespace {
void Help() {
  std::cout << "A, B, C — пары координат x y. Пример: add circle 0 0 2\n"
            << "add circle A радиус | add ellipse A B сумма_расстояний\n"
            << "add square A B | add rectangle A B отношение_сторон\n"
            << "add triangle A B C | add polygon n A B C ...\n"
            << "list | total | contains x y | compare i j | remove i\n"
            << "save | load | help | exit\n";
}

void Execute(Scene& scene, const std::string& line) {
  std::istringstream input(line);
  std::string command;
  if (!(input >> command)) {
    return;
  }
  if (command == "add") {
    std::string description;
    std::getline(input >> std::ws, description);
    AddShape(scene, description);
    std::cout << "Добавлена фигура " << scene.Entries().size() << '\n';
    return;
  }
  if (command == "remove") {
    const int id = ReadValue<int>(input);
    CheckEnd(input);
    scene.Remove(id);
    std::cout << "Удалено. Номера обновлены.\n";
    return;
  }
  if (command == "compare") {
    const Shape& a = scene.Get(ReadValue<int>(input));
    const Shape& b = scene.Get(ReadValue<int>(input));
    CheckEnd(input);
    std::cout << "Совпадают: " << (a == b) << ", конгруэнтны: "
              << a.IsCongruentTo(b) << ", подобны: " << a.IsSimilarTo(b) << '\n';
    return;
  }
  if (command == "contains") {
    const Point p = ReadPoint(input);
    CheckEnd(input);
    auto ids = FindIds(scene, [p](const Shape& s) { return s.ContainsPoint(p); });
    std::cout << "Найдено: " << ids.size();
    for (int id : ids) {
      std::cout << " #" << id;
    }
    std::cout << '\n';
    return;
  }
  CheckEnd(input);
  if (command == "list") {
    int id = 1;
    std::cout << "Фигур: " << scene.Entries().size() << '\n';
    for (const auto& entry : scene.Entries()) {
      std::cout << id++ << ". " << entry.description << "  S="
                << entry.value->Area() << "  P=" << entry.value->Perimeter() << '\n';
    }
  } else if (command == "total") {
    std::cout << "Сумма площадей: " << SumBy(scene, [](const Shape& s) {
      return s.Area();
    }) << "\nСумма периметров: " << SumBy(scene, [](const Shape& s) {
      return s.Perimeter();
    }) << '\n';
  } else if (command == "save") {
    Save(scene);
    std::cout << "Сохранено в shapes.txt\n";
  } else if (command == "load") {
    Load(scene);
    std::cout << "Загружено: " << scene.Entries().size() << '\n';
  } else if (command == "help") {
    Help();
  } else {
    throw std::invalid_argument("Неизвестная команда. Введите help");
  }
}
}

int main() {
  Scene scene;
  Help();
  std::cout << std::boolalpha;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream command(line);
    std::string word;
    if (command >> word && word == "exit" && !(command >> word)) {
      break;
    }
    try {
      Execute(scene, line);
    } catch (const std::exception& error) {
      std::cout << "Ошибка: " << error.what() << '\n';
    }
  }
}
