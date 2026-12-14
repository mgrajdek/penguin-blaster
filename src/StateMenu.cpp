/**
 * @file StateMenu.cpp
 * @brief Definition of the StateMenu class
 */

#include "../inc/StateMenu.h"

namespace bb
{
   /**
    * @brief StateMenu constructor.
    *
    * Initializes the menu state object, taking a pointer to the state stack.
    *
    * @param stack Pointer to the StateStack that will own this menu state.
    */
   StateMenu::StateMenu(StateStack* stack) : State(stack)
   {
      m_title.setFont(Context::get()->resources.getFont(FontID::PIXEL));
      m_title.setString("Penguin Blaster");
      m_title.setCharacterSize(36);
      m_title.setFillColor(sf::Color::Cyan);

      sf::FloatRect title_bounds = m_title.getLocalBounds();
      m_title.setOrigin(
         title_bounds.left + title_bounds.width / 2.f,
         title_bounds.top + title_bounds.height / 2.f
      );
      m_title.setPosition(240.f, 60.f);

      // place menu items
      m_items.push_back(MenuItem(sf::Vector2f(160.f, 128.f), "2 PLAYERS",
         Context::get()->resources.getFont(FontID::PIXEL)));

      m_items.push_back(MenuItem(sf::Vector2f(160.f, 192.f), "3 PLAYERS",
         Context::get()->resources.getFont(FontID::PIXEL)));

      m_items.push_back(MenuItem(sf::Vector2f(160.f, 256.f), "4 PLAYERS",
         Context::get()->resources.getFont(FontID::PIXEL)));

      m_items.push_back(MenuItem(sf::Vector2f(192.f, 320.f), "GUIDE",
         Context::get()->resources.getFont(FontID::PIXEL)));

      m_items.push_back(MenuItem(sf::Vector2f(200.f, 384.f), "QUIT",
         Context::get()->resources.getFont(FontID::PIXEL)));

      updateSelected(0);
   }

   /**
    * @brief Draws the menu state.
    *
    * Implementation of the base class `State`. Draws the menu state on the screen.
    *
    * @param target The sf::RenderTarget where the menu state will be drawn.
    * @param states Additional render states (optional).
    */
   void StateMenu::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_title);
      
      for (const auto& item : m_items)
      {
         target.draw(item);
      }
   }

   /**
    * @brief Handles SFML events in the menu state.
    *
    * Implementation of the base class `State`. Handles SFML events such as
    * keyboard and mouse input.
    *
    * @param event The SFML event to handle.
    */
   void StateMenu::event(const sf::Event& event)
   {
      if (event.type == sf::Event::KeyReleased)
      {
         switch (event.key.code)
         {
         case sf::Keyboard::Up:
         case sf::Keyboard::W:
            updateSelected(-1);
            break;
         case sf::Keyboard::Down:
         case sf::Keyboard::S:
            updateSelected(1);
            break;
         case sf::Keyboard::Space:
         case sf::Keyboard::Enter:
            performSelected();
            break;
         default:
            break;
         }
      }
   }


   /**
    * @brief Updates the menu state.
    *
    * Implementation of the base class `State`. Updates the menu state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateMenu::update(float dt)
   {
   }

   /**
    * @brief Updates the selected menu option.
    *
    * Updates the menu selection based on the navigation direction.
    *
    * @param direction Navigation direction (-1 for up, 1 for down).
    */
   void StateMenu::updateSelected(int direction)
   {
      int new_selected = m_selected + direction;
      if (new_selected < 0)
      {
         new_selected = static_cast<int>(m_items.size()) - 1; // if we go above range, select the last item
      }
      else if (new_selected >= m_items.size())
      {
         new_selected = 0; // if we go below range, select the first item
      }
      m_items[m_selected].deselect();
      m_items[new_selected].select();
      m_selected = new_selected;
   }

   /**
    * @brief Executes the selected menu option.
    *
    * Performs the action associated with the currently selected menu option.
    */
   void StateMenu::performSelected()
   {
      // depending on choice, push appropriate state onto the stack or quit the game
      if (m_items[m_selected].getText() == "2 PLAYERS")
      {
         pushState(StateID::GAME, 2);
      }

      if (m_items[m_selected].getText() == "3 PLAYERS")
      {
         pushState(StateID::GAME, 3);
      }

      if (m_items[m_selected].getText() == "4 PLAYERS")
      {
         pushState(StateID::GAME, 4);
      }

      if (m_items[m_selected].getText() == "GUIDE")
      {
         pushState(StateID::GUIDE);
      }

      if (m_items[m_selected].getText() == "QUIT")
      {
         Context::get()->window.close();
      }
   }
}