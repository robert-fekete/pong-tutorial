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

void VisibleGameObject::SetPosition(float x, float y)
{
	if(_isLoaded)
	{
		_sprite.setPosition(x,y);
	}
}