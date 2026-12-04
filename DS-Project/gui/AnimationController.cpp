#include "AnimationController.h"

AnimationController::AnimationController()
    : m_stepCallback(nullptr), m_context(nullptr), m_elapsed(0.f),
      m_stepDuration(0.65f), m_playing(false)
{
}

void AnimationController::setCallbacks(void (*stepCallback)(void*), void* context)
{
    m_stepCallback = stepCallback;
    m_context = context;
}

void AnimationController::run()
{
    m_playing = true;
}

void AnimationController::pause()
{
    m_playing = false;
}

void AnimationController::togglePause()
{
    m_playing = !m_playing;
}

void AnimationController::stepOne()
{
    if (m_stepCallback != nullptr)
    {
        m_stepCallback(m_context);
    }
}

void AnimationController::update(float dt)
{
    if (!m_playing || m_stepCallback == nullptr)
    {
        return;
    }
    m_elapsed += dt;
    if (m_elapsed >= m_stepDuration)
    {
        m_elapsed -= m_stepDuration;
        m_stepCallback(m_context);
    }
}

bool AnimationController::playing() const
{
    return m_playing;
}
