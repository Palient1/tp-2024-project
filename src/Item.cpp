#include "../include/Item.h"

std::unordered_map<ItemName, sf::IntRect> hashItemsCoordinates = {
        {ItemName::Null, sf::IntRect(0, 0, 30, 30)},
        {ItemName::Wood, sf::IntRect(30, 0, 30, 30)},
        {ItemName::IronOre, sf::IntRect(60, 0, 30, 30)}
};





// CONSTRUCTORS

Item::Item(const ItemName& itemName) : name(itemName), textureCoordinates(hashItemsCoordinates[name]),
                 RenderObject("allItemsTextures.png", hashItemsCoordinates[itemName],
                              sf::Vector2f(50,50)) {}

Item::Item(const ItemName& itemName, const sf::Vector2f& coordinates) :
                 name(itemName), textureCoordinates(hashItemsCoordinates[name]) ,
                 RenderObject("allItemsTextures.png",
                              hashItemsCoordinates[itemName], coordinates){}


// PUBLIC METHODS

Item& Item::operator=(const Item& item) {
  name = item.name;
  textureCoordinates = item.textureCoordinates;
  texture.operator=(item.texture);
  sprite.setTexture(texture);
  sprite.setTextureRect(item.objectSize);
  return *this;
}


ItemName Item::GetName() const { return name; }

void Item::Draw(sf::RenderWindow& window) const {
  window.draw(this->GetSprite());
}
