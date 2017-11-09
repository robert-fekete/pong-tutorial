#include "VisibleGameObject.h"


VisibleGameObject::VisibleGameObject()
	: _isLoaded(true)
{
}


VisibleGameObject::~VisibleGameObject()
{
}

void VisibleGameObject::Load(std::string filename)
{
	if(_texture.loadFromFile(filename))
	{
        _filename = filename;
        _sprite.setTexture(_texture);
        _isLoaded = true;
	}
	else
	{
        _filename = "";
        _isLoaded = false;
	}
}

void VisibleGameObject::Draw(sf::RenderWindow & renderWindow)
{
	if(_isLoaded)
	{
		renderWindow.draw(_sprite);
	}
}

void VisibleGameObject::Update(float elapsedTime)
{
}

void VisibleGameObject::SetPosition(float x, float y)
{
	if(_isLoaded)
	{
		_sprite.setPosition(x,y);
	}
}

sf::Vector2f VisibleGameObject::GetPosition() const
{
    if (_isLoaded)
    {
        return _sprite.getPosition();
    }
    return sf::Vector2f();
}


sf::Sprite& VisibleGameObject::GetSprite()
{
    return _sprite;
}

float VisibleGameObject::GetHeight() const
{
    return _sprite.getLocalBounds().height;
}

float VisibleGameObject::GetWidth() const
{
    return _sprite.getLocalBounds().width;
}

sf::Rect<float> VisibleGameObject::GetBoundingRect() const
{
    return sf::Rect<float>(_sprite.getPosition().x, _sprite.getPosition().y, _sprite.getLocalBounds().width, _sprite.getLocalBounds().height);
}

bool VisibleGameObject::IsLoaded() const
{
    return _isLoaded;
}