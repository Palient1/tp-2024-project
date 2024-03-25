#include "../include/Animator.h"

// PRIVATE METHODS

Animation* Animator::FindAnimation(const AnimationName nameToFind) {

  for (auto it = animations.begin(); it != animations.end(); ++it)
  {
    if (it->name == nameToFind) {
      return &*it;
    }
  }

  return nullptr;
}

// Switches current animation via Animation*
void Animator::SwitchAnimation(Animation* animation) {
  if (animation != nullptr)
  {
    if (currentAnimation == animation) {
      return;
    }
    entity.GetTexture().loadFromFile("textures/" + animation->textureName);
    entity.GetSprite().setTexture(entity.GetTexture());
  }

  // If previous animation != animation then resets timer
  currentAnimation = animation;
  currentTime = sf::Time::Zero;
}


// CONSTRUCTOR

Animator::Animator(Entity& entity) : currentAnimation(nullptr), entity(entity) {}

// PUBLIC METHODS

Animation& Animator::CreateAnimation(const AnimationName& name, const sf::String& textureName,
                                     const sf::Time& duration, bool looping) {
  animations.emplace_back(name, textureName, duration, looping);

  // Checks if there wasn't any animations before and switches to it that case
  if (currentAnimation == nullptr) {
    SwitchAnimation(&animations.back());
  }

  return animations.back();
}

// Switches current animation via AnimationName
void Animator::SwitchAnimation(AnimationName name) {
  Animation* animation = FindAnimation(name);
  if (animation != nullptr) {
    SwitchAnimation(animation);
  }
}

// Restarts current animation
void Animator::restart() {
  currentTime = sf::Time::Zero;
}

// Counts number of current frame and sets corresponding rectangle
void Animator::Update(sf::Time const& dt) {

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

  entity.GetSprite().setTextureRect(currentAnimation->frames[currentFrame]);
}