#include "GameBall.h"
#include "Game.h"
#include "PlayerPaddle.h"
#include "ServiceLocator.h"
#include <random>

GameBall::GameBall() :
    _velocity(500.0f),
    _initial_velocity(_velocity),
    _elapsedTimeSinceStart(0.0f),
    _runYet(false)
{
    Load("images/ball.png");

    GetSprite().setOrigin(0, 0);

    srand(std::clock());
    _angle = (float)(rand() % 360);
}


GameBall::~GameBall()
{
}


// refactor collision detection
// make it possible to hit the ball with the side of the paddle
void GameBall::Update(float elapsedTime)
{
    if (_runYet == false)
        _runYet = true;
    else
    {
        _elapsedTimeSinceStart += elapsedTime;

        // Delay game from starting until 3 seconds have passed
        if (_elapsedTimeSinceStart < 3.0f)
            return;

        float moveAmount = _velocity  * elapsedTime;


        float moveByX = LinearVelocityX(_angle) * moveAmount;
        float moveByY = LinearVelocityY(_angle) * moveAmount;


        //collide with the left side of the screen
        if (GetPosition().x + moveByX <= 0
            || GetPosition().x + GetWidth() + moveByX >= Game::SCREEN_WIDTH)
        {
            //Ricochet!
            _angle = 360.0f - _angle;
            if (_angle > 260.0f && _angle < 280.0f) _angle += 20.0f;
            if (_angle > 80.0f && _angle < 100.0f) _angle += 20.0f;
            moveByX = -moveByX;
        }


        auto gameObjectManager = Game::GetGameObjectManager();
        PlayerPaddle* player1 =
            dynamic_cast<PlayerPaddle*>(gameObjectManager->Get("Paddle1"));
        if (player1 != NULL)
        {
            sf::Rect<float> p1BB = player1->GetBoundingRect();

            if (p1BB.intersects(GetBoundingRect()))
            {
                _angle = 360.0f - (_angle - 180.0f);
                if (_angle > 360.0f) _angle -= 360.0f;



                moveByY = -moveByY;

                auto boundingBox = GetBoundingRect();
                // Make sure ball isn't inside paddle
                if (boundingBox.top + boundingBox.height > player1->GetBoundingRect().top)
                {
                    SetPosition(GetPosition().x, player1->GetBoundingRect().top - GetBoundingRect().height - 1);
                }

                // Now add "English" based on the players velocity.  
                float playerVelocity = player1->GetVelocity();

                if (playerVelocity < 0)
                {
                    // moving left
                    _angle -= 20.0f;
                    if (_angle < 0) _angle = 360.0f - _angle;
                }
                else if (playerVelocity > 0)
                {
                    _angle += 20.0f;
                    if (_angle > 360.0f) _angle = _angle - 360.0f;
                }

                ServiceLocator::GetAudio()->PlaySound("audio/kaboom.wav");
                _velocity += 5.0f;
            }

            if (GetPosition().y <= 0)
            {
                _angle = 180 - _angle;
                moveByY = -moveByY;
            }



            if (GetPosition().y + GetHeight() + moveByY >= Game::SCREEN_HEIGHT)
            {
                // move to middle of the screen for now and randomize angle
                GetSprite().setPosition(Game::SCREEN_WIDTH / 2, Game::SCREEN_HEIGHT / 2);
                _angle = (float)(rand() % 360);
                _velocity = _initial_velocity;
                _elapsedTimeSinceStart = 0.0f;
            }

            GetSprite().move(moveByX, moveByY);
        }
    }
}

float GameBall::LinearVelocityX(float angle)
{
    angle -= 90;
    if (angle < 0) angle = 360 + angle;
    return (float)std::cos(angle * (3.1415926 / 180.0f));
}

float GameBall::LinearVelocityY(float angle)
{
    angle -= 90;
    if (angle < 0) angle = 360 + angle;
    return (float)std::sin(angle * (3.1415926 / 180.0f));
}



