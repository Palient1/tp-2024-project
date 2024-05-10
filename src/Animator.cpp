#include <utility>

#include "../include/Animator.h"

// PRIVATE METHODS

Animation* Animator::FindAnimation(const AnimationName nameToFind) {
  for (auto it = animations.begin(); it != animations.end(); ++it) {
    if (it->name == nameToFind) {
      return &*it;
    }
  }

  return nullptr;
}

// Switches current animation via Animation*
void Animator::SwitchAnimation(Animation* animation, Entity& entity) {
  if (currentAnimation == animation) {
    return;
  }
  entity.texture.loadFromFile("textures/Textures/" + animation->textureName);
  entity.sprite.setTexture(entity.texture);

  // If previous animation != animation then resets timer
  currentAnimation = animation;
  currentTime = sf::Time::Zero;
}


// CONSTRUCTOR

Animator::Animator(std::list<Animation> animations) : currentAnimation(nullptr),
                                                      animations(std::move(animations)) {};


// PUBLIC METHODS

// Switches current animation via AnimationName
void Animator::SwitchAnimation(AnimationName name, Entity& entity) {
  Animation* animation = FindAnimation(name);
  if (animation != nullptr) {
    SwitchAnimation(animation,entity);
  }
}

// Counts number of current frame and sets corresponding rectangle
void Animator::Update(sf::Time const& dt, Entity& entity) {
  if (currentAnimation == nullptr) {
    return;
  }

  currentTime += dt;
  float scaledTime = (currentTime.asSeconds() / currentAnimation->duration.asSeconds());
  auto numFrames = static_cast<uint8_t>(currentAnimation->frames.size());
  auto currentFrame = static_cast<uint8_t>(scaledTime * numFrames);

  if (currentAnimation->looping) {
    currentFrame %= numFrames;
  }
  else {
    if (currentFrame >= numFrames) {
      currentFrame = numFrames - 1;
    }
  }

  entity.sprite.setTextureRect(currentAnimation->frames[currentFrame]);
}