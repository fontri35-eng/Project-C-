#include "app/scene.hpp"
#include <cmath>
#include <fstream>
#include <iostream>

void Check(bool ok, const char* message) {
  if (!ok) {
    throw std::runtime_error(message);
  }
}

bool Near(double a, double b) {
  return std::abs(a - b) < 1e-7;
}

int main() {
  Scene scene;
  AddShape(scene, "triangle 0 0 4 0 0 3");
  AddShape(scene, "square 0 0 2 2");
  Check(Near(SumBy(scene, [](const Shape& s) { return s.Area(); }), 10), "area");
  Check(Near(SumBy(scene, [](const Shape& s) { return s.Perimeter(); }), 20), "perimeter");
  AddShape(scene, "ellipse -3 0 3 0 10");
  AddShape(scene, "rectangle 0 0 4 2 2");
  AddShape(scene, "circle 0 0 2");
  AddShape(scene, "polygon 5 0 0 4 0 4 4 2 2 0 4");
  Check(Near(scene.Get(3).Area(), 20 * std::acos(-1)), "ellipse");
  Check(Near(scene.Get(4).Area(), 8), "rectangle");
  Check(Near(scene.Get(5).Perimeter(), 4 * std::acos(-1)), "circle");
  Check(!scene.Get(6).ContainsPoint({2, 3}), "concavity");
  Check(scene.Get(6).ContainsPoint({2, 2}), "boundary");
  Check(FindIds(scene, [](const Shape& s) {
    return s.ContainsPoint({0, 0});
  }).size() == 6, "filter");
  Square square({0, 0}, {2, 2});
  square.Rotate({0, 0}, 45);
  Check(square.IsCongruentTo(scene.Get(2)), "rotation");
  square.Scale({0, 0}, -2);
  Check(square.IsSimilarTo(scene.Get(2)) && !square.IsCongruentTo(scene.Get(2)), "scale");
  for (const auto* line : {"circle 0 0 -1", "circle 0 0 0", "ellipse 0 0 2 0 2",
                           "square 0 0 0 0", "triangle 0 0 1 1 2 2",
                           "rectangle 0 0 1 1 0", "polygon 0",
                           "polygon 5 0 3 2 -3 -3 1 3 1 -2 -3",
                           "polygon 3.5 0 1 0 0 1", "circle 1 2 nan",
                           "circle 0 0 1 extra", "circle 1 2", "circle 0 0 1e309"}) {
    try {
      AddShape(scene, line);
      Check(false, line);
    } catch (const std::invalid_argument&) {
      Check(scene.Entries().size() == 6, "failed insert");
    }
  }
  Save(scene, "test-scene.txt");
  Scene copy;
  Load(copy, "test-scene.txt");
  Check(copy.Entries().size() == 6, "load");
  for (int id = 1; id <= 6; ++id) {
    Check(scene.Get(id) == copy.Get(id), "round trip");
  }
  copy.Remove(1);
  Check(copy.Get(1) == scene.Get(2), "remove");
  std::ofstream("test-scene.txt") << "circle 0 0 1\nbad\n";
  try {
    Load(copy, "test-scene.txt");
    Check(false, "bad file accepted");
  } catch (const std::invalid_argument&) {
    Check(copy.Entries().size() == 5 && copy.Get(1) == scene.Get(2), "rollback");
  }
  std::cout << "OK\n";
}
