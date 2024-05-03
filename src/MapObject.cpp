#include "MapObject.h"

std::unordered_map<ObjectType, uint16_t> hashMapObjectHealth = {
    {IronOre, 5},
    {Tree, 2}
};


MapObject::MapObject(const sf::String& textureName, const sf::IntRect& objectSize,
                     const sf::Vector2f& coordinates, const sf::FloatRect& border, const ObjectType& objectType) :
                              RenderObject(textureName, objectSize, coordinates),
                              objectType(objectType), border(border), health(hashMapObjectHealth[objectType]) {}

