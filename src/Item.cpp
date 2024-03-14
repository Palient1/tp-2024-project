#include "../include/Item.h"

std::unordered_map<ItemName, sf::IntRect> hashItemsCoordinates = {
        {ItemName::Null, sf::IntRect(0, 0, 32, 32)},
        {ItemName::Wood, sf::IntRect(32, 0, 32, 32)},
        {ItemName::IronOre, sf::IntRect(64, 0, 32, 32)},
};

// CONSTRUCTOR

Item::Item(ItemName itemName) : name(itemName), textureName("textures/allItemsTextures.png"), texture() {

  texture.loadFromFile(textureName);
  coordinates = hashItemsCoordinates[name];

}