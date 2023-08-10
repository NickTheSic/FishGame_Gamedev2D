#pragma once

#include <GameDev2D.h>
#include "Constants.h"
#include "Fish/Fish.h"
#include "Fish/FishAI.h"
#include "Fish/PlayerFish.h"
#include "HUD.h"
#include "Timer.h"

namespace GameDev2D
{
	//Class definition
    class Game : public TimerCallback
    {
    public:
        Game();  //Constructor
        ~Game(); //Destructor

        //Write game logic in the Update method
        void Update(double delta);

        //Render game objects in the Draw method
        void Draw();

        //Resets the Game
        void Reset();

        //Input methods
        void HandleLeftMouseClick(float mouseX, float mouseY);
        void HandleRightMouseClick(float mouseX, float mouseY);
        void HandleMouseMove(float mouseX, float mouseY, float previousX, float previousY);
        void HandleKeyPress(Keyboard::Key key);
        void HandleKeyReleased(Keyboard::Key key);

        void TimerIsDone(Timer* timer);
        void TimerDidLoop(Timer* timer);

    private:
        //Member variables GO HERE 
        PlayerFish * m_PlayerFish;

        vector<Fish*> m_Fishes;

        void SpawnFish();

        HUD * h_HUD;

        Sprite * s_Background;

        Audio* m_BGM;

        Timer t_SpawnFishTimer;

	};
}
