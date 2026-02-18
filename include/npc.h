#pragma once
#include <iostream>
#include <memory>
#include <cstring>
#include <string>
#include <random>
#include <fstream>
#include <set>
#include <cmath>
#include <vector>

struct NPC;
struct Outlaw;
struct Orc;
struct Werewolf;
using set_t = std::set<std::shared_ptr<NPC>>;

enum NpcType
{
    Unknown = 0,
    OutlawType = 1,
    OrcType = 2,
    WerewolfType = 3
};

// Интерфейс Observer для уведомлений о боях
struct IFightObserver{
    // attacker - кто атаковал, defender - кого атаковали, win - победил ли attacker
    virtual void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) = 0;
    virtual ~IFightObserver() = default;
};

// Интерфейс Visitor для обработки боев
class IVisitor {
public:
    virtual bool visit(const std::shared_ptr<Outlaw>& other) = 0;
    virtual bool visit(const std::shared_ptr<Orc>& other) = 0;
    virtual bool visit(const std::shared_ptr<Werewolf>& other) = 0;
    virtual ~IVisitor() = default;
};

//Базовый класс NPC
struct NPC : public std::enable_shared_from_this<NPC>{
    NpcType type;
    int x{0};
    int y{0};
    std::vector<std::shared_ptr<IFightObserver>> observers;

    NPC(NpcType t, int _x, int _y);
    NPC(NpcType t, std::istream &is);

    void subscribe(std::shared_ptr<IFightObserver> observer);
    void fight_notify(const std::shared_ptr<NPC> defender, bool win);
    virtual bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;

    virtual bool accept(std::shared_ptr<IVisitor> visitor) = 0;
    
    virtual void print() = 0;
    virtual void save(std::ostream &os);

    virtual ~NPC() = default;
    
    friend std::ostream &operator<<(std::ostream &os, NPC &npc);
};