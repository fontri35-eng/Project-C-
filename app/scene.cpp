#include "scene.hpp"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>

double ReadNumber(std::istream& input) {
  constexpr double cLimit = 1000000;
  const double value = ReadValue<double>(input);
  if (!std::isfinite(value) || std::abs(value) > cLimit) {
    throw std::invalid_argument("Ожидается число от -1000000 до 1000000");
  }
  return value;
}

Point ReadPoint(std::istream& input) {
  const double x = ReadNumber(input);
  return {x, ReadNumber(input)};
}

void CheckEnd(std::istream& input) {
  std::string extra;
  if (input >> extra) {
    throw std::invalid_argument("Лишние параметры");
  }
}

namespace {
std::unique_ptr<Shape> ParseShape(std::istream& input) {
  std::string type;
  input >> type;
  if (type == "polygon") {
    constexpr int cMaxVertices = 1000;
    const int count = ReadValue<int>(input);
    if (count < 3 || count > cMaxVertices) {
      throw std::invalid_argument("Нужно от 3 до 1000 вершин");
    }
    std::vector<Point> points;
    for (int i = 0; i < count; ++i) {
      points.push_back(ReadPoint(input));
    }
    return std::make_unique<Polygon>(std::move(points));
  }
  if (type != "circle" && type != "square" && type != "rectangle" &&
      type != "ellipse" && type != "triangle") {
    throw std::invalid_argument("Неизвестный тип фигуры");
  }
  const Point a = ReadPoint(input);
  if (type == "circle") {
    return std::make_unique<Circle>(a, ReadNumber(input));
  }
  const Point b = ReadPoint(input);
  if (type == "square") {
    return std::make_unique<Square>(a, b);
  }
  if (type == "rectangle") {
    return std::make_unique<Rectangle>(a, b, ReadNumber(input));
  }
  if (type == "ellipse") {
    return std::make_unique<Ellipse>(a, b, ReadNumber(input));
  }
  return std::make_unique<Triangle>(a, b, ReadPoint(input));
}
}

void AddShape(Scene& scene, const std::string& line) {
  std::istringstream input(line);
  auto shape = ParseShape(input);
  CheckEnd(input);
  scene.Add(line, std::move(shape));
}

void Save(const Scene& scene, const std::string& path) {
  const std::string temp = path + ".tmp";
  std::ofstream file(temp);
  for (const auto& entry : scene.Entries()) {
    file << entry.description << '\n';
  }
  file.close();
  if (!file || std::rename(temp.c_str(), path.c_str()) != 0) {
    throw std::runtime_error("Не удалось сохранить " + path);
  }
}

void Load(Scene& scene, const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("Не удалось открыть " + path);
  }
  Scene loaded;
  std::string line;
  while (std::getline(file, line)) {
    AddShape(loaded, line);
  }
  if (file.bad() || !file.eof()) {
    throw std::runtime_error("Ошибка чтения " + path);
  }
  scene = std::move(loaded);
}
