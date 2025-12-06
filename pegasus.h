#pragma once
#include "npc.h"

class Pegasus : public NPC, public Visitor
{
public:
    Pegasus(int x, int y, const std::string& name);
    Pegasus(std::istream& is);

    void print() override;
    void save(std::ostream& os) override;
    bool accept(std::shared_ptr<NPC> attacker) override;

    bool visit(Knight& other) override;
    bool visit(Squirrel& other) override;
    bool visit(Pegasus& other) override;

    friend std::ostream& operator<<(std::ostream& os, Pegasus& pegasus);
};