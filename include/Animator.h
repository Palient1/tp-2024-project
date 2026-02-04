#pragma once
#ifndef MAGICTORIO_ANIMATOR_H
#define MAGICTORIO_ANIMATOR_H
#include "Animation.h"
#include "Entity.h"
#include <SFML/Graphics.hpp>
#include <list>

class Animator {
  sf::Time currentTime;
  std::list<Animation> animations;
  Animation* currentAnimation;

  Animation* FindAnimation(AnimationName name);
  void SwitchAnimation(Animation* animation, Entity& entity);


public:
  explicit Animator(std::list<Animation> animations);
  void Update(sf::Time const& dt, Entity& entity);
  void SwitchAnimation(AnimationName name, Entity& entity);

};

#endif //MAGICTORIO_ANIMATOR_H
