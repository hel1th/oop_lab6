#include "knight.h"
#include "npc.h"
#include "pegasus.h"
#include "squirrel.h"

class ConsoleObserver : public IFightObserver {
private:
  ConsoleObserver() {}

public:
  static std::shared_ptr<IFightObserver> get() {
    static ConsoleObserver instance;
    return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver *) {});
  }

  void on_fight(const std::shared_ptr<NPC> attacker,
                const std::shared_ptr<NPC> defender, bool win) override {
    if (win) {
      std::cout << std::endl << "Murder --------" << std::endl;
      attacker->print();
      defender->print();
    }
  }
};

class FileObserver : public IFightObserver {
private:
  std::ofstream log_file;

  FileObserver() : log_file("log.txt", std::ios::app) {}

public:
  static std::shared_ptr<IFightObserver> get() {
    static FileObserver instance;
    return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver *) {});
  }

  void on_fight(const std::shared_ptr<NPC> attacker,
                const std::shared_ptr<NPC> defender, bool win) override {
    if (win && log_file.is_open()) {
      log_file << "Murder: ";
      log_file << "Attacker - " << attacker->get_name() << " ("
               << attacker->get_x() << "," << attacker->get_y() << "), ";
      log_file << "Defender - " << defender->get_name() << " ("
               << defender->get_x() << "," << defender->get_y() << ")"
               << std::endl;
    }
  }

  ~FileObserver() {
    if (log_file.is_open())
      log_file.close();
  }
};

std::shared_ptr<NPC> factory(std::istream &is) {
  std::shared_ptr<NPC> result;
  int type = 0;
  if (is >> type) {
    switch (type) {
    case KnightType:
      result = std::make_shared<Knight>(is);
      break;
    case SquirrelType:
      result = std::make_shared<Squirrel>(is);
      break;
    case PegasusType:
      result = std::make_shared<Pegasus>(is);
      break;
    default:
      std::cerr << "Unknown NPC type: " << type << std::endl;
      return nullptr;
    }
  } else {
    std::cerr << "Failed to read NPC type" << std::endl;
    return nullptr;
  }

  if (result) {
    result->subscribe(ConsoleObserver::get());
    result->subscribe(FileObserver::get());
  }

  return result;
}

std::shared_ptr<NPC> factory(NpcType type, int x, int y,
                             const std::string &name) {
  std::shared_ptr<NPC> result;
  switch (type) {
  case KnightType:
    result = std::make_shared<Knight>(x, y, name);
    break;
  case SquirrelType:
    result = std::make_shared<Squirrel>(x, y, name);
    break;
  case PegasusType:
    result = std::make_shared<Pegasus>(x, y, name);
    break;
  default:
    return nullptr;
  }

  if (result) {
    result->subscribe(ConsoleObserver::get());
    result->subscribe(FileObserver::get());
  }

  return result;
}

void save(const set_t &array, const std::string &filename) {
  std::ofstream fs(filename);
  fs << array.size() << std::endl;
  for (auto &n : array)
    n->save(fs);
  fs.flush();
  fs.close();
}

set_t load(const std::string &filename) {
  set_t result;
  std::ifstream is(filename);
  if (is.good() && is.is_open()) {
    int count;
    is >> count;
    for (int i = 0; i < count; ++i) {
      auto npc = factory(is);
      if (npc)
        result.insert(npc);
    }
    is.close();
  } else
    std::cerr << "Error: " << std::strerror(errno) << std::endl;
  return result;
}

std::ostream &operator<<(std::ostream &os, const set_t &array) {
  for (auto &n : array)
    n->print();
  return os;
}

set_t fight(const set_t &array, size_t distance) {
  set_t dead_list;

  for (const auto &attacker : array) {
    for (const auto &defender : array) {
      if ((attacker != defender) && attacker->is_close(defender, distance)) {
        bool success = defender->accept(attacker);
        if (success)
          dead_list.insert(defender);
      }
    }
  }

  return dead_list;
}

std::string generate_name(NpcType type, int index) {
  switch (type) {
  case KnightType:
    return "Knight_" + std::to_string(index);
  case SquirrelType:
    return "Squirrel_" + std::to_string(index);
  case PegasusType:
    return "Pegasus_" + std::to_string(index);
  default:
    return "Unknown_" + std::to_string(index);
  }
}

int main() {
  set_t array;

  std::cout << "Generating ..." << std::endl;
  for (size_t i = 0; i < 50; ++i) {
    NpcType type = NpcType(std::rand() % 3 + 1);
    std::string name = generate_name(type, i);
    array.insert(factory(type, std::rand() % 500, std::rand() % 500, name));
  }

  std::cout << "Saving ..." << std::endl;
  save(array, "npc.txt");

  std::cout << "Loading ..." << std::endl;
  array = load("npc.txt");

  std::cout << "Fighting ..." << std::endl << array;

  for (size_t distance = 20; (distance <= 500) && !array.empty();
       distance += 50) {
    auto dead_list = fight(array, distance);
    for (auto &d : dead_list)
      array.erase(d);
    std::cout << "Fight stats ----------" << std::endl
              << "distance: " << distance << std::endl
              << "killed: " << dead_list.size() << std::endl
              << std::endl;
  }

  std::cout << "Survivors:" << std::endl << array;

  return 0;
}