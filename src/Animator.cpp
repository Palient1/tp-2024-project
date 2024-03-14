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


// CONSTRUCTOR

Animator::Animator(sf::Sprite& sprite, sf::Texture& texture) : currentAnimation(nullptr),
                                                               sprite(sprite), texture(texture) {}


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

void Animator::SwitchAnimation(Animation* animation) {

  if (animation != nullptr)
  {
    if (currentAnimation == animation) {
      return;
    }

    texture.loadFromFile("textures/" + animation->textureName);
    sprite.setTexture(texture);
  }



  // If previous animation != animation then resets timer
  currentAnimation = animation;
  currentTime = sf::Time::Zero;
}

bool Animator::SwitchAnimation(AnimationName name) {

  Animation* animation = FindAnimation(name);
  if (animation != nullptr)
  {
    SwitchAnimation(animation);
    return true;
  }
  return false;
}

AnimationName Animator::GetCurrentAnimationName() const {

  if (currentAnimation != nullptr) {
    return currentAnimation->name;
  }
  return AnimationName::Null;
}

void Animator::restart() {

  currentTime = sf::Time::Zero;
  endAnim = false;
}

void Animator::Update(sf::Time const& dt)
{
  if (currentAnimation == nullptr) {
    return;
  }

  currentTime += dt;
  float scaledTime = (currentTime.asSeconds() / currentAnimation->duration.asSeconds());
  uint8_t numFrames = static_cast<uint8_t>(currentAnimation->frames.size());
  uint8_t currentFrame = static_cast<uint8_t>(scaledTime * numFrames);

  if (currentAnimation->looping) {
    currentFrame %= numFrames;
  }
  else {
    if (currentFrame >= numFrames) {
      currentFrame = numFrames - 1;
      endAnim = true;
    }
  }

  sprite.setTextureRect(currentAnimation->frames[currentFrame]);
}