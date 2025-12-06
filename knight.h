#pragma once
#include "npc.h"

class Knight : public NPC, public Visitor
{
public:
    Knight(int x, int y, const std::string& name);
    Knight(std::istream& is);

    void print() override;
    void save(std::ostream& os) override;
    bool accept(std::shared_ptr<NPC> attacker) override;

    bool visit(Knight& other) override;
    bool visit(Squirrel& other) override;
    bool visit(Pegasus& other) override;

    friend std::ostream& operator<<(std::ostream& os, Knight& knight);
};