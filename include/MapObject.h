#ifndef MAGICTORIO__MAPOBJECT_H_
#define MAGICTORIO__MAPOBJECT_H_
#include "RenderObject.h"
#include <unordered_map>

enum ObjectType {
  IronOre,
  Tree
};

extern std::unordered_map<ObjectType, uint16_t> hashMapObjectHealth;
extern std::unordered_map<ObjectType, sf::FloatRect> hashBordersRect;

sf::FloatRect operator+(const sf::FloatRect& rect, const sf::Vector2f& v);

class MapObject : public RenderObject {
 private:
  ObjectType objectType;
  sf::FloatRect border;
  uint16_t health;
  uint16_t tileIndex;

  void SetBorderCoordinates(const sf::Vector2f& coord);

  friend class AllMapObjects;

 public:
  MapObject(const sf::String& textureName, const sf::IntRect& objectSize,
            const sf::Vector2f& coordinates, const sf::FloatRect& border, const ObjectType& objectType,
            const uint16_t& tileIndex);

  void SetCoordinates(const sf::Vector2f& coordinates);

  void Damage(const uint16_t& damage);

  const sf::FloatRect& GetBorder() const { return border; }
  ObjectType GetObjectType() const { return  objectType; }
};

#endif //MAGICTORIO__MAPOBJECT_H_
