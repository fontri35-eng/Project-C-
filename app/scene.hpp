#pragma once

#include "collection.hpp"
#include "geometry.hpp"
#include <sstream>

using Scene = Collection<Shape>;

template <class T>
T ReadValue(std::istream& input) {
  std::string token;
  input >> token;
  std::istringstream parser(token);
  T value{};
  char extra = 0;
  if (!(parser >> value) || (parser >> extra)) {
    throw std::invalid_argument("Проверьте число и количество параметров");
  }
  return value;
}

double ReadNumber(std::istream& input);
Point ReadPoint(std::istream& input);
void CheckEnd(std::istream& input);
void AddShape(Scene& scene, const std::string& line);
void Save(const Scene& scene, const std::string& path = "shapes.txt");
void Load(Scene& scene, const std::string& path = "shapes.txt");
