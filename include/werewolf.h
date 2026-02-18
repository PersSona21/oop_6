#pragma once
#include "npc.h"
#include <memory>

class WerewolfVisitor : public IVisitor {
private:
    std::shared_ptr<Werewolf> self;
public:
    WerewolfVisitor(std::shared_ptr<Werewolf> self);
    bool visit(const std::shared_ptr<Outlaw>& other) override;
    bool visit(const std::shared_ptr<Orc>& other) override;
    bool visit(const std::shared_ptr<Werewolf>& other) override;
};

struct Werewolf : public NPC
{
    Werewolf(int x, int y);
    Werewolf(std::istream &is);
    
    void print() override;
    void save(std::ostream &os) override;
    
    bool accept(std::shared_ptr<IVisitor> visitor) override;
    
    friend std::ostream &operator<<(std::ostream &os, Werewolf &werewolf);
};