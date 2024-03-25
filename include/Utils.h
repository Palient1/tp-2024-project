#pragma once
#ifndef MAGICTORIO_UTILS_H
#define MAGICTORIO_UTILS_H
#include <SFML/Graphics.hpp>
#include "../include/Entity.h"
#include "../include/Animator.h"
#include <list>

extern std::list<Animation> allAnimations;
extern sf::Vector2f heroSize;

void SetInitialPosition(Entity& entity);

void Move(Entity& entity, sf::Vector2f coordinates);

// If direction == 0, then entity looks left. Else looks right
void Mirror(Entity& entity, bool direction);

void HandleEvents(sf::Event& event, bool& isRunning, sf::RenderWindow& window);

void HandleMovement(Entity& entity, bool& isRunning, float& time);

void SetAnimations();


#endif //MAGICTORIO_UTILS_H
