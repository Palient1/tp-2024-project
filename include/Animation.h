#pragma once
#ifndef MAGICTORIO_ANIMATION_H
#define MAGICTORIO_ANIMATION_H
#include "AnimationName.h"
#include <SFML/Graphics.hpp>

enum class AnimationName {
    Null,
    Run,
    Idle
};

struct Animation {
  const sf::Vector2f frameGap = sf::Vector2f(144, 16);
  AnimationName name;
  sf::String textureName;
  std::vector<sf::IntRect> frames;
  sf::Time duration;
  bool looping;

  Animation(AnimationName name, sf::String const& textureName, sf::Time const& duration, bool looping);

  void AddFrames(sf::Vector2f const& startFrom, sf::Vector2f const& frameSize, uint8_t frames, uint8_t iterations);
};

#endif //MAGICTORIO_ANIMATION_H
