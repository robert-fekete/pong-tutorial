#include "AIPaddle.h"
#include "Game.h"
#include "GameBall.h"

AIPaddle::AIPaddle() :
    _velocity(0),
    _maxVelocity(600.0f)
{
    Load("images/paddle.png");

    GetSprite().setPosition(GetSprite().getLocalBounds().width / 2, GetSprite().getLocalBounds().height / 2);
}


AIPaddle::~AIPaddle()
{
}

void AIPaddle::Draw(sf::RenderWindow & rw)
{
    VisibleGameObject::Draw(rw);
}

float AIPaddle::GetVelocity() const
{
    return _velocity;
}

void AIPaddle::Update(float elapsedTime)
{
    auto gameObjectManager = Game::GetGameObjectManager();
	const GameBall* gameBall = static_cast<GameBall*>(gameObjectManager->Get("Ball"));
	sf::Vector2f ballPosition = gameBall->GetPosition();

	if(GetPosition().x -20 < ballPosition.x)
		_velocity += 15.0f;
	else if(GetPosition().x +20 > ballPosition.x)
		_velocity -= 10.0f;
	else
		_velocity = 0.0f;


	if(_velocity > _maxVelocity)
		_velocity = _maxVelocity;

	if(_velocity < -_maxVelocity)
		_velocity = -_maxVelocity;


    sf::Vector2f pos = this->GetPosition();
    auto bounds = GetSprite().getLocalBounds();
    if ((pos.x  < 0 && _velocity <0)
        || (pos.x >(Game::SCREEN_WIDTH - bounds.width) && _velocity > 0))
    {
        _velocity = -_velocity; // Bounce by current velocity in opposite direction
    }

    GetSprite().move(_velocity * elapsedTime, 0);
}