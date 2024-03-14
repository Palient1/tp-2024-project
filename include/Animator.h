#pragma once
#ifndef MAGICTORIO_ANIMATOR_H
#define MAGICTORIO_ANIMATOR_H
#include "Animation.h"
#include <SFML/Graphics.hpp>
#include <list>

class Animator {

    sf::Sprite& sprite;
    sf::Texture& texture;
    sf::Time currentTime;
    std::list<Animation> animations;
    Animation* currentAnimation;
    bool endAnim = false;

    Animation* FindAnimation(AnimationName name);
    void SwitchAnimation(Animation* animation);

public:

    explicit Animator(sf::Sprite& sprite, sf::Texture& texture);

    Animation& CreateAnimation(const AnimationName& name, const sf::String& textureName,
                               const sf::Time& duration, bool looping);

    void Update(sf::Time const& dt);
    bool SwitchAnimation(AnimationName name);
    AnimationName GetCurrentAnimationName() const;
    void restart();
    bool getEndAnim() const {
      return endAnim;
    }
};

#endif //MAGICTORIO_ANIMATOR_H
