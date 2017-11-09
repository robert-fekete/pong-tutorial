#ifndef GAME_OBJECT_MANAGER_H
#define GAME_OBJECT_MANAGER_H

#include "VisibleGameObject.h"
#include <string>

class GameObjectManager
{
public:
    GameObjectManager();
    ~GameObjectManager();

    void Add(std::string name, VisibleGameObject* gameObject);
    void Remove(std::string name);
    int GetObjectCount() const;
    VisibleGameObject* Get(std::string name) const;

    void DrawAll(sf::RenderWindow& renderWindow);
    void UpdateAll();

private:
    std::map<std::string, VisibleGameObject*> _gameObjects;

    struct GameObjectDeallocator
    {
        void operator()(const std::pair<std::string, VisibleGameObject*> & p) const
        {
            delete p.second;
        }
    };
};

#endif