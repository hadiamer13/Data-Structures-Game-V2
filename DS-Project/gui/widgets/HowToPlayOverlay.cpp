#include "./HowToPlayOverlay.h"

#include <string>

#include "../../contracts/Util.h"
#include "../TextFit.h"
#include "../Theme.h"

namespace
{
    inline const float kPanelWidth = 520.f;
    inline const float kPanelHeight = 230.f;
    inline const float kHighlightPad = 6.f;
    inline const float kDotRadius = 6.f;
    inline const float kBodyWidth = 480.f;
    inline const float kBodyHeight = 112.f;
    inline const unsigned kBodyMaxSize = 18;
    inline const unsigned kBodyMinSize = 12;
    inline const float kButtonOffsetY = 202.f;

    // Fixed panel corners, tried in order. The one with the least overlap on the highlight wins.
    inline const int kCandidateCount = 4;
    inline const float kCandidateX[4] = { 40.f, 720.f, 40.f, 720.f };
    inline const float kCandidateY[4] = { 140.f, 140.f, 380.f, 380.f };

    // Area where two rectangles overlap, or 0 if they do not.
    float overlapArea(const sf::FloatRect& a, const sf::FloatRect& b)
    {
        float left = maxF(a.left, b.left);
        float top = maxF(a.top, b.top);
        float right = minF(a.left + a.width, b.left + b.width);
        float bottom = minF(a.top + a.height, b.top + b.height);
        if (right <= left || bottom <= top)
        {
            return 0.f;
        }
        return (right - left) * (bottom - top);
    }
}

HowToPlayOverlay::HowToPlayOverlay()
    : m_font(nullptr), m_mission(0), m_index(0), m_count(0),
    m_active(false), m_hasHighlight(false)
{
    m_dim.setSize(sf::Vector2f(static_cast<float>(Theme::WindowWidth),
        static_cast<float>(Theme::WindowHeight)));
    m_dim.setFillColor(sf::Color(0, 0, 0, 110));

    m_outline.setFillColor(sf::Color::Transparent);
    m_outline.setOutlineColor(Theme::Current);
    m_outline.setOutlineThickness(4.f);

    m_panelShape.setSize(sf::Vector2f(kPanelWidth, kPanelHeight));
    m_panelShape.setFillColor(Theme::Panel);
    m_panelShape.setOutlineColor(Theme::ButtonOutline);
    m_panelShape.setOutlineThickness(3.f);

    m_dot.setRadius(kDotRadius);
    m_dot.setOrigin(kDotRadius, kDotRadius);
    m_dot.setFillColor(Theme::Current);
}

void HowToPlayOverlay::init(const sf::Font& font, const sf::Texture* frame)
{
    m_font = &font;

    m_title.setFont(font);
    m_title.setCharacterSize(24);
    m_title.setFillColor(Theme::Accent);
    m_title.setOutlineColor(sf::Color(0, 0, 0, 200));
    m_title.setOutlineThickness(2.f);

    m_counter.setFont(font);
    m_counter.setCharacterSize(14);
    m_counter.setFillColor(Theme::Muted);

    m_body.setFont(font);
    m_body.setCharacterSize(18);
    m_body.setFillColor(Theme::Text);

    m_back.init(font, "BACK", sf::Vector2f(0.f, 0.f), sf::Vector2f(110.f, 40.f), onBack, this);
    m_back.setFrame(frame);
    m_skip.init(font, "SKIP TUTORIAL", sf::Vector2f(0.f, 0.f), sf::Vector2f(180.f, 40.f), onSkip, this);
    m_skip.setFrame(frame);
    m_next.init(font, "NEXT", sf::Vector2f(0.f, 0.f), sf::Vector2f(110.f, 40.f), onNext, this);
    m_next.setFrame(frame);
}

bool HowToPlayOverlay::open(int mission)
{
    int count = HowToPlay::stepCount(mission);
    if (count <= 0 || m_font == nullptr)
    {
        return false;
    }
    m_mission = mission;
    m_count = count;
    m_index = 0;
    m_active = true;
    m_hasHighlight = false;
    refresh();
    layoutPanel();
    return true;
}

void HowToPlayOverlay::close()
{
    m_active = false;
}

bool HowToPlayOverlay::isActive() const
{
    return m_active;
}

int HowToPlayOverlay::mission() const
{
    return m_mission;
}

const HowToPlayStep* HowToPlayOverlay::currentStep() const
{
    if (!m_active)
    {
        return nullptr;
    }
    return HowToPlay::stepAt(m_mission, m_index);
}

void HowToPlayOverlay::setHighlight(sf::FloatRect rect, bool valid)
{
    m_highlight = rect;
    m_hasHighlight = valid;
    layoutPanel();
}

bool HowToPlayOverlay::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (!m_active)
    {
        return false;
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        close();
        return true;
    }
    m_back.handleEvent(event, window);
    m_skip.handleEvent(event, window);
    m_next.handleEvent(event, window);
    return true;
}

void HowToPlayOverlay::update(float dt)
{
    if (!m_active)
    {
        return;
    }
    m_back.update(dt);
    m_skip.update(dt);
    m_next.update(dt);
}

void HowToPlayOverlay::draw(sf::RenderTarget& target) const
{
    if (!m_active)
    {
        return;
    }
    target.draw(m_dim);
    if (m_hasHighlight)
    {
        target.draw(m_outline);
        target.draw(m_arrow, 2, sf::Lines);
        target.draw(m_dot);
    }
    target.draw(m_panelShape);
    target.draw(m_title);
    target.draw(m_counter);
    target.draw(m_body);
    m_back.draw(target);
    m_skip.draw(target);
    m_next.draw(target);
}

void HowToPlayOverlay::onNext(void* context)
{
    static_cast<HowToPlayOverlay*>(context)->next();
}

void HowToPlayOverlay::onBack(void* context)
{
    static_cast<HowToPlayOverlay*>(context)->back();
}

void HowToPlayOverlay::onSkip(void* context)
{
    static_cast<HowToPlayOverlay*>(context)->close();
}

void HowToPlayOverlay::next()
{
    if (m_index + 1 >= m_count)
    {
        close();
        return;
    }
    ++m_index;
    refresh();
}

void HowToPlayOverlay::back()
{
    if (m_index > 0)
    {
        --m_index;
        refresh();
    }
}

void HowToPlayOverlay::refresh()
{
    const HowToPlayStep* step = HowToPlay::stepAt(m_mission, m_index);
    if (step == nullptr || m_font == nullptr)
    {
        return;
    }
    m_title.setString(step->title);

    unsigned size = kBodyMaxSize;
    float spacing = 1.f;
    m_body.setString(TextFit::fit(*m_font, step->body, kBodyMaxSize, kBodyMinSize,
        kBodyWidth, kBodyHeight, 1.f, &size, &spacing));
    m_body.setCharacterSize(size);
    m_body.setLineSpacing(spacing);

    m_counter.setString("STEP " + std::to_string(m_index + 1) + " / " + std::to_string(m_count));
    m_next.setLabel(m_index + 1 == m_count ? "START" : "NEXT");
    m_back.setEnabled(m_index > 0);
}

void HowToPlayOverlay::layoutPanel()
{
    int best = 0;
    if (m_hasHighlight)
    {
        float bestOverlap = -1.f;
        for (int i = 0; i < kCandidateCount; ++i)
        {
            sf::FloatRect candidate(kCandidateX[i], kCandidateY[i], kPanelWidth, kPanelHeight);
            float area = overlapArea(candidate, m_highlight);
            if (bestOverlap < 0.f || area < bestOverlap)
            {
                bestOverlap = area;
                best = i;
            }
        }
    }
    m_panel = sf::FloatRect(kCandidateX[best], kCandidateY[best], kPanelWidth, kPanelHeight);

    float left = m_panel.left;
    float top = m_panel.top;
    m_panelShape.setPosition(left, top);
    m_title.setPosition(left + 20.f, top + 16.f);
    m_counter.setPosition(left + kPanelWidth - 120.f, top + 20.f);
    m_body.setPosition(left + 20.f, top + 60.f);
    m_back.setCenter(sf::Vector2f(left + 62.f, top + kButtonOffsetY));
    m_skip.setCenter(sf::Vector2f(left + 260.f, top + kButtonOffsetY));
    m_next.setCenter(sf::Vector2f(left + 440.f, top + kButtonOffsetY));

    if (m_hasHighlight)
    {
        m_outline.setPosition(m_highlight.left - kHighlightPad, m_highlight.top - kHighlightPad);
        m_outline.setSize(sf::Vector2f(m_highlight.width + 2.f * kHighlightPad,
            m_highlight.height + 2.f * kHighlightPad));

        sf::Vector2f from(left + kPanelWidth / 2.f, top + kPanelHeight / 2.f);
        sf::Vector2f to(m_highlight.left + m_highlight.width / 2.f,
            m_highlight.top + m_highlight.height / 2.f);
        m_arrow[0] = sf::Vertex(from, Theme::Current);
        m_arrow[1] = sf::Vertex(to, Theme::Current);
        m_dot.setPosition(to);
    }
}