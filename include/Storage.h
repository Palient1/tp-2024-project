#pragma once
#ifndef MAGICTORIO_INVENTORY_H
#define MAGICTORIO_INVENTORY_H
#include "StorageSlot.h"
#include "RenderObject.h"
#include "MapObject.h"
#include <deque>

const sf::Vector2f storageHUDGap= {4, 4};
const sf::Vector2f slotGap = {33, 33};
extern std::unordered_map<ObjectType, ItemName> hashObjectTypeName;

class Storage : public RenderObject {
  sf::Vector2u storageSize;
  std::deque<StorageSlot> slots;
  std::deque<StorageSlot>::iterator currEmptySlot;
  bool isShown = false;

  StorageSlot* FindAnySlot(const ItemName& name);
  StorageSlot* FindNotFullSlot(const ItemName& name);
  sf::Vector2f GetSlotPosition(uint8_t slotNum);
  void SetSlot(const ItemName& itemName, const uint16_t& amount, std::deque<StorageSlot>::iterator slot);
  void ClearSlot(std::deque<StorageSlot>::iterator slot);

public:

  Storage(const sf::String& textureName,  const sf::Vector2u& storageSize,
          const sf::IntRect& objectSize, const sf::Vector2f& coordinates);

  void ChangeVisibility() { isShown = !isShown; }
  bool IsShown() const { return isShown; }

  void AddItem(const ItemName& itemName, const uint16_t& amount);

  void Draw(sf::RenderWindow& window) const;

  void SetCoordinates(const sf::Vector2f& coordinates, const sf::Vector2f& moveSlots);
};


#endif //MAGICTORIO_INVENTORY_H
