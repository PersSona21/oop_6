#include "../include/orc.h"
#include "../include/outlaw.h"
#include "../include/werewolf.h"

// конструктор
OrcVisitor::OrcVisitor(std::shared_ptr<Orc> self) : self(self) {}

// итог боя с разбойником
bool OrcVisitor::visit(const std::shared_ptr<Outlaw> &other) {
    // Орк убивает разбойника
    self->fight_notify(other, true);
    return true;
}
// итог боя с орком
bool OrcVisitor::visit(const std::shared_ptr<Orc> &other) {
    // Орк vs Орк - оба выживают
    self->fight_notify(other, false);
    return false;
}
// итог боя с оборотнем
bool OrcVisitor::visit(const std::shared_ptr<Werewolf> &other) {
    // Орк vs Оборотень - оба выживают
    self->fight_notify(other, false);
    return false;
}
// конструкторы
Orc::Orc(int x, int y) : NPC(OrcType, x, y) {}
Orc::Orc(std::istream &is) : NPC(OrcType, is) {}

void Orc::print() { std::cout << *this; }

void Orc::save(std::ostream &os) {
    os << OrcType << std::endl;
    NPC::save(os);
}

bool Orc::accept(std::shared_ptr<IVisitor> visitor) {
    return visitor->visit(std::static_pointer_cast<Orc>(shared_from_this()));
}

std::ostream &operator<<(std::ostream &os, Orc &orc) {
    os << "orc: " << *static_cast<NPC *>(&orc) << std::endl;
    return os;
}