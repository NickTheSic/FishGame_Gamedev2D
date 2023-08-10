#pragma once

#include <GameDev2D.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "Fish/Fish.h"
#include "Fish/PlayerFish.h"

namespace GameDev2D
{
    class Fish;
	class PlayerFish;

	struct SaveDataInfo
	{
	public:
		double Time;
		int Fish;
	};

    class HUD
    {
    public:
        HUD(Fish* playerFish = nullptr);
        ~HUD();

        void Update(double delta);
        void Draw();

        void Reset();

        string FormatTimer(double time);
        string FormatEatFish(int fish);

        void Save();
        void Load();

    private:

		bool CheckHigh(double newHigh, double oldHigh);
		bool CheckHigh(int newHigh, int oldHigh);

        double m_CurrentTime;
        //double m_HighscoreTime;

        int m_CurrentFish;
        //int m_HighscoreFish;

		SaveDataInfo m_Highscores;

		bool m_CanSaveNewScore;

		PlayerFish* m_PlayerFish;

        SpriteFont * sf_CurrentTime;
        SpriteFont * sf_HighscoreTime;
                     
        SpriteFont * sf_CurrentFishEaten;
        SpriteFont * sf_HighFishEaten;

        SpriteFont* sf_GameOver;
    };
}