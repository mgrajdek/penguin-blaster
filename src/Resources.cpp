/**
 * @file Resources.cpp
 * @brief Definition of the Resources class
 */

#include "../inc/Resources.h"

namespace bb
{
   constexpr const char* DATA = "../../../data/";

   /**
    * @brief Resources constructor.
    *
    * Initializes the Resources object and loads assets.
    */
   Resources::Resources()
   {
      load();
   }

   /**
    * @brief Returns a reference to a font by id.
    *
    * @param id The font identifier.
    * @return Reference to the font for the given id.
    * @throws std::runtime_error if the font cannot be retrieved.
    */
   const sf::Font& Resources::getFont(FontID id) const
   {
      return m_font_manager.get(id);
   }

   /**
    * @brief Returns a reference to a texture by id.
    *
    * @param id The texture identifier.
    * @return Reference to the texture for the given id.
    * @throws std::runtime_error if the texture cannot be retrieved.
    */
   const sf::Texture& Resources::getTexture(TextureID id) const
   {
      return m_texture_manager.get(id);
   }

   /**
    * @brief Returns a reference to a sound buffer by id.
    *
    * @param id The sound identifier.
    * @return Reference to the sound buffer for the given id.
    * @throws std::runtime_error if the sound cannot be retrieved.
    */
   const sf::SoundBuffer& Resources::getSound(SoundID id) const
   {
      return m_sound_manager.get(id);
   }

   /**
    * @brief Loads all resources.
    */
   void Resources::load()
   {
      loadFonts();
      loadTextures();
      loadSounds();
   }

   /**
    * @brief Loads fonts from the data/fonts folder.
    */
   void Resources::loadFonts()
   {
      m_font_manager.load(FontID::PIXEL, (std::string(DATA) + "fonts/Pixel.ttf").c_str());
   }

   /**
    * @brief Loads textures from the data/textures folder.
    */
   void Resources::loadTextures()
   {
      m_texture_manager.load(TextureID::PENGUIN0, (std::string(DATA) + "textures/penguin0.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN1, (std::string(DATA) + "textures/penguin1.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN2, (std::string(DATA) + "textures/penguin2.png").c_str());
      m_texture_manager.load(TextureID::PENGUIN3, (std::string(DATA) + "textures/penguin3.png").c_str());
      m_texture_manager.load(TextureID::BOMBS, (std::string(DATA) + "textures/bombs.png").c_str());
      m_texture_manager.load(TextureID::EXPLOSIONS, (std::string(DATA) + "textures/explosions.png").c_str());
      m_texture_manager.load(TextureID::BLOCKS, (std::string(DATA) + "textures/blocks.png").c_str());
      m_texture_manager.load(TextureID::DESTRUCTION, (std::string(DATA) + "textures/destruction.png").c_str());
      m_texture_manager.load(TextureID::UPGRADES, (std::string(DATA) + "textures/upgrades.png").c_str());
   }

   /**
    * @brief Loads sounds from the data/sounds folder.
    */
   void Resources::loadSounds()
   {
      m_sound_manager.load(SoundID::UPGRADE, (std::string(DATA) + "sounds/upgrade.ogg").c_str());
      m_sound_manager.load(SoundID::EXPLOSION, (std::string(DATA) + "sounds/explosion.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD0, (std::string(DATA) + "sounds/dead0.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD1, (std::string(DATA) + "sounds/dead1.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD2, (std::string(DATA) + "sounds/dead2.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD3, (std::string(DATA) + "sounds/dead3.ogg").c_str());
      m_sound_manager.load(SoundID::DEAD4, (std::string(DATA) + "sounds/dead4.ogg").c_str());
      m_sound_manager.load(SoundID::CALL0, (std::string(DATA) + "sounds/call0.ogg").c_str());
      m_sound_manager.load(SoundID::CALL1, (std::string(DATA) + "sounds/call1.ogg").c_str());
      m_sound_manager.load(SoundID::CALL2, (std::string(DATA) + "sounds/call2.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB0, (std::string(DATA) + "sounds/bomb0.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB1, (std::string(DATA) + "sounds/bomb1.ogg").c_str());
      m_sound_manager.load(SoundID::BOMB2, (std::string(DATA) + "sounds/bomb2.ogg").c_str());
   }
}