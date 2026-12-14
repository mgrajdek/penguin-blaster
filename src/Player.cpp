/**
 * @file Player.cpp
 * @brief Definition of the Player class
 */

#include "../inc/Context.h"
#include "../inc/Player.h"
#include "../inc/StateGame.h"

namespace bb
{
   /**
    * @brief Player constructor.
    *
    * Initializes the player object based on its identifier, starting position and a reference to the StateGame object.
    *
    * @param id Player identifier.
    * @param position Player starting position.
    * @param game Reference to the StateGame in which the player plays.
    */
   Player::Player(int id, const sf::Vector2f& position, StateGame& game)
      : m_id(id), m_collision_rect(sf::FloatRect(12, 2, 9, 28)),
      m_collision_rect_blocks(sf::FloatRect(12, 24, 9, 6)),
      m_sprite(id, position), m_game(game)
   {
      // set keys depending on the player id
      if (id == 0)
      {
         m_keys[0] = sf::Keyboard::S;
         m_keys[1] = sf::Keyboard::D;
         m_keys[2] = sf::Keyboard::W;
         m_keys[3] = sf::Keyboard::A;
         m_keys[4] = sf::Keyboard::Space;
      }
      else if (id == 1)
      {
         m_keys[0] = sf::Keyboard::Down;
         m_keys[1] = sf::Keyboard::Right;
         m_keys[2] = sf::Keyboard::Up;
         m_keys[3] = sf::Keyboard::Left;
         m_keys[4] = sf::Keyboard::Enter;
      }
      else if (id == 2)
      {
         m_keys[0] = sf::Keyboard::K;
         m_keys[1] = sf::Keyboard::L;
         m_keys[2] = sf::Keyboard::I;
         m_keys[3] = sf::Keyboard::J;
         m_keys[4] = sf::Keyboard::P;
      }
      else if (id == 3)
      {
         m_keys[0] = sf::Keyboard::Numpad5;
         m_keys[1] = sf::Keyboard::Numpad6;
         m_keys[2] = sf::Keyboard::Numpad8;
         m_keys[3] = sf::Keyboard::Numpad4;
         m_keys[4] = sf::Keyboard::Numpad0;
      }
   }

   /**
    * @brief Draws the player.
    *
    * sf::Drawable implementation. Draws the player object to the screen.
    *
    * @param target The sf::RenderTarget where the player will be drawn.
    * @param states Additional render states (optional).
    */
   void Player::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   /**
    * @brief Handles events for the player.
    *
    * Eventable implementation. Handles events related to the player.
    *
    * @param event The sf::Event.
    */
   void Player::event(const sf::Event& event)
   {
      // if the player is dying, they cannot be controlled
      if (m_sprite.isDying())
      {
         return;
      }

      // player control: many conditions to keep movement smooth
      if (event.type == sf::Event::KeyPressed)
      {
         if (event.key.code == m_keys[0])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            m_direction.y = 1.f;
            if (m_direction.x != 0.f)
            {
               // divide directions by sqrt(2) so diagonal movement isn't faster
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[1])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            m_direction.x = 1.f;
            if (m_direction.y != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[2])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            m_direction.y = -1.f;
            if (m_direction.x != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[3])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            m_direction.x = -1.f;
            if (m_direction.y != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
      }

      if (event.type == sf::Event::KeyReleased)
      {
         if (event.key.code == m_keys[0])
         {
            if (m_direction.x < 0)
            {
               m_direction.x = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            }
            else if (m_direction.x > 0.f)
            {
               m_direction.x = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            }
            else
            {
               if (m_direction.y > 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_DOWN);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_UP);
               }
            }
            if (m_direction.y > 0.f)
            {
               m_direction.y = 0.f;
            }
         }
         else if (event.key.code == m_keys[1])
         {
            if (m_direction.y < 0)
            {
               m_direction.y = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            }
            else if (m_direction.y > 0.f)
            {
               m_direction.y = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            }
            else
            {
               if (m_direction.x > 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_RIGHT);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
               }
            }
            if (m_direction.x > 0.f)
            {
               m_direction.x = 0.f;
            }
         }
         else if (event.key.code == m_keys[2])
         {
            if (m_direction.x < 0)
            {
               m_direction.x = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            }
            else if (m_direction.x > 0.f)
            {
               m_direction.x = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            }
            else
            {
               if (m_direction.y < 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_DOWN);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_UP);
               }
            }
            if (m_direction.y < 0.f)
            {
               m_direction.y = 0.f;
            }
         }
         else if (event.key.code == m_keys[3])
         {
            if (m_direction.y < 0)
            {
               m_direction.y = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            }
            else if (m_direction.y > 0.f)
            {
               m_direction.y = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            }
            else
            {
               if (m_direction.x < 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_LEFT);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
               }
            }
            if (m_direction.x < 0.f)
            {
               m_direction.x = 0.f;
            }
         }

         // player places a bomb in the game world
         if (event.key.code == m_keys[4])
         {
            if (m_bombs > 0)
            {
               m_game.addBomb(m_bomb_type, getPosition().x, getPosition().y, m_id);
               --m_bombs;
            }
         }
      }
   }

   /**
    * @brief Updates the player state.
    *
    * Updatable implementation. Updates the player state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void Player::update(float dt)
   {
      randomSound();
      m_sprite.update(dt);
      // increase position by direction * speed
      sf::Vector2f new_position = getPosition();
      new_position.x += m_direction.x * m_speed;
      new_position.y += m_direction.y * m_speed;

      // increase left and top of the collision rectangle because its coordinates are relative to position
      sf::FloatRect collision_rect = getCollisionRectBlocks();
      collision_rect.left += m_direction.x * m_speed;
      collision_rect.top += m_direction.y * m_speed;

      for (auto upgrade_it = m_game.m_upgrades.begin(); upgrade_it != m_game.m_upgrades.end();)
      {
         // check if the upgrade has been collected
         if (upgrade_it->get()->checkCollision(getCollisionRect()))
         {
            // play a sound and, depending on the upgrade, increase player stats
            m_game.playSound(SoundID::UPGRADE);
            switch (upgrade_it->get()->getType())
            {
            case UpgradeType::ADDITIONAL_BOMB:
               ++m_bombs;
               break;
            case UpgradeType::BOMB_TYPE:
               m_bomb_type = (BombType)std::min((int)m_bomb_type + 1, 3);
               break;
            case UpgradeType::SPEED:
               m_speed += 0.1f;
               m_sprite.setRunTimePerFrame(m_sprite.getRunTimePerFrame() - 0.01f);
               break;
            }
            upgrade_it = m_game.m_upgrades.erase(upgrade_it);
         }
         else
         {
            ++upgrade_it;
         }
      }

      // if the player leaves the window, do not update their position
      if (collision_rect.left < 0.f || collision_rect.left > 480.f - collision_rect.width ||
         collision_rect.top < 0.f || collision_rect.top > 480.f - collision_rect.height)
      {
         return;
      }

      // if the player collides with a block, do not update their position
      for (const auto& block : m_game.m_blocks)
      {
         if (block->getType() == BlockType::Snowy)
         {
            continue;
         }

         if (block->checkCollision(collision_rect))
         {
            return;
         }
      }

      // update player position
      setPosition(new_position);
   }

   /**
    * @brief Returns the player's collision rectangle.
    *
    * Collisionable implementation. Returns the player's collision rectangle.
    *
    * @return The player's collision rectangle.
    */
   sf::FloatRect Player::getCollisionRect() const
   {
      sf::FloatRect real_collision_rect = m_collision_rect;
      real_collision_rect.left += getPosition().x;
      real_collision_rect.top += getPosition().y;
      return real_collision_rect;
   }

   /**
    * @brief Returns the player's collision rectangle relative to blocks.
    *
    * @return The player's collision rectangle relative to blocks.
    */
   sf::FloatRect Player::getCollisionRectBlocks() const
   {
      // return player's collision relative to blocks only, to make collisions feel more natural
      sf::FloatRect real_collision_rect_blocks = m_collision_rect_blocks;
      real_collision_rect_blocks.left += getPosition().x;
      real_collision_rect_blocks.top += getPosition().y;
      return real_collision_rect_blocks;
   }

   /**
    * @brief Returns the number of bombs the player can place.
    *
    * @return The player's bomb count.
    */
   int Player::getBombs() const
   {
      return m_bombs;
   }

   /**
    * @brief Sets the number of bombs the player can place.
    *
    * @param bombs New bomb count for the player.
    */
   void Player::setBombs(int bombs)
   {
      m_bombs = bombs;
   }

   /**
    * @brief Returns the player's position.
    *
    * @return The player's position.
    */
   sf::Vector2f Player::getPosition() const
   {
      return m_sprite.getPosition();
   }

   /**
    * @brief Sets the player's position.
    *
    * @param position The new player position.
    */
   void Player::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   /**
    * @brief Checks whether the player is dead.
    *
    * @return true if the player is dead, false otherwise.
    */
   bool Player::isDead() const
   {
      return m_sprite.isDead();
   }

   /**
    * @brief Checks whether the player is dying.
    *
    * @return true if the player is dying, false otherwise.
    */
   bool Player::isDying() const
   {
      return m_sprite.isDying();
   }

   /**
    * @brief Sets the dying status for the player.
    *
    * @param dead true if the player should die, false otherwise.
    */
   void Player::setDying(bool dead)
   {
      if (dead == true)
      {
         m_sprite.setAnimation(PlayerAnimation::DEAD);
         m_direction = sf::Vector2f(0.f, 0.f);
      }
   }

   /**
    * @brief Plays a random sound for the player.
    */
   void Player::randomSound()
   {
      int random_number = std::rand() % 1000;
      if (random_number < 1) // 0.1% chance for a random player sound
      {
         random_number = std::rand() % 3;
         m_game.playSound((SoundID)((int)SoundID::CALL0 + random_number));
      }
   }
}