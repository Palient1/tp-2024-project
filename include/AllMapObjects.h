#ifndef MAGICTORIO__ALLMAPOBJECTS_H_
#define MAGICTORIO__ALLMAPOBJECTS_H_
#include "MapObject.h"
#include <deque>
#include "MapSamples.h"
#include <random>
#include <set>
#include "TileMap.h"
#include "Entity.h"
#include "Collision.h"

extern std::set<uint16_t> allowedTilesNumber;

class AllMapObjects {
 private:
  std::deque<MapObject> mapObjects;
  std::set<uint16_t> occupiedTiles;
  const TileMap& map;

  sf::Vector2f GetRandomTileCoordinates();
  uint16_t GetRandomMapIndex();

  friend class MapObjectInteraction;

 public:
  explicit AllMapObjects(const TileMap&);

  void Draw(sf::RenderWindow& window);
};

#endif //MAGICTORIO__ALLMAPOBJECTS_H_
