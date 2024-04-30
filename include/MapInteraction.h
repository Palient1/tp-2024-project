#ifndef MAGICTORIO_MAPINTERACTION_H
#define MAGICTORIO_MAPINTERACTION_H
#include "TileMap.h"
#include "Barrier.h"
#include "Entity.h"
#include "MovementAnalyzer.h"
#include <cmath>

class MapInteraction {
  unsigned int currentTile;
  sf::Vector2f fixEntityCoord;
  const float preventMoveTermY = 0.7;
    const float preventMoveTermX = 0.9;

  bool isBlocked (MovementAnalyzer& moveA, const TileMap& map);

public:
  void Update(MovementAnalyzer& moveA, const TileMap& map);

};

#endif //MAGICTORIO_MAPINTERACTION_H
