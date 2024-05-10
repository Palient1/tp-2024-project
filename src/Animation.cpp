#include "../include/Animation.h"
#include <cstdint>

// CONSTRUCTOR

Animation::Animation(AnimationName name, const sf::String& textureName, const sf::Time& duration, bool looping) :
                     name(name), textureName(textureName), duration(duration), looping(looping) {}

// METHODS

void Animation::AddFrames(sf::Vector2f const& startFrom, sf::Vector2f const& frameSize,
                          uint8_t framesAmount, uint8_t iterations) {

  sf::Vector2f current = startFrom;

  for (uint8_t i = 0; i < iterations; ++i) {
    for (uint8_t j = 0; j < framesAmount; ++j) {
      frames.emplace_back(current.x, current.y, frameSize.x, frameSize.y);
      current.x += frameGap.x;
    }
    current.y += frameGap.y;
    current.x = startFrom.x;
  }
}
