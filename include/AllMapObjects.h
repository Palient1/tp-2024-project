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

  sf::Vector3f GetRandomTileCoordinates();
  uint16_t GetRandomMapIndex();
  void Revive(MapObject& object);

  friend class MapObjectInteraction;
  friend void HandleEvents(sf::Event& event, MovementAnalyzer& moveA, bool& isRunning,
                           sf::RenderWindow& window, Storage& storage, AllMapObjects& allMapObjects,
                           sf::View& view);

 public:
  explicit AllMapObjects(const TileMap&);

  void Draw(sf::RenderWindow& window);
  void Update();
};

#endif //MAGICTORIO__ALLMAPOBJECTS_H_
