#pragma one
#ifndef MAGICTORIO_ITEM_H
#define MAGICTORIO_ITEM_H
#include "ItemName.h"
#include <SFML/Graphics.hpp>
#include <unordered_map>

extern std::unordered_map<ItemName, sf::IntRect> hashItemsCoordinates;

class Item : public sf::Drawable, public sf::Transformable {

  ItemName name;
  sf::Texture texture;
  const sf::String textureName;
  sf::IntRect coordinates;

public:
    Item(ItemName itemName);

};

#endif //MAGICTORIO_ITEM_H
