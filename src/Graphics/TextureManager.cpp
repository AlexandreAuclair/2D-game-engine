#include "TextureManager.h"
#include "../Core/Engine.h"
#include "../Camera/Camera.h"
#include "../ExternalLib/TinyXML/tinyxml.h"

TextureManager* TextureManager::s_Instance = nullptr;

bool TextureManager::Load(std::string id, std::string filename)
{
    // on load une image puis on le transfert en surface
    // IMG_Load prend un char* donc transfert le string en c_string
    SDL_Surface* surface = IMG_Load(filename.c_str());
    //est-ce que le fichier existe?
    if(surface == nullptr)
    {
        SDL_Log("Failed to load texture: %s, %s", filename.c_str(), SDL_GetError());
        return false;
    }

    // tout est correct donc on cree une texture
    SDL_Texture* texture = SDL_CreateTextureFromSurface(Engine::GetInstance()->GetRenderer(), surface);
    if(texture == nullptr)
    {
        SDL_Log("Failed to create texture from surface: %s", SDL_GetError());
        return false;
    }

    //range la texture dans le map avec son id
    m_TextureMap[id] = texture;

    //La texture est creer et "Loader"
    return true;
}

void TextureManager::Draw(std::string id, int x, int y, int width, int height, float scaleX, float scaleY, float scrollRatio, SDL_RendererFlip flip)
{
    // je veux un rect qui va prendre l'image en entier partant de l'image source x=0 et y=0 jusqu'à la largeur et hauteur voulu
    SDL_Rect srcRect = {0, 0, width, height};
    // on a besoin de la camera pour savoir ou dessiner un rectangle selon la position de la camera
    Vector2D cam = Camera::GetInstance()->GetPosition() * scrollRatio;
    // je veux un rect qui va être dans l'affichage et qui sera à la position x et y
    SDL_Rect dstRect = {x - (int)cam.X, y - (int)cam.Y, (int)(width*scaleX), (int)(height*scaleY)};
    // on va chercher la texture dans le map on prend le rectangle source on l'envoi au rectangle destionation
    // et on utilise le flip pour ne pas voir le screen quand il dessine.
    SDL_RenderCopyEx(Engine::GetInstance()->GetRenderer(), m_TextureMap[id], &srcRect, &dstRect, 0, nullptr, flip);
}

void TextureManager::DrawFrame(std::string id, int x, int y, int width, int height, int row, int frame, float scaleX, float scaleY, SDL_RendererFlip flip)
{
    // je veux un rect qui va prendre une partie de l'image en partant de l'image source x=w*f et y=h*r jusqu'à la largeur et hauteur voulu
    SDL_Rect srcRect = {width*frame, height*row, width, height};
    // on a besoin de la camera pour savoir ou dessiner un rectangle selon la position de la camera
    Vector2D cam = Camera::GetInstance()->GetPosition();
    // je veux un rect qui va être dans l'affichage et qui sera à la position x et y
    SDL_Rect dstRect = {x - (int)cam.X, y - (int)cam.Y, (int)(width*scaleX), (int)(height*scaleY)};
    // on va chercher la texture dans le map on prend le rectangle source on l'envoi au rectangle destionation
    // et on utilise le flip pour ne pas voir le screen quand il dessine.
    SDL_RenderCopyEx(Engine::GetInstance()->GetRenderer(), m_TextureMap[id], &srcRect, &dstRect, 0, nullptr, flip);
}

void TextureManager::DrawTile(std::string tilesetID, int tileSize, int x, int y, int row, int col, float scaleX, float scaleY, SDL_RendererFlip flip)
{
    // je veux un rect qui va prendre une partie de l'image en partant de l'image source x=w*f et y=h*r jusqu'à la largeur et hauteur voulu
    SDL_Rect srcRect = {tileSize*col, tileSize*row, tileSize, tileSize};
    // on a besoin de la camera pour savoir ou dessiner un rectangle selon la position de la camera
    Vector2D cam = Camera::GetInstance()->GetPosition();
    // je veux un rect qui va être dans l'affichage et qui sera à la position x et y
    SDL_Rect dstRect = {((int)(x*scaleX) - (int)(cam.X)), ((int)(y*scaleY) - (int)(cam.Y)), (int)(tileSize*scaleX), (int)(tileSize*scaleY)};
    // on va chercher la texture dans le map on prend le rectangle source on l'envoi au rectangle destionation
    // et on utilise le flip pour ne pas voir le screen quand il dessine.
    SDL_RenderCopyEx(Engine::GetInstance()->GetRenderer(), m_TextureMap[tilesetID], &srcRect, &dstRect, 0, 0, flip);
}

void TextureManager::QueryTexture(std::string id, int* width, int* height)
{
    SDL_QueryTexture(m_TextureMap[id], NULL, NULL, width, height);
}

bool TextureManager::ParseTextures(std::string source)
{
    // ouvre le fichier xml
    TiXmlDocument xml;
    xml.LoadFile(source);
    if(xml.Error())
    {
        //le fichier est pas la
        std::cout << "Failed to load: " << source << std::endl;
        return false;
    }

    // la racine de l'element du fichier
    TiXmlElement* root = xml.RootElement();
    for(TiXmlElement* e = root->FirstChildElement(); e!=nullptr; e=e->NextSiblingElement())
    {
        // pour chaque objet dans la racine(texture) on va prendre le id et la source pour loader les images
        if(e->Value() == std::string("texture"))
        {
            std::string id = e->Attribute("id");
            std::string src = e->Attribute("source");
            Load(id, src);
        }
    }

    return true;
}

void TextureManager::Drop(std::string id)
{
    // on detruit la texture
    SDL_DestroyTexture(m_TextureMap[id]);
    // puis on efface l'emplacement qui est devenu nullptr dans le map
    m_TextureMap.erase(id);
}

void TextureManager::Clean()
{
    // on passe a travers chaque iteration du map et on detruis la texture
    std::map<std::string, SDL_Texture*>::iterator it;
    for(it = m_TextureMap.begin(); it != m_TextureMap.end(); it++)
        SDL_DestroyTexture(it->second);

    m_TextureMap.clear(); // puis on efface tout les id qu'on gardait
}


void TextureManager::DrawRect(int x, int y, int width, int height, float scaleX, float scaleY, uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha)
{
    // on a besoin de la camera pour savoir ou dessiner un rectangle selon la position de la camera
    Vector2D cam = Camera::GetInstance()->GetPosition();
    // je veux un rect qui va être dans l'affichage et qui sera à la position x et y
    SDL_Rect dstRect = {x - (int)cam.X, y - (int)cam.Y, (int)(width*scaleX), (int)(height*scaleY)};
    // change la couleur du rectangle pour dessiner de la couleur qu'on veut
    SDL_SetRenderDrawColor(Engine::GetInstance()->GetRenderer(), red, green, blue, alpha );
    // on va chercher la texture dans le map on prend le rectangle source on l'envoi au rectangle destionation
    // et on utilise le flip pour ne pas voir le screen quand il dessine.
    SDL_RenderFillRect(Engine::GetInstance()->GetRenderer(), &dstRect);
}

void TextureManager::CreateTextureFromSurface(std::string id, SDL_Surface *surface)
{
    SDL_Texture* tex = SDL_CreateTextureFromSurface(Engine::GetInstance()->GetRenderer(), surface);
    if(!tex)
    {
        std::cerr << "erreur lors la création de texture" << std::endl;
    }
    m_TextureMap.insert({id, tex});
}
