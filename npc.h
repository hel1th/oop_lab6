#pragma once

#include <cstring>
#include <fstream>
#include <iostream>
#include <math.h>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

class NPC;
class Knight;
class Squirrel;
class Pegasus;

using set_t = std::set<std::shared_ptr<NPC>>;

enum NpcType { Unknown = 0, KnightType = 1, SquirrelType = 2, PegasusType = 3 };

class IFightObserver {
public:
  virtual void on_fight(const std::shared_ptr<NPC> attacker,
                        const std::shared_ptr<NPC> defender, bool win) = 0;
  virtual ~IFightObserver() = default;
};

class Visitor {
public:
  virtual bool visit(Knight &knight) = 0;
  virtual bool visit(Squirrel &squirrel) = 0;
  virtual bool visit(Pegasus &pegasus) = 0;
  virtual ~Visitor() = default;
};

class NPC : public std::enable_shared_from_this<NPC> {
protected:
  NpcType type;
  int x;
  int y;
  std::string name;
  std::vector<std::shared_ptr<IFightObserver>> observers;

  NPC(NpcType t, int _x, int _y, const std::string &_name);
  NPC(NpcType t, std::istream &is);

public:
  virtual ~NPC() = default;

  void subscribe(std::shared_ptr<IFightObserver> observer);
  void fight_notify(const std::shared_ptr<NPC> defender, bool win);
  bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;

  virtual bool accept(std::shared_ptr<NPC> attacker) = 0;
  virtual void print() = 0;
  virtual void save(std::ostream &os);

  int get_x() const { return x; }
  int get_y() const { return y; }
  std::string get_name() const { return name; }

  friend std::ostream &operator<<(std::ostream &os, NPC &npc);
};