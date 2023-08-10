#include "HUD.h"

namespace GameDev2D
{
    HUD::HUD(Fish* playerFish)
    {
        string font = "SF_Arch_Rival_32";

		Color hs = Color::MellowYellowColor();
		Color cs = Color::AntiqueWhiteColor();

		float leftScreen = 0.0f + HUD_BUFFER;
		float rightScreen = GetScreenWidth() - HUD_BUFFER;

		float topScreen = GetScreenHeight() - HUD_BUFFER;

        sf_CurrentTime = new SpriteFont(font);
		sf_CurrentTime->SetColor(cs);
		sf_CurrentTime->SetPositionX(leftScreen);
		sf_CurrentTime->SetPositionY(topScreen);
		sf_CurrentTime->SetOutline(1.0f);

        sf_HighscoreTime = new SpriteFont(font);
		sf_HighscoreTime->SetColor(hs);
		sf_HighscoreTime->SetPositionX(leftScreen);
		sf_HighscoreTime->SetPositionY(topScreen - HUD_BUFFER);
		sf_HighscoreTime->SetOutline(1.0f);

        sf_CurrentFishEaten = new SpriteFont(font);
		sf_CurrentFishEaten->SetColor(cs);
		sf_CurrentFishEaten->SetPositionX(rightScreen);
		sf_CurrentFishEaten->SetPositionY(topScreen);
		sf_CurrentFishEaten->SetOutline(1.0f);
		sf_CurrentFishEaten->SetAnchorX(1.0f);

		sf_HighFishEaten = new SpriteFont(font);
		sf_HighFishEaten->SetColor(hs);
		sf_HighFishEaten->SetPositionX(rightScreen);
		sf_HighFishEaten->SetPositionY(topScreen - HUD_BUFFER);
		sf_HighFishEaten->SetOutline(1.0f);
		sf_HighFishEaten->SetAnchorX(1.0f);

        sf_GameOver = new SpriteFont("SF_Arch_Rival_120");
        sf_GameOver->SetColor(Color::BarnRedColor());
        sf_GameOver->SetPosition(GetScreenWidth() * 0.5f , GetScreenHeight() * 0.5f);
        sf_GameOver->SetOutline(1.0f);
        sf_GameOver->SetAnchor(0.5f, 0.5f);
        sf_GameOver->SetText("Game Over");

		m_PlayerFish = (PlayerFish*)playerFish;

        m_CanSaveNewScore = false;

        Reset();
    }

    HUD::~HUD()
    {
		if (m_CanSaveNewScore)
			Save();

        SafeDelete(sf_GameOver);
        SafeDelete(sf_CurrentTime);
        SafeDelete(sf_HighscoreTime);
        SafeDelete(sf_CurrentFishEaten);
        SafeDelete(sf_HighFishEaten);
    }

    void HUD::Update(double delta)
    {

		m_CurrentTime += delta;
		m_CurrentFish = m_PlayerFish->GetEatenFish();

		if (CheckHigh(m_CurrentTime, m_Highscores.Time))
		{
			m_Highscores.Time = m_CurrentTime;
		}

		if (CheckHigh(m_CurrentFish, m_Highscores.Fish))
		{
			m_Highscores.Fish = m_CurrentFish;
		}

		if (CheckHigh(m_CurrentFish, m_Highscores.Fish)
			&& CheckHigh(m_CurrentTime, m_Highscores.Time))
		{
			m_CanSaveNewScore = true;
		}
		else
			m_CanSaveNewScore = false;

        sf_CurrentFishEaten->SetText(FormatEatFish(m_CurrentFish));
		sf_HighFishEaten->SetText(FormatEatFish(m_Highscores.Fish));

        sf_CurrentTime->SetText(FormatTimer(m_CurrentTime));
        sf_HighscoreTime->SetText(FormatTimer(m_Highscores.Time));
    }

    void HUD::Draw()
    {
        sf_CurrentTime->Draw();
        sf_HighscoreTime->Draw();
        sf_CurrentFishEaten->Draw();
		sf_HighFishEaten->Draw();

        if (!m_PlayerFish->GetActive())
            sf_GameOver->Draw();
    }

    void HUD::Reset()
    {
		if (m_CanSaveNewScore)
			Save();

		Load();
        m_CurrentTime = 0.0;
		m_CurrentFish = 0;
		m_CanSaveNewScore = false;
    }

    string HUD::FormatTimer(double time)
    {
        std::ostringstream outputTimeMinutes;
        outputTimeMinutes << std::fixed;
        outputTimeMinutes << std::setprecision(0);
        outputTimeMinutes << (int)time / 60;

        ostringstream outputTimeTensSeconds;
        outputTimeTensSeconds << fixed;
        outputTimeTensSeconds << setprecision(0);
        outputTimeTensSeconds << ((int)time / 10) % 6;

        ostringstream outputTimeSeconds;
        outputTimeSeconds << std::fixed;
        outputTimeSeconds << std::setprecision(0);
        outputTimeSeconds << (int)time % 10;

        ostringstream outputTenthOfSeconds;
        outputTenthOfSeconds << std::fixed;
        outputTenthOfSeconds << std::setprecision(0);
        outputTenthOfSeconds << (int)(time * 10) % 10;

        ostringstream outputHundredthSeconds;
        outputHundredthSeconds << std::fixed;
        outputHundredthSeconds << std::setprecision(0);
        outputHundredthSeconds << (int)(time * 100) % 10;

        string timeToDisplay = outputTimeMinutes.str();
        timeToDisplay.append(":");
        timeToDisplay.append(outputTimeTensSeconds.str());
        timeToDisplay.append(outputTimeSeconds.str());
        timeToDisplay.append(":");
        timeToDisplay.append(outputTenthOfSeconds.str());
        timeToDisplay.append(outputHundredthSeconds.str());

        return timeToDisplay;
    }

    string HUD::FormatEatFish(int fish)
    {
        string eatenFish = "Fish Eaten: ";
        eatenFish.append(to_string(fish));

        return eatenFish;
    }

    void HUD::Save()
    {
		std::ofstream outputStream;
		outputStream.open(HIGHSCORE_SAVE_DATA, std::ios::out | std::ios::binary);

		if (outputStream.is_open())
		{
			outputStream.write((const char*)&m_Highscores.Time, sizeof(m_Highscores.Time));
			outputStream.write((const char*)&m_Highscores.Fish, sizeof(m_Highscores.Fish));
			outputStream.close();
		}
    }

    void HUD::Load()
    {
		std::ifstream inputStream;
		inputStream.open(HIGHSCORE_SAVE_DATA, std::ios::in | std::ios::binary);
		if (inputStream.is_open())
		{
			inputStream.read((char*)(&m_Highscores.Time), sizeof(m_Highscores.Time));
			inputStream.read((char*)(&m_Highscores.Fish), sizeof(m_Highscores.Fish));
			inputStream.close();
		}
	}

	bool HUD::CheckHigh(double newHigh, double oldHigh)
	{
		return (newHigh >= oldHigh);
	}

	bool HUD::CheckHigh(int newHigh, int oldHigh)
	{
		return (newHigh >= oldHigh);
	}

}
