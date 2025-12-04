#include "npc.h"
#include "dragon.h"
#include "knight.h"
#include "toad.h"
#include <memory>
#include <ostream>
#include <string>

NPC::NPC(NpcType t, const std::string& _name, int _x, int _y) : type(t), name(_name), x(_x), y(_y) {}
NPC::NPC(NpcType t, std::istream &is) : type(t) {
    std::getline(is, name);
    is >> x >> y;
    is.ignore();
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers) {
        o->on_fight(shared_from_this(), defender, win);
    }
}

bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
        long dx = x - other->x;
    long dy = y - other->y;
    return (dx * dx + dy * dy) <= static_cast<long>(distance) * distance;
}

void NPC::save(std::ostream &os) {
    os << name << '\n' << x << '\n' << y << '\n';
}

std::ostream &operator<<(std::ostream &os, const NPC &npc) {
    os << "{ x:" << npc.x << ", y:" << npc.y << " }";
    return os;
}