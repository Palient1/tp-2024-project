#include "Storage.h"

std::unordered_map<ItemName, uint8_t> hashItemsMaxAmount = {
        {ItemName::Null, 0},
        {ItemName::Wood, 5},
        {ItemName::IronOre, 2}
};

// PRIVATE METHODS

StorageSlot* Storage::FindSlot(const ItemName& name) {
  for (auto it = slots.begin(); it != slots.end(); ++it) {
    if (it->item.name == name) {
      return &*it;
    }
  }
  return nullptr;
}

sf::Vector2f Storage::GetSlotPosition(uint8_t slotNum) {
  sf::Vector2f result;
  result.x = GetSprite().getPosition().x + storageHUDGap.x + slotGap.x * (slotNum % storageSize.x);
  result.y = GetSprite().getPosition().y  + slotGap.y * (slotNum / storageSize.x + 1) -
             GetSprite().getLocalBounds().height + 1;
  return result;
}

void Storage::SetSlot(const ItemName& itemName, const uint16_t& amount, std::deque<StorageSlot>::iterator slot) {

}

void Storage::ClearSlot(std::deque<StorageSlot>::iterator slot) {
  return;
}


// CONSTRUCTOR

Storage::Storage(const sf::String& textureName, const sf::Vector2u& storageSize,
                 const sf::IntRect& objectSize, const sf::Vector2f& coordinates) :
        RenderObject(textureName, objectSize, coordinates), storageSize(storageSize) {
  for (int i = 0; i < storageSize.x * storageSize.y; ++i) {
    slots.emplace_back(GetSlotPosition(i));
  }
  currEmptySlot = slots.begin();
}


// PUBLIC METHODS

void Storage::AddItem(const ItemName& itemName, const uint16_t& amount) {

  // Trys to find slot with such item in storage
  StorageSlot* slotToAdd = FindSlot(itemName);
  uint8_t newAmount = amount;

  // If there is such item add newAmount to this slot. Works smart way
  if (slotToAdd != nullptr) {
    if (slotToAdd->amount + amount <= slotToAdd->maxAmount) {
      slotToAdd->amount += amount;
      return;
    } else {
      newAmount = slotToAdd->maxAmount - amount;
      slotToAdd->amount = slotToAdd->maxAmount;
    }
  }

  // Fill current empty slot with newAmount of itemName. If there is no empty slots, does nothing
  if (currEmptySlot != slots.end()) {
    StorageSlot temp(itemName, newAmount, currEmptySlot->item.GetSprite().getOrigin());
    *currEmptySlot = temp;
    currEmptySlot++;
  }
}


void Storage::Draw(sf::RenderWindow& window) const {
  window.draw(GetSprite());
  for (const auto& slot : slots) {
    slot.Draw(window);
  }
}

sf::Vector2f oldStorageCoordinates;
sf::Vector2f delta;
void Storage::SetCoordinates(const sf::Vector2f& coordinates, const sf::Vector2f& moveSlots) {
  oldStorageCoordinates = sprite.getPosition();
  sprite.setPosition(coordinates);
  delta = - oldStorageCoordinates + sprite.getPosition();

  for (auto& slot : slots) {
    slot.item.sprite.move(delta);
  }

}
