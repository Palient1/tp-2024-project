#ifndef MAGICTORIO_MAPINTERACTION_H
#define MAGICTORIO_MAPINTERACTION_H
#include "TileMap.h"
#include "Barrier.h"
#include "Entity.h"
#include "MovementAnalyzer.h"
#include <cmath>
#include "Collision.h"

class MapInteraction : public Collision {
  unsigned int currentTile;

  bool isBlocked (const TileMap& map);

public:
  explicit MapInteraction(MovementAnalyzer& moveA) : Collision(moveA), currentTile() {}

  void Update(const TileMap& map);
};

#endif //MAGICTORIO_MAPINTERACTION_H
