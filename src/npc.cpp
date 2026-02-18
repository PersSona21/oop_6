#include "../include/npc.h"
#include "../include/orc.h"
#include "../include/outlaw.h"
#include "../include/werewolf.h"

// конструкторы
NPC::NPC(NpcType t, int _x, int _y) : type(t), x(_x), y(_y) {}

NPC::NPC(NpcType t, std::istream &is) : type(t) {
    is >> x;
    is >> y;
}

// добавляем observer в вектор
void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}
// проводит бой
void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers)
        o->on_fight(shared_from_this(), defender, win);
}

// расчёт растояния
bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    if (std::pow(x - other->x, 2) + std::pow(y - other->y, 2) <=
        std::pow(distance, 2))
        return true;
    else
        return false;
}

// сохранение
void NPC::save(std::ostream &os) {
    os << x << std::endl;
    os << y << std::endl;
}

// вывод
std::ostream &operator<<(std::ostream &os, NPC &npc) {
    os << "{ x:" << npc.x << ", y:" << npc.y << "} ";
    return os;
}