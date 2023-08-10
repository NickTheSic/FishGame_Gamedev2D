#include "Game.h"


namespace GameDev2D
{
    Game::Game() :
        t_SpawnFishTimer{ FISH_TIMER, this }
	{
        //Load assets here
        LoadAudio("Chomp");
        LoadTexture("Background");
        LoadTexture("Fish");
        LoadFont("SF_Arch_Rival_32");
        LoadFont("SF_Arch_Rival_120");
        LoadAudio("BGM");

        s_Background = new Sprite("Background");

        m_BGM = new Audio("BGM");
        m_BGM->SetDoesLoop(true);
        m_BGM->Play();

        t_SpawnFishTimer.SetDoesRepeat(true);
        t_SpawnFishTimer.Start();

		m_PlayerFish = new PlayerFish();
		m_Fishes.push_back(m_PlayerFish);

		h_HUD = new HUD(m_PlayerFish);

        for (unsigned int i = 0; i < STARTING_FISHES; i++)
        {
            SpawnFish();
        }

	}

	Game::~Game()
	{

        SafeDelete(s_Background);
        SafeDelete(h_HUD);
        SafeDelete(m_BGM);

        for (unsigned int i = 0; i < m_Fishes.size(); i++)
        {
            SafeDelete(m_Fishes.at(i));
        }
        m_Fishes.clear();

        //Unload Assets here
        UnloadAudio("Chomp");
        UnloadAudio("BGM");
        UnloadTexture("Background");
        UnloadTexture("Fish");
        UnloadFont("SF_Arch_Rival_32");
        UnloadFont("SF_Arch_Rival_120");
	}

	void Game::Update(double delta)
	{

        t_SpawnFishTimer.Update(delta);

		h_HUD->Update(delta);

        for (unsigned int i = 0; i < m_Fishes.size(); i++)
        {
            if (m_Fishes.at(i) != nullptr)
            m_Fishes.at(i)->Update(delta);
        }
	}

	void Game::Draw()
	{
        s_Background->Draw();
        
        for (unsigned int i = 0; i < m_Fishes.size(); i++)
        {
            if (m_Fishes.at(i) != nullptr)
            m_Fishes.at(i)->Draw();
        }

        h_HUD->Draw();
    }

	void Game::Reset()
	{
        for (unsigned int i = 0; i < m_Fishes.size(); i++)
        {
            if (m_Fishes.at(i) != m_PlayerFish)
            {
                SafeDelete(m_Fishes.at(i));
            }
            else
                m_Fishes.at(i)->Reset();
        }

        for (unsigned int i = 0; i < STARTING_FISHES; i++)
        {
            SpawnFish();
        }

		h_HUD->Reset();
	}

	void Game::HandleLeftMouseClick(float aMouseX, float aMouseY)
	{

	}

	void Game::HandleRightMouseClick(float aMouseX, float aMouseY)
	{

	}

	void Game::HandleMouseMove(float aMouseX, float aMouseY, float aPreviousX, float aPreviousY)
	{
		
	}

	void Game::HandleKeyPress(Keyboard::Key aKey)
	{
        if (aKey == Keyboard::R)
            Reset();

		m_PlayerFish->HandleKeyPress(aKey);
	}

	void Game::HandleKeyReleased(Keyboard::Key aKey)
	{
		m_PlayerFish->HandleKeyReleased(aKey);
	}
    void Game::TimerIsDone(Timer * timer)
    {
    }
    void Game::TimerDidLoop(Timer * timer)
    {
        if (m_Fishes.size() < MAX_FISHES)
            SpawnFish();
    }

    void Game::SpawnFish()
    {
        Fish* temp = new FishAI(m_PlayerFish);
        m_Fishes.insert(m_Fishes.begin(),temp); //So it draws the player over the other fish
    }
}