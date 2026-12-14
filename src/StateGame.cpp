/**
 * @file StateGame.cpp
 * @brief Definition of the StateGame class
 */

#include "../inc/StateGame.h"

namespace bb
{
   /**
    * @brief StateGame constructor.
    *
    * Initializes the game state object, taking a pointer to the state stack and the number of players.
    *
    * @param stack Pointer to the StateStack to which this game state will belong.
    * @param players Number of players participating in the game.
    */
   StateGame::StateGame(StateStack* stack, int players) : State(stack)
   {
      // initialize blocks and players
      initializeBlocks();
      initializePlayers(players);
   }

   /**
    * @brief Draws the game state.
    *
    * State implementation. Draws the game state to the screen.
    *
    * @param target The sf::RenderTarget where the game state will be drawn.
    * @param states Additional render states (optional).
    */
   void StateGame::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      for (const auto& block : m_blocks)
      {
         target.draw(*block);
      }

      for (const auto& explosion : m_explosions)
      {
         if (explosion->hasEnded())
         {
            target.draw(*explosion);
         }
      }

      for (const auto& upgrade : m_upgrades)
      {
         target.draw(*upgrade);
      }

      for (const auto& player : m_players)
      {
         target.draw(*player);
      }

      for (const auto& bomb : m_bombs)
      {
         target.draw(*bomb);
      }

      for (const auto& destruction : m_destructions)
      {
         target.draw(destruction);
      }

      for (const auto& explosion : m_explosions)
      {
         if (!explosion->hasEnded())
         {
            target.draw(*explosion);
         }
      }
   }

   /**
    * @brief Handles SFML events in the game state.
    *
    * State implementation. Handles SFML events such as keyboard and mouse input.
    *
    * @param event The SFML event to handle.
    */
   void StateGame::event(const sf::Event& event)
   {
      if (event.type == sf::Event::KeyReleased)
      {
         switch (event.key.code)
         {
         case sf::Keyboard::Escape:
            popState();
            break;
         }
      }

      if (event.type == sf::Event::MouseButtonReleased)
      {
         switch (event.key.code)
         {
         case sf::Mouse::Left:
         {
            sf::Vector2i mp = sf::Mouse::getPosition(Context::get()->window);
            addBomb(BombType::Normal, (float)mp.x - 16.f, (float)mp.y - 16.f, 0);
         }
            break;
         case sf::Mouse::Right:
         {
            sf::Vector2i mp = sf::Mouse::getPosition(Context::get()->window);
            addBomb(BombType::Dynamite, (float)mp.x - 16.f, (float)mp.y - 16.f, 0);
         }
            break;
         case sf::Mouse::Middle:
         {
            sf::Vector2i mp = sf::Mouse::getPosition(Context::get()->window);
            addBomb(BombType::Skull, (float)mp.x - 16.f, (float)mp.y - 16.f, 0);
         }
         break;
         }
      }

      for (auto& player : m_players)
      {
         player->event(event);
      }
   }

   /**
    * @brief Updates the game state.
    *
    * State implementation. Updates the game state based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::update(float dt)
   {
      checkEnd();
      updateDestructions(dt);
      updateBombs(dt);
      updateExplosions(dt);
      updatePlayers(dt);
      updateUpgrades(dt);
   }

   /**
    * @brief Checks the game end condition.
    *
    * Checks whether the game end condition is met, for example if only one player remains.
    * If so, the game state is changed to END.
    */
   void StateGame::checkEnd()
   {
      int alive_player_id = -1;
      for (int i = 0; i < (int)m_players.size(); ++i)
      {
         if (!m_players[i]->isDead())
         {
            if (alive_player_id != -1)
            {
               return;
            }
            alive_player_id = i;
         }
      }
      popState();
      pushState(StateID::END, alive_player_id);
   }

   /**
    * @brief Updates destruction effects.
    *
    * Updates animated destruction effects based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::updateDestructions(float dt)
   {
      for (auto destruction_it = m_destructions.begin(); destruction_it != m_destructions.end();)
      {
         destruction_it->update(dt);
         if (destruction_it->hasEnded())
         {
            destruction_it = m_destructions.erase(destruction_it);
         }
         else
         {
            ++destruction_it;
         }
      }
   }

   /**
    * @brief Adds a destruction effect.
    *
    * Adds a new destruction effect at the given position.
    *
    * @param x X coordinate where the destruction effect should be added.
    * @param y Y coordinate where the destruction effect should be added.
    */
   void StateGame::addDestruction(float x, float y)
   {
      AnimatedSprite animated_sprite = AnimatedSprite(
         Context::get()->resources.getTexture(TextureID::DESTRUCTION),
         sf::IntRect(0, 0, 64, 64), 0.1f, 3, false);
      animated_sprite.setPosition(sf::Vector2f(x, y));
      m_destructions.push_back(animated_sprite);
   }

   /**
    * @brief Initializes blocks on the board.
    *
    * Initializes blocks on the game board according to defined rules.
    */
   void StateGame::initializeBlocks()
   {
      // board size and corner coordinates
      sf::Vector2i board_size = sf::Vector2i(15, 15);
      sf::Vector2i left_top = sf::Vector2i(0, 0);
      sf::Vector2i right_top = sf::Vector2i(board_size.x - 1, 0);
      sf::Vector2i right_bottom = sf::Vector2i(board_size.x - 1, board_size.y - 1);
      sf::Vector2i left_bottom = sf::Vector2i(0, board_size.y - 1);

      float block_size = 32.f;
      for (int i = 0; i < board_size.y; ++i)
      {
         for (int j = 0; j < board_size.x; ++j)
         {
            addBlock(BlockType::Snowy, (float)i * block_size, (float)j * block_size);

            if ((i - 1) % 2 == 0 && (j - 1) % 2 == 0)
            {
               addBlock(BlockType::Icy, (float)i * block_size, (float)j * block_size);
            }
            else if (!((i == left_top.y && j == left_top.x) ||
               (i == left_top.y + 1 && j == left_top.x) ||
               (i == left_top.y && j == left_top.x + 1) //left_top
               ||
               (i == right_top.y && j == right_top.x) ||
               (i == right_top.y + 1 && j == right_top.x) ||
               (i == right_top.y && j == right_top.x - 1) //right_top
               ||
               (i == right_bottom.y && j == right_bottom.x) ||
               (i == right_bottom.y - 1 && j == right_bottom.x) ||
               (i == right_bottom.y && j == right_bottom.x - 1) //right_bottom
               ||
               (i == left_bottom.y && j == left_bottom.x) ||
               (i == left_bottom.y - 1 && j == left_bottom.x) ||
               (i == left_bottom.y && j == left_bottom.x + 1))) // left_bottom
               // corners should have 3 empty blocks so the player isn't blocked
            {
               // in other places there is a 75% chance for a wooden block that can be destroyed
               int random_number = std::rand() % 100;
               if (random_number < 75)
               {
                  addBlock(BlockType::Woody, (float)(i * block_size), (float)(j * block_size));
               }
            }
         }
      }
   }

   /**
    * @brief Adds a new block to the board.
    *
    * Adds a new block of the specified type at the given position.
    *
    * @param type The block type to add.
    * @param x X coordinate where the block should be added.
    * @param y Y coordinate where the block should be added.
    */
   void StateGame::addBlock(BlockType type, float x, float y)
   {
      m_blocks.push_back(std::make_shared<Block>(type, sf::Vector2f(x, y)));
   }

   /**
    * @brief Updates bomb states on the board.
    *
    * Updates bomb states on the board based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::updateBombs(float dt)
   {
      for (auto bomb_it = m_bombs.begin(); bomb_it != m_bombs.end();)
      {
         bomb_it->get()->update(dt);
         if (bomb_it->get()->hasExploded())
         {
            // if the bomb exploded, remove it and add an explosion at the same position
            // the position is slightly offset because the bomb sprite is smaller than the explosion sprite
            sf::Vector2f explosion_position = bomb_it->get()->getPosition();
            explosion_position.x -= 15;
            explosion_position.y -= 11;
            addExplosion(bomb_it->get()->getType(), explosion_position.x, explosion_position.y);
            auto& bomb_owner = m_players[bomb_it->get()->getPlayerId()];
            bomb_owner->setBombs(bomb_owner->getBombs() + 1);
            bomb_it = m_bombs.erase(bomb_it);
         }
         else
         {
            ++bomb_it;
         }
      }
   }

   /**
    * @brief Adds a new bomb to the board.
    *
    * Adds a new bomb of the specified type at the given position and assigns it to a player.
    *
    * @param type The bomb type to add.
    * @param x X coordinate where the bomb should be added.
    * @param y Y coordinate where the bomb should be added.
    * @param player_id Identifier of the player assigned to the bomb.
    */
   void StateGame::addBomb(BombType type, float x, float y, int player_id)
   {
      // add the bomb and play one of three random sounds
      int random_number = std::rand() % 3;
      playSound((SoundID)((int)SoundID::BOMB0 + random_number));
      m_bombs.push_back(std::make_shared<Bomb>(type, sf::Vector2f(x, y), player_id));
   }

   /**
    * @brief Updates explosion states on the board.
    *
    * Updates explosion states on the board based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::updateExplosions(float dt)
   {
      for (auto& explosion : m_explosions)
      {
         explosion->update(dt);
         if (!explosion->hasEnded())
         {
            // if the explosion has not finished, check all blocks and players it may affect
            for (auto block_it = m_blocks.begin(); block_it != m_blocks.end();)
            {
               // if the block is wooden and collides with the explosion
               // another polymorphism: checkCollision expects shared_ptr<Collisionable>
               // and we pass shared_ptr<Block>
               if (block_it->get()->getType() == BlockType::Woody && explosion->checkCollision(*block_it))
               {
                  // add the destruction animation at position offset by -16,-16
                  sf::Vector2f destruction_position = block_it->get()->getPosition();
                  destruction_position.x -= 16;
                  destruction_position.y -= 16;
                  addDestruction(destruction_position.x, destruction_position.y);
                  
                  // at this point also create an upgrade that the player can pick up
                  int random_number = std::rand() % 100;
                  if (random_number < 15)
                  {
                     addUpgrade(UpgradeType::ADDITIONAL_BOMB,
                        block_it->get()->getPosition().x, block_it->get()->getPosition().y);
                  }
                  else if (random_number < 30) // 15% chance for bomb type upgrade
                  {
                     addUpgrade(UpgradeType::BOMB_TYPE,
                        block_it->get()->getPosition().x, block_it->get()->getPosition().y);
                  }
                  else if (random_number < 45) // 15% chance for speed upgrade
                  {
                     addUpgrade(UpgradeType::SPEED,
                        block_it->get()->getPosition().x, block_it->get()->getPosition().y);
                  }
                  block_it = m_blocks.erase(block_it);
               }
               else
               {
                  ++block_it;
               }
            }

            for (auto upgrade_it = m_upgrades.begin(); upgrade_it != m_upgrades.end();)
            {
               // upgrades that are destructible can be destroyed by collision with the explosion
               if (upgrade_it->get()->isDestructible() && explosion->checkCollision(*upgrade_it))
               {
                  upgrade_it = m_upgrades.erase(upgrade_it);
               }
               else
               {
                  ++upgrade_it;
               }
            }

            for (auto& player : m_players)
            {
               // if the player is not currently dying (animation), also check collision with the explosion
               // polymorphism used again
               if (!player->isDying() && explosion->checkCollision(player))
               {
                  // set the player's state to dying and play a random death sound
                  int random_number = std::rand() % 5;
                  playSound((SoundID)((int)SoundID::DEAD0 + random_number));
                  player->setDying(true);
               }
            }
         }
      }
   }

   /**
    * @brief Adds a new explosion to the board.
    *
    * Adds a new explosion of the specified type at the given position.
    *
    * @param type The type of bomb/explosion to add.
    * @param x The x coordinate where the explosion will be placed.
    * @param y The y coordinate where the explosion will be placed.
    */
   void StateGame::addExplosion(BombType type, float x, float y)
   {
      // add the explosion and play explosion sound
      m_explosions.push_back(std::make_shared<Explosion>(type, sf::Vector2f(x, y)));
      playSound(SoundID::EXPLOSION);
   }

   /**
    * @brief Initializes players.
    *
    * Initializes players on the game board based on the defined number of players.
    *
    * @param players Number of players participating in the game.
    */
   void StateGame::initializePlayers(int players)
   {
      // if the number of players is invalid, throw an exception
      if (players < 2 || players > 4)
      {
         throw std::runtime_error("StateGame::initializePlayers Wrong players number");
      }

      // two players always exist
      m_players.push_back(std::make_shared<Player>(0, sf::Vector2f(1.f, 1.f), *this));
      m_players.push_back(std::make_shared<Player>(1, sf::Vector2f(447.f, 447.f), *this));
      if (players > 2)
      {
         m_players.push_back(std::make_shared<Player>(2, sf::Vector2f(447.f, 1.f), *this));
      }

      if (players > 3)
      {
         m_players.push_back(std::make_shared<Player>(3, sf::Vector2f(1.f, 447.f), *this));
      }
   }

   /**
    * @brief Updates player states on the board.
    *
    * Updates player states on the board based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::updatePlayers(float dt)
   {
      for (auto& player : m_players)
      {
         player->update(dt);
      }
   }

   /**
    * @brief Updates upgrade states on the board.
    *
    * Updates upgrade states on the board based on elapsed time.
    *
    * @param dt Time (in seconds) elapsed since the last update.
    */
   void StateGame::updateUpgrades(float dt)
   {
      for (auto& upgrade : m_upgrades)
      {
         upgrade->update(dt);
      }
   }

   /**
    * @brief Adds a new upgrade to the board.
    *
    * Adds a new upgrade of the specified type at the given position.
    *
    * @param type The upgrade type to add.
    * @param x X coordinate where the upgrade should be added.
    * @param y Y coordinate where the upgrade should be added.
    */
   void StateGame::addUpgrade(UpgradeType type, float x, float y)
   {
      m_upgrades.push_back(std::make_shared<Upgrade>(type, sf::Vector2f(x, y)));
   }

   /**
    * @brief Updates sound playback.
    *
    * Updates sound playback based on the current game state.
    */
   void StateGame::updateSounds()
   {
      for (auto sound_it = m_sounds.begin(); sound_it != m_sounds.end();)
      {
         if (sound_it->get()->getStatus() != sf::SoundSource::Status::Playing)
         {
            // if the sound is not playing, remove it from the list
            // this is needed because if only one sound existed, sounds would overwrite each other
            sound_it = m_sounds.erase(sound_it);
         }
         else
         {
            ++sound_it;
         }
      }
   }

   /**
    * @brief Plays a sound.
    *
    * Plays the sound with the specified identifier.
    *
    * @param id Identifier of the sound to play.
    */
   void StateGame::playSound(SoundID id)
   {
      // play the sound with id
      auto sound = std::make_shared<sf::Sound>();
      sound->setBuffer(Context::get()->resources.getSound(id));
      sound->play();
      m_sounds.push_back(sound);
   }
}