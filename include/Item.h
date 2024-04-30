#pragma one
#ifndef MAGICTORIO_ITEM_H
#define MAGICTORIO_ITEM_H
#include "ItemName.h"
#include "RenderObject.h"
#include <SFML/Graphics.hpp>
#include <unordered_map>

enum class ItemName {
    Null,
    Wood,
    IronOre
};

extern std::unordered_map<ItemName, sf::IntRect> hashItemsCoordinates;

class Item : public RenderObject {
protected:
  ItemName name;
  sf::IntRect textureCoordinates;

  friend class Storage;

public:
    explicit Item(const ItemName& itemName);
    Item(const ItemName& itemName, const sf::Vector2f& coordinates);
    Item& operator=(const Item& item);

    ItemName GetName() const;
    void Draw(sf::RenderWindow& window) const;
};

#endif //MAGICTORIO_ITEM_H
