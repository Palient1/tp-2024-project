#include "MapObject.h"

std::unordered_map<ObjectType, uint16_t> hashMapObjectHealth = {
    {IronOre, 5},
    {Tree, 3}
};

std::unordered_map<ObjectType, sf::FloatRect> hashBordersRect = {
    {IronOre, sf::FloatRect(5, -20, 21, 18)},
    {Tree, sf::FloatRect(6, -25, 20, 13)}
};

//void Move(sf::FloatRect& rect, const sf::Vector2f& coord) {
//  rect.top += coord.y;
//  rect.left += coord.x;
//}

sf::FloatRect operator+(const sf::FloatRect& rect, const sf::Vector2f& v) {
  return {rect.left + v.x, rect.top + v.y, rect.width, rect.height};
}


// PRIVATE METHODS

void MapObject::SetBorderCoordinates(const sf::Vector2f& coord) {
  border.left = coord.x + hashBordersRect[objectType].left;
  border.top = coord.y + hashBordersRect[objectType].top;
}

// CONSTRUCTOR

MapObject::MapObject(const sf::String& textureName, const sf::IntRect& objectSize,
                     const sf::Vector2f& coordinates, const sf::FloatRect& border, const ObjectType& objectType,
                     const uint16_t& tileIndex) :
                              RenderObject(textureName, objectSize, coordinates),
                              objectType(objectType), border(border), health(hashMapObjectHealth[objectType]),
                              tileIndex(tileIndex) {}


// PUBLIC METHODS

void MapObject::SetCoordinates(const sf::Vector2f& coordinates) {
  sprite.setPosition(coordinates);
  SetBorderCoordinates(coordinates);
}

void MapObject::Damage(const uint16_t& damage) {
  sprite.scale(0.9, 0.9);
  SetCoordinates(sprite.getPosition() + sf::Vector2f(1, 0));
  health -= damage;
}
