#ifndef TIMER_H
#define TIMER_H

const int TARGET_FPS = 60;
const float TARGET_DELTATIME = 1.5f;

class Timer
{
public:
    inline static Timer* GetInstance() {
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new Timer(); 
    }
    void Tick();
    inline float GetDeltaTime() { return m_DeltaTime; }

private:
    Timer() {}
    static Timer* s_Instance;
    float m_DeltaTime, m_LastTime;
    
};

#endif // TIMER_H