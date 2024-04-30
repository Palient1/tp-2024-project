#pragma once
#ifndef MAGICTORIO_ENTITY_H
#define MAGICTORIO_ENTITY_H
#include <SFML/Graphics.hpp>
#include <list>
#include "Animation.h"

class Entity {
  sf::Texture texture;
  sf::Sprite sprite;

  friend class Animator;
  friend class MapInteraction;
  friend class MovementAnalyzer;
  friend void SetInitialPosition(Entity& entity);

public:
    Entity() : texture(), sprite() {}

    bool SetTexture(const sf::String& imageName);
    sf::Sprite GetSprite() const;
};

#endif //MAGICTORIO_ENTITY_H
