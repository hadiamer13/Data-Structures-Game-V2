#pragma once

#include <SFML/Graphics.hpp>

#include "./Button.h"
#include "../HowToPlay.h"

// Modal step-by-step overlay shown on top of a level. It draws a dim layer, a highlight
// outline with a line to a text panel, and Back / Skip / Next buttons.
// It does not decide which element to highlight: the owner calls setHighlight each frame.
class HowToPlayOverlay
{
public:
    HowToPlayOverlay();

    // Stores font and button frame. Call once before open.
    void init(const sf::Font& font, const sf::Texture* frame);

    // Starts the overlay for a mission. Returns false (and stays closed) if the mission has no steps.
    bool open(int mission);

    // Closes the overlay immediately.
    void close();

    bool isActive() const;
    int mission() const;

    // Returns the step being shown, or nullptr when inactive.
    const HowToPlayStep* currentStep() const;

    // Sets the on-screen rectangle the current step points at. valid is false if nothing can be highlighted.
    void setHighlight(sf::FloatRect rect, bool valid);

    // Handles one event. Returns true when the overlay is active, so the caller must not pass the event on.
    bool handleEvent(const sf::Event& event, const sf::RenderWindow& window);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

private:
    static void onNext(void* context);
    static void onBack(void* context);
    static void onSkip(void* context);

    void next();
    void back();
    void refresh();
    void layoutPanel();

    const sf::Font* m_font;
    int m_mission;
    int m_index;
    int m_count;
    bool m_active;
    bool m_hasHighlight;
    sf::FloatRect m_highlight;
    sf::FloatRect m_panel;

    sf::RectangleShape m_dim;
    sf::RectangleShape m_outline;
    sf::RectangleShape m_panelShape;
    sf::Vertex m_arrow[2];
    sf::CircleShape m_dot;
    sf::Text m_title;
    sf::Text m_counter;
    sf::Text m_body;

    Button m_back;
    Button m_skip;
    Button m_next;
};