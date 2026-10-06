#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <SFML/Graphics/Font.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

class ResourceManager
{
public:
    static ResourceManager& getInstance();

    const sf::Font& getTextFont() const;
    sf::Sound& getChoiceChangeSound();

private:

    ResourceManager();

    sf::Font m_textFont;
    sf::SoundBuffer m_choiceChangeSoundBuffer;
    sf::Sound m_choiceChangeSound;
};

#endif // RESOURCEMANAGER_H
