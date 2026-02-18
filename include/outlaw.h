#pragma once
#include "npc.h"
#include <memory>

class OutlawVisitor : public IVisitor {
private:
    std::shared_ptr<Outlaw> self;
public:
    OutlawVisitor(std::shared_ptr<Outlaw> self);
    bool visit(const std::shared_ptr<Outlaw>& other) override;
    bool visit(const std::shared_ptr<Orc>& other) override;
    bool visit(const std::shared_ptr<Werewolf>& other) override;
};

struct Outlaw : public NPC
{
    Outlaw(int x, int y);
    Outlaw(std::istream &is);
    
    void print() override;
    void save(std::ostream &os) override;
    
    bool accept(std::shared_ptr<IVisitor> visitor) override;
    
    friend std::ostream &operator<<(std::ostream &os, Outlaw &outlaw);
};