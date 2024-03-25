#pragma once
#ifndef MAGICTORIO_ANIMATOR_H
#define MAGICTORIO_ANIMATOR_H
#include "Animation.h"
#include "Entity.h"
#include <SFML/Graphics.hpp>
#include <list>

class Animator {
    Entity& entity;
    sf::Time currentTime;
    std::list<Animation> animations;
    Animation* currentAnimation;

    Animation* FindAnimation(AnimationName name);
    void SwitchAnimation(Animation* animation);
public:

    explicit Animator(Entity& entity);

    Animation& CreateAnimation(const AnimationName& name, const sf::String& textureName,
                               const sf::Time& duration, bool looping);

    void Update(sf::Time const& dt);
    void SwitchAnimation(AnimationName name);
    void restart();

};

#endif //MAGICTORIO_ANIMATOR_H
