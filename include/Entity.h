#pragma once
#ifndef MAGICTORIO_ENTITY_H
#define MAGICTORIO_ENTITY_H
#include <SFML/Graphics.hpp>
#include <list>
#include "Animation.h"

class Entity {
  sf::Image image;
  sf::Texture texture;
  sf::Sprite sprite;
  bool direction;

public:

    Entity() : image(), texture(), sprite(), direction(true) {}

    bool SetImage(const sf::String& imageName);

    sf::Texture& GetTexture();
    sf::Sprite& GetSprite();
    bool& GetDirection();

};

#endif //MAGICTORIO_ENTITY_H
