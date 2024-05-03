#ifndef MAGICTORIO__MAPOBJECT_H_
#define MAGICTORIO__MAPOBJECT_H_
#include "RenderObject.h"
#include <unordered_map>

enum ObjectType {
  IronOre,
  Tree
};

extern std::unordered_map<ObjectType, uint16_t> hashMapObjectHealth;



class MapObject : public RenderObject {
 private:
  ObjectType objectType;
  sf::FloatRect border;
  uint16_t health;

 public:
  MapObject(const sf::String& textureName, const sf::IntRect& objectSize,
            const sf::Vector2f& coordinates, const sf::FloatRect& border, const ObjectType& objectType);

  const sf::FloatRect& GetBorder() const { return border; }
};

#endif //MAGICTORIO__MAPOBJECT_H_
