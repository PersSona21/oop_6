#pragma once
#include "npc.h"
#include <memory>

class OrcVisitor : public IVisitor {
  private:
    // храним себя
    std::shared_ptr<Orc> self;

  public:
    // исход боя
    OrcVisitor(std::shared_ptr<Orc> self);
    bool visit(const std::shared_ptr<Outlaw> &other) override;
    bool visit(const std::shared_ptr<Orc> &other) override;
    bool visit(const std::shared_ptr<Werewolf> &other) override;
};

struct Orc : public NPC {
    // конструкторы
    Orc(int x, int y);
    Orc(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<IVisitor> visitor) override;

    friend std::ostream &operator<<(std::ostream &os, Orc &orc);
};