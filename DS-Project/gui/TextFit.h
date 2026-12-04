#pragma once

#include <SFML/Graphics.hpp>

#include <string>

namespace TextFit
{
    inline std::string wrapAtWidth(const sf::Font& font, unsigned size,
        const std::string& source, float width)
    {
        sf::Text measure;
        measure.setFont(font);
        measure.setCharacterSize(size);
        std::string output;
        std::string line;
        std::string word;

        const auto flushWord = [&]()
        {
            if (word.empty())
            {
                return;
            }
            std::string candidate = line.empty() ? word : line + " " + word;
            measure.setString(candidate);
            if (measure.getLocalBounds().width <= width)
            {
                line = candidate;
                word.clear();
                return;
            }

            if (!line.empty())
            {
                output += line + "\n";
                line.clear();
            }

            measure.setString(word);
            if (measure.getLocalBounds().width <= width)
            {
                line = word;
                word.clear();
                return;
            }

            std::string chunk;
            for (std::size_t i = 0; i < word.size(); ++i)
            {
                std::string next = chunk + word[i];
                measure.setString(next);
                if (!chunk.empty() && measure.getLocalBounds().width > width)
                {
                    output += chunk + "\n";
                    chunk.assign(1, word[i]);
                }
                else
                {
                    chunk = next;
                }
            }
            line = chunk;
            word.clear();
        };

        for (std::size_t i = 0; i <= source.size(); ++i)
        {
            char ch = i < source.size() ? source[i] : ' ';
            if (ch == '\n')
            {
                flushWord();
                output += line + "\n";
                line.clear();
            }
            else if (ch == ' ' || ch == '\t' || ch == '\r')
            {
                flushWord();
            }
            else
            {
                word += ch;
            }
        }
        output += line;
        return output;
    }

    inline sf::String fit(const sf::Font& font, const sf::String& source,
        unsigned maximumSize, unsigned minimumSize, float width, float height,
        float lineSpacing = 1.f, unsigned* chosenSize = nullptr,
        float* chosenLineSpacing = nullptr)
    {
        if (maximumSize < minimumSize)
        {
            maximumSize = minimumSize;
        }
        for (unsigned size = maximumSize; size >= minimumSize; --size)
        {
            std::string wrapped = wrapAtWidth(font, size, source.toAnsiString(), width);
            for (int spacingStep = 0; spacingStep <= 4; ++spacingStep)
            {
                float spacing = lineSpacing - static_cast<float>(spacingStep) * 0.05f;
                if (spacing < 0.8f)
                {
                    spacing = 0.8f;
                }
                sf::Text measure(wrapped, font, size);
                measure.setLineSpacing(spacing);
                sf::FloatRect bounds = measure.getLocalBounds();
                if (bounds.width <= width && bounds.height <= height)
                {
                    if (chosenSize != nullptr)
                    {
                        *chosenSize = size;
                    }
                    if (chosenLineSpacing != nullptr)
                    {
                        *chosenLineSpacing = spacing;
                    }
                    return wrapped;
                }
            }
            if (size == minimumSize)
            {
                break;
            }
        }

        if (chosenSize != nullptr)
        {
            *chosenSize = minimumSize;
        }
        if (chosenLineSpacing != nullptr)
        {
            *chosenLineSpacing = 0.8f;
        }
        return wrapAtWidth(font, minimumSize, source.toAnsiString(), width);
    }
}
