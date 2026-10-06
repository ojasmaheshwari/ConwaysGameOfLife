#include "resourcemanager.h"
#include <SFML/Audio/SoundBuffer.hpp>

ResourceManager::ResourceManager()
    :   m_textFont("JetBrainsMonoNerdFont-Light.ttf"),
    m_choiceChangeSoundBuffer("choice_change.mp3"),
    m_choiceChangeSound(m_choiceChangeSoundBuffer)
{}

ResourceManager& ResourceManager::getInstance()
{
    static ResourceManager singleton;
    return singleton;
}

const sf::Font& ResourceManager::getTextFont() const
{
    return m_textFont;
}

sf::Sound& ResourceManager::getChoiceChangeSound()
{
    return m_choiceChangeSound;
}