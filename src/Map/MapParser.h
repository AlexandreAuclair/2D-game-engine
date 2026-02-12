#ifndef MAPPARSER_H
#define MAPPARSER_H

#include <map>
#include <string>
#include "GameMap.h"
#include "TileLayer.h"
#include "../ExternalLib/TinyXML/tinyxml.h"

class MapParser
{
public:
    
    inline static MapParser* GetInstance()
    { 
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new MapParser(); 
    }
    inline GameMap* GetMaps(std::string id) { return m_MapDictionary[id]; }

private:
    MapParser() {}
    // on veut parser des truc pour le dictionnaire
    bool Parse(std::string id, std::string source);
    // on veut parser les tileset
    Tileset ParseTileset(TiXmlElement* xmlTileset);
    // on veut parser les layer de la carte
    TileLayer* ParseTileLayer(TiXmlElement* xmlLayer, TilesetList tilesets, int tilesize, int rowcount, int colcount);
    
public:
    //test
    bool Load();
    //cleaner
    void Clean();
    

    static MapParser* s_Instance;
    std::map<std::string, GameMap*> m_MapDictionary;

};

#endif //MAPPARSER_H