#pragma once

#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <class T>
class Collection final {
 public:
  struct Entry {
    std::string description;
    std::unique_ptr<T> value;
  };

  void Add(std::string description, std::unique_ptr<T>&& value) {
    if (!value) {
      throw std::invalid_argument("Пустой объект");
    }
    entries_.push_back({std::move(description), std::move(value)});
  }

  const T& Get(int id) const {
    if (id < 1 || static_cast<std::size_t>(id) > entries_.size()) {
      throw std::out_of_range("Нет такого номера");
    }
    return *entries_[id - 1].value;
  }

  void Remove(int id) {
    Get(id);
    entries_.erase(entries_.begin() + (id - 1));
  }

  const std::vector<Entry>& Entries() const {
    return entries_;
  }

 private:
  std::vector<Entry> entries_;
};

template <class T, class Measure>
double SumBy(const Collection<T>& items, Measure measure) {
  const auto& entries = items.Entries();
  return std::accumulate(entries.begin(), entries.end(), 0.0,
                         [measure](double sum, const auto& entry) {
                           return sum + measure(*entry.value);
                         });
}

template <class T, class Predicate>
std::vector<int> FindIds(const Collection<T>& items, Predicate matches) {
  std::vector<int> ids;
  int id = 1;
  for (const auto& entry : items.Entries()) {
    if (matches(*entry.value)) {
      ids.push_back(id);
    }
    ++id;
  }
  return ids;
}
