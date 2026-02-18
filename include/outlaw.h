#pragma once
#include "npc.h"
#include <memory>

class OutlawVisitor : public IVisitor {
  private:
    // храним себя
    std::shared_ptr<Outlaw> self;

  public:
    // определяем исход боя
    // override показывает что мы переопределяем функцию
    OutlawVisitor(std::shared_ptr<Outlaw> self);
    bool visit(const std::shared_ptr<Outlaw> &other) override;
    bool visit(const std::shared_ptr<Orc> &other) override;
    bool visit(const std::shared_ptr<Werewolf> &other) override;
};

struct Outlaw : public NPC {
    // конструктор
    Outlaw(int x, int y);
    Outlaw(std::istream &is);
    // вывод и сохранение
    void print() override;
    void save(std::ostream &os) override;
    // defender передаёт себя visitor
    bool accept(std::shared_ptr<IVisitor> visitor) override;
    // вывод
    friend std::ostream &operator<<(std::ostream &os, Outlaw &outlaw);
};