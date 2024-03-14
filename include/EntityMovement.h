#pragma once
#ifndef MAGICTORIO_HEROMOVEMENT_H
#define MAGICTORIO_HEROMOVEMENT_H
#include <SFML/Graphics.hpp>
#include "../include/Entity.h"
#include "../include/Animator.h"

void Move(Entity& entity, sf::Vector2f coordinates);

// If direction == 0, then entity looks left. Else looks right
void Mirror(Entity& entity, bool direction);

void HandleEvents(sf::Event& event, bool& isRunning, sf::RenderWindow& window);

void HandleMovement(Entity& entity, bool& isRunning, float& time);

void SetEntityAnimations(Animator& animator, sf::Vector2f& entitySize);

#endif //MAGICTORIO_HEROMOVEMENT_H
