#include "SoundFileCache.h"


SoundFileCache::SoundFileCache() {}

SoundFileCache::~SoundFileCache() 
{
	std::for_each(_sounds.begin(),_sounds.end(),Deallocator<sf::SoundBuffer*>());
	std::for_each(_music.begin(),_music.end(),Deallocator<sf::Music*>());
}


sf::Sound SoundFileCache::GetSound(std::string soundName) const
{
	auto itr = _sounds.find(soundName);
    sf::SoundBuffer* buffer;
	if(itr == _sounds.end())
	{
        buffer = new sf::SoundBuffer();
		if(!buffer->loadFromFile(soundName))
		{
			delete buffer;
			throw SoundNotFoundExeception(soundName + " was not found in call to SoundFileCache::GetSound");
		}
	
		_sounds.insert(std::make_pair(soundName, buffer));
	}
	else
	{
        buffer = itr->second;
	}

    sf::Sound sound;
    sound.setBuffer(*buffer);
    return sound;
}

sf::Music* SoundFileCache::GetSong(std::string soundName) const
{
	auto itr = _music.find(soundName);
    sf::Music *song;
	if(itr == _music.end())
	{
		song = new sf::Music();
		if(!song->openFromFile(soundName))
		{
			delete song;
			throw SoundNotFoundExeception(soundName + " was not found in call to SoundFileCache::GetSong");
		}
		_music.insert(std::make_pair(soundName, song));
		return song;
	}
	else
	{
        song = itr->second;
	}

    return song;
}


std::map<std::string, sf::SoundBuffer*> SoundFileCache::_sounds;
std::map<std::string, sf::Music*> SoundFileCache::_music;