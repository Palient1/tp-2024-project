#ifndef MAGICTORIO__MAPOBJECTINTERACTION_H_
#define MAGICTORIO__MAPOBJECTINTERACTION_H_
#include "Collision.h"
#include "AllMapObjects.h"

class MapObjectInteraction : public Collision {
 private:
  AllMapObjects& allMapObjects;

  bool IsBlocked();

 public:
  MapObjectInteraction(MovementAnalyzer& moveA, AllMapObjects& allMapObjects) : Collision(moveA),
                                                                                allMapObjects(allMapObjects) {};

  void Update();
};

#endif //MAGICTORIO__MAPOBJECTINTERACTION_H_
