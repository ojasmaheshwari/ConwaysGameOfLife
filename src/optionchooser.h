#ifndef OPTIONCHOOSER_H
#define OPTIONCHOOSER_H

#include <array>
#include <SFML/Graphics/Text.hpp>
#include "resourcemanager.h"

template <size_t NumOptions>
class OptionChooser
{
public:
    typedef std::array<sf::Text, NumOptions> Options;

    OptionChooser(Options &options)
        :   m_options(options),
            m_currentIdx(0)
    {
        highlightCurrentChoice();
    }

    void moveNext()
    {
        clearCurrentChoice();
        m_currentIdx = (m_currentIdx + 1) % m_options.size();
        highlightCurrentChoice();
        playChoiceChangeSound();
    }

    void movePrev()
    {
        clearCurrentChoice();
        if (m_currentIdx == 0) {
            m_currentIdx = m_options.size() - 1;
        } else {
            m_currentIdx--;
        }
        highlightCurrentChoice();
        playChoiceChangeSound();
    }

    void moveBegin()
    {
        clearCurrentChoice();
        m_currentIdx = 0;
        highlightCurrentChoice();
        playChoiceChangeSound();
    }

    void moveEnd()
    {
        clearCurrentChoice();
        m_currentIdx = m_options.size() - 1;
        highlightCurrentChoice();
        playChoiceChangeSound();
    }

    std::string getCurrentChoice()
    {
        std::string text = m_options[m_currentIdx].getString().toAnsiString();
        if (text.starts_with("> ")) {
            return text.substr(2);
        } else {
            return text;
        }
    }

private:

    Options &m_options;
    size_t m_currentIdx;

    void clearCurrentChoice() {
        sf::Text &currentOption = m_options[m_currentIdx];
        std::string text = currentOption.getString().toAnsiString();
        if (text.starts_with("> ")) {
            currentOption.setString(
                text.substr(2)
            );
        }
    }

    void highlightCurrentChoice() {
        sf::Text &currentOption = m_options[m_currentIdx];
        currentOption.setString("> " + currentOption.getString());
    }

    void playChoiceChangeSound() {
        sf::Sound &sound = ResourceManager::getInstance().getChoiceChangeSound();
        sound.play();
    }
};

#endif // OPTIONCHOOSER_H
