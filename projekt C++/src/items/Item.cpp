#include "../../include/items/Item.h"

Item::Item(std::string n, std::string d, Rarity r, int v)
    : name(n), description(d), rarity(r), value(v) {
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << item.name << " (" << item.value << " zl) - " << item.description;
    return os;
}