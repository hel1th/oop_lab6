#include "squirrel.h"
#include "knight.h"
#include "pegasus.h"

Squirrel::Squirrel(int x, int y, const std::string& name) 
    : NPC(SquirrelType, x, y, name) {}

Squirrel::Squirrel(std::istream& is) 
    : NPC(SquirrelType, is) {}

void Squirrel::print()
{
    std::cout << *this;
}

void Squirrel::save(std::ostream& os)
{
    os << SquirrelType << std::endl;
    NPC::save(os);
}

bool Squirrel::accept(std::shared_ptr<NPC> attacker)
{
    std::shared_ptr<Visitor> visitor = std::dynamic_pointer_cast<Visitor>(attacker);
    if (visitor)
        return visitor->visit(*this);
    return false;
}

bool Squirrel::visit(Knight& other)
{
    fight_notify(other.shared_from_this(), false);
    return false;
}

bool Squirrel::visit(Squirrel& other)
{
    fight_notify(other.shared_from_this(), false);
    return false;
}

bool Squirrel::visit(Pegasus& other)
{
    fight_notify(other.shared_from_this(), true);
    return true;
}

std::ostream& operator<<(std::ostream& os, Squirrel& squirrel)
{
    os << "squirrel: " << *static_cast<NPC*>(&squirrel) << std::endl;
    return os;
}