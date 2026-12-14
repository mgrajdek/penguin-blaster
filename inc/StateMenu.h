/**
 * @file StateMenu.h
 * @brief Declaration of the StateMenu class
 */

#pragma once

#include "MenuItem.h"
#include "State.h"

namespace bb
{
   /**
    * @class StateMenu
    * @brief Class representing the game menu state.
    *
    * The StateMenu class inherits from the State class and implements behavior for the game menu state,
    * where the player can navigate through different options and select them.
    */
   class StateMenu final : public State
   {
   public:
      StateMenu(StateStack* stack);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void event(const sf::Event& event) override;
      void update(float dt) override;

   private:
      void updateSelected(int direction);
      void performSelected();

      int m_selected = 0;
      std::vector<MenuItem> m_items;
      sf::Text m_title;
   };
}
