#pragma once
#ifndef MAGICTORIO_HEROMOVEMENT_H
#define MAGICTORIO_HEROMOVEMENT_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "Animator.h"
#include "MapInteraction.h"
#include "MovementAnalyzer.h"
#include "Storage.h"
#include <list>


// NOT FINISHED

extern std::list<Animation> allAnimations;
extern sf::Vector2f heroSize;

void SetInitialPosition(Entity& entity);

void HandleEvents(sf::Event& event, MovementAnalyzer& moveA, bool& isRunning,
                  sf::RenderWindow& window, Storage& storage);

void HandleMovement(MovementAnalyzer& moveA, bool& isRunning, const float& time, MapInteraction& mapI, const TileMap& map);

void SetEntityAnimations(Animator& animator, sf::Vector2f& entitySize);

#endif //MAGICTORIO_UTILS_H
