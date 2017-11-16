#include "Game.h"
#include "SplashScreen.h"
#include "MainMenu.h"
#include "PlayerPaddle.h"
#include "GameBall.h"
#include "SFMLSoundProvider.h"
#include "ServiceLocator.h"
#include "AIPaddle.h"

void Game::Start(void)
{
  if(_gameState != Uninitialized)
    return;
  
  _mainWindow.create(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32),"Pang!");

  SFMLSoundProvider soundProvider;
  ServiceLocator::RegisterServiceLocator(&soundProvider);
  ServiceLocator::GetAudio()->PlaySong("audio/Soundtrack.ogg", true);

  PlayerPaddle *player1 = new PlayerPaddle();
  player1->SetPosition((1024 / 2) - 45, 700);
  _gameObjectManager.Add("Paddle1", player1);

  AIPaddle *player2 = new AIPaddle();
  player2->SetPosition((SCREEN_WIDTH / 2), 40);
  _gameObjectManager.Add("Paddle2", player2);

  GameBall *ball = new GameBall();
  ball->SetPosition((SCREEN_WIDTH / 2), (SCREEN_HEIGHT / 2) - 15);
  _gameObjectManager.Add("Ball", ball);
    
  _gameState = Game::ShowingSplash;

  while(!IsExiting())
  {
    GameLoop();
  }

  _mainWindow.close();
}

sf::RenderWindow& Game::GetWindow()
{
    return _mainWindow;
}

float Game::GetElapsedTime() 
{
    auto delta = _clock.restart();
    return delta.asSeconds();
}

GameObjectManager* Game::GetGameObjectManager() 
{
    return &_gameObjectManager;
}

bool Game::IsExiting()
{
    if (_gameState == Game::Exiting)
        return true;
    else
        return false;
}

void Game::GameLoop()
{
    sf::Event currentEvent;
    _mainWindow.pollEvent(currentEvent);

    switch(_gameState)
    {
    case Game::ShowingMenu:
        {
        ShowMenu();
        break;
        }
    case Game::ShowingSplash:
        {
        ShowSplashScreen();
        break;
        }
    case Game::Playing:
        {
        _mainWindow.clear(sf::Color(sf::Color(0, 0, 0)));

        _gameObjectManager.UpdateAll();
        _gameObjectManager.DrawAll(_mainWindow);
        _mainWindow.display();
        
        
        if (currentEvent.type == sf::Event::Closed) 
        {
            _gameState = Game::Exiting;
        }

        if(currentEvent.type == sf::Event::KeyPressed)
        {
            if (currentEvent.key.code == sf::Keyboard::Escape)
            {
                ShowMenu();
            }
        }
        break;
        }
    }
}

void Game::ShowSplashScreen()
{
  SplashScreen splashScreen;
  splashScreen.Show(_mainWindow);
  _gameState = Game::ShowingMenu;
}

void Game::ShowMenu()
{
  MainMenu mainMenu;
  MainMenu::MenuResult result = mainMenu.Show(_mainWindow);
  switch(result)
  {
    case MainMenu::Exit:
      _gameState = Game::Exiting;
      break;
    case MainMenu::Play:
      _gameState = Game::Playing;
      break;
  }
}


Game::GameState Game::_gameState = Uninitialized;
sf::RenderWindow Game::_mainWindow;
GameObjectManager Game::_gameObjectManager;
sf::Clock Game::_clock;