#pragma once

class AnimationController
{
public:
    AnimationController();
    void setCallbacks(void (*stepCallback)(void*), void* context);
    void run();
    void pause();
    void togglePause();
    void stepOne();
    void update(float dt);
    bool playing() const;

private:
    void (*m_stepCallback)(void*);
    void* m_context;
    float m_elapsed;
    float m_stepDuration;
    bool m_playing;
};
