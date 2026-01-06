#include "include/game.hpp"


Game::Game(int W, int H) : windowWidth(W), windowHeight(H) {
    assertSDL(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) == 0, "Fail to initilize SDL");
    assertIMG(IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) != 0, "Fail to initialize SDL Image");
    assertMix(Mix_Init(MIX_INIT_MP3 | MIX_INIT_OGG) != 0, "Fail to intialize mixer");
    assertTTF(TTF_Init() == 0, "Fail to initialize SDL TTF");

    assertMix(!Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 8, 2048), "Fail to open audio device");

    FrameRenderer = new class FrameRenderer("JPP-Engine", windowWidth, windowHeight, 60);
    collisionHandler = new class CollisionHandler();
    eventHandler = new class EventHandler();

    setup();
}

Game::~Game() {
    delete collisionHandler;
    delete FrameRenderer;
    delete eventHandler;

    for (auto entity : entitesBuffer) {
        delete entity;
    }
    freeAllFonts();
    freeAllSounds();
    freeAllTextures();

    Mix_CloseAudio();

    TTF_Quit();
    Mix_Quit();
    IMG_Quit();
    SDL_Quit();
}

void Game::setup() {
    Player *e = new Player(50,50, Vec2(475,500), NULL);
    e->ptr_entities = &entitesBuffer;
    entitesBuffer.push_back(e);
    eventHandler->bindListener(*e, {LISTEN_ON_KEY_PRESSED, LISTEN_ON_KEY_DOWN});

    entitesBuffer.push_back(new Enemy(Vec2(200,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(300,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(400,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(500,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(600,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(700,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(800,100), 100, 200));
    entitesBuffer.push_back(new Enemy(Vec2(900,100), 100, 200));
}

/* -------------------------- Game Loops ------------------------------------*/

void Game::loopNormal() {
    while (!eventHandler->EVENT_Quit) {

        Uint32 frameStart = SDL_GetTicks();

        eventHandler->checkEvents();
        collisionHandler->checkCollisions(entitesBuffer, windowWidth, windowHeight);

        for (auto it = entitesBuffer.begin(); it != entitesBuffer.end();) {
            bool alive = (*it)->update();
            if (!alive) {
                it = entitesBuffer.erase(it);
                std::cout << "entity removed\n";
            }
            else {
                it++;
            }
        }

        FrameRenderer->clear(SDL_COLOR_WHITE);
        for (auto entity : entitesBuffer) {
            if (entity->texture) {
                FrameRenderer->drawTexture(*entity);
            } else {
                FrameRenderer->drawRectangle(*entity);
            }
        }
        
        FrameRenderer->present();
        FrameRenderer->frameDelay(frameStart);
    }
}

// its not checking collisions
void Game::loopAccelerated() {
    while (!eventHandler->EVENT_Quit) {
        
        Uint32 frameStart = SDL_GetTicks();

        eventHandler->checkEvents();

        FrameRenderer->clear(SDL_COLOR_WHITE); //could make some changes
        
        for (auto entity : entitesBuffer) {
            entity->update();
            if (entity->texture) {
                FrameRenderer->drawTexture(*entity);
            } else {
                FrameRenderer->drawRectangle(*entity);
            }

        }
        
        FrameRenderer->present();
        FrameRenderer->frameDelay(frameStart);
    }
}

/* -------------------------- Resource Management ---------------------------*/

void Game::loadSound(const char* filePath, std::string soundKey) {
    if (soundBuffer.find(soundKey) != soundBuffer.end()) {
        std::cerr << "channel " << soundKey << " already in use\n";
        return;
    }
    std::string errorMsg = "Fail to load sound: ";
    errorMsg += filePath;

    Mix_Chunk* sound = Mix_LoadWAV(filePath);
    assertMix(sound, errorMsg.c_str());
    soundBuffer[soundKey] = sound;
}


void Game::loadImage(const char* imagePath, std::string textureKey) {
    SDL_Surface *surface = IMG_Load(imagePath);
    assertIMG(surface, "error loading image");
    
    SDL_Texture *texture = FrameRenderer->createTexture(surface);
    texturesBuffer[textureKey] = texture;
    
    SDL_FreeSurface(surface);
}

void Game::loadFont(const char* fontPath, int fontSize, std::string fontKey) {
    TTF_Font *font = TTF_OpenFont(fontPath, fontSize);
    assertTTF(font, "error loading font");
    fontsBuffer[fontKey] = font;
}

void Game::formatText(const char* text, std::string fontKey, SDL_Color fg, SDL_Color bg, std::string format, std::string textureKey) {
    SDL_Surface *surface;
    if (format == "solid") {
        surface = TTF_RenderText_Solid(fontsBuffer[fontKey], text, fg);
    } else if (format == "shaded") {
        surface = TTF_RenderText_Shaded(fontsBuffer[fontKey], text, fg, bg);
    } else if (format == "blended") {
        surface = TTF_RenderText_Blended(fontsBuffer[fontKey], text, fg);
    } else {
        assertTTF(false, "invalid text format");
    }
    assertTTF(surface, "error creating text surface");

    SDL_Texture *texture = FrameRenderer->createTexture(surface);
    texturesBuffer[textureKey] = texture;

    SDL_FreeSurface(surface);
}

/* -------------------------- Free Resources ---------------------------*/

void Game::freeSound(std::string soundKey) {
    if (soundBuffer.find(soundKey) == soundBuffer.end()) {
        std::cerr << "key " << soundKey << " : not found\n";
        return;
    }
    Mix_FreeChunk(soundBuffer[soundKey]);
}

void Game::freeSound(std::vector<std::string> soundKeys) {
    for (auto c : soundKeys) {
        freeSound(c);
    }
}

void Game::freeFont(std::string fontKey) {
    TTF_CloseFont(fontsBuffer[fontKey]);
    fontsBuffer.erase(fontKey);
}

void Game::freeTexture(std::string textureKey) {
    SDL_DestroyTexture(texturesBuffer[textureKey]);
    texturesBuffer.erase(textureKey);
}

void Game::freeAllSounds() {
    for (auto it = soundBuffer.begin(); it != soundBuffer.end(); it++) {
        Mix_FreeChunk(it->second);
    }
    soundBuffer.clear();
}

void Game::freeAllFonts() {
    for (auto it = fontsBuffer.begin(); it != fontsBuffer.end(); it++) {
        TTF_CloseFont(it->second);
    }
    fontsBuffer.clear();
}

void Game::freeAllTextures() {
    for (auto it = texturesBuffer.begin(); it != texturesBuffer.end(); it++) {
        SDL_DestroyTexture(it->second);
    }
    texturesBuffer.clear();
}

