#define VERSION 3

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <functional>
#include <ctime>

#if VERSION==3
    #include <optional>
#endif

using namespace sf;
using namespace std;

//........................CHARACTER..........................................

class Character: public Drawable, public Transformable {
private:
    Texture textures[4];
    int current;
    Clock animationClock;
    Texture jumpTexture;

public:
    float speed=4.f;
    Sprite sprite;
    bool isJump=false;
    float direct=1.f;
    float dy=0.f;
    const float gravity=0.5f;
    float jumpPower=-14.f;

    bool isMovingLeft=false;
    bool isMovingRight=false;

    //штуки для получения урона
    bool invuln=false;
    Clock invulnClock;
    Clock blinkClock;
    bool isBlink=false;

    //штуки для бонуса прыжка
    bool bonusEffect=false;
    Clock bonusClock;

    //штуки для бонуса скорости
    bool speedEffect=false;
    Clock speedClock;



    Character(int skinID = 1): sprite(textures[0]) {
            // Если выбран скин 1 (собака)
            if (skinID == 1) {
                textures[0].loadFromFile("sprites/characters/dog/run_1.png");
                textures[1].loadFromFile("sprites/characters/dog/run_2.png");
                textures[2].loadFromFile("sprites/characters/dog/run_3.png");
                textures[3].loadFromFile("sprites/characters/dog/run_4.png");
                jumpTexture.loadFromFile("sprites/characters/dog/jump.png");
            }

            else if (skinID == 2) {

                textures[0].loadFromFile("sprites/characters/panda/run_1.png");
                textures[1].loadFromFile("sprites/characters/panda/run_2.png");
                textures[2].loadFromFile("sprites/characters/panda/run_3.png");
                textures[3].loadFromFile("sprites/characters/panda/run_4.png");
                jumpTexture.loadFromFile("sprites/characters/panda/jump_2.png");
            }

            else if (skinID == 3) {
                jumpPower=-15.f;
                textures[0].loadFromFile("sprites/characters/fox/run_1.png");
                textures[1].loadFromFile("sprites/characters/fox/run_2.png");
                textures[2].loadFromFile("sprites/characters/fox/run_3.png");
                textures[3].loadFromFile("sprites/characters/fox/run_2.png");
                jumpTexture.loadFromFile("sprites/characters/fox/jump.png");
            }

            else if (skinID == 4) {

                textures[0].loadFromFile("sprites/characters/penguin/run_1.png");
                textures[1].loadFromFile("sprites/characters/penguin/run_2.png");
                textures[2].loadFromFile("sprites/characters/penguin/run_3.png");
                textures[3].loadFromFile("sprites/characters/penguin/run_2.png");
                jumpTexture.loadFromFile("sprites/characters/penguin/jump.png");
            }

            else if (skinID == 5) {
        textures[0].loadFromFile("sprites/characters/lion/run_1.png");
        textures[1].loadFromFile("sprites/characters/lion/run_2.png");
        textures[2].loadFromFile("sprites/characters/lion/run_3.png");
    textures[3].loadFromFile("sprites/characters/lion/run_3.png");
    jumpTexture.loadFromFile("sprites/characters/lion/jump.png");
            }


        current=0;
        sprite.setTexture(textures[current], true);
        sprite.setOrigin({textures[current].getSize().x/2.f, textures[current].getSize().y/2.f});
        sprite.setScale({0.4f, 0.4f});
    }

    void animation() {
        if (animationClock.getElapsedTime().asSeconds()>=0.20f) {
            current=(current+1)%4;
            sprite.setTexture(textures[current], true);
            animationClock.restart();
        }
    }

    void jump() {
        if (!isJump) {
            isJump=true;

            if (bonusEffect && bonusClock.getElapsedTime().asSeconds()<=5.f){
                dy=jumpPower-8.f;
            }
            else{
                dy=jumpPower;
                bonusEffect=false;
            }

            sprite.setTexture(jumpTexture, true);
            sprite.setScale({direct*0.4f, 0.4f});
        }
    }


    void activateBonus(){
        bonusEffect=true;
        bonusClock.restart();
    }

    void activateSpeedBonus(){
        speedEffect=true;
        speedClock.restart();
    }

    void movement(){
        float currentSpeed=speed;
        if (speedEffect){
            if (speedClock.getElapsedTime().asSeconds()<=8.f)
                currentSpeed=speed*2.f;
            else
                speedEffect=false;
        }
        if (isMovingLeft) {
            move({-currentSpeed, 0.f});
            direct=-1.f;
            sprite.setScale({-0.4f, 0.4f});
            if (!isJump) animation();
        }
        if (isMovingRight) {
            move({currentSpeed, 0.f});
            direct=1.f;
            sprite.setScale({0.4f, 0.4f});
            if (!isJump) animation();
        }
        dy+=gravity;
        move({0.f, dy});

        if (invuln){
            if (invulnClock.getElapsedTime().asSeconds()<=1.0f){
                if (blinkClock.getElapsedTime().asSeconds()>=0.1f){
                    isBlink=!isBlink;
                    if (isBlink) sprite.setColor(Color::White);
                    else sprite.setColor(Color(255, 255, 255, 70));
                    blinkClock.restart();
                }
            }
            else{
                invuln=false;
                isBlink=false;
                sprite.setColor(Color::White);
            }
        }
    }

    void getDamage(){
        if (!invuln){
            invuln=true;
            invulnClock.restart();
            blinkClock.restart();
            setPosition({getPosition().x-(direct*50.f), getPosition().y});
        }
    }

    void landing() {
        isJump=false;
        dy=0.f;
        sprite.setTexture(textures[current], true);
        sprite.setScale({direct*0.4f, 0.4f});
    }

    FloatRect getBounds() { return getTransform().transformRect(sprite.getGlobalBounds()); }
    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform();
        target.draw(sprite, states);
    }
};

// .........................PLATFORMS.......................

class Platform: public Drawable, public Transformable {
protected:
    Sprite sprite;
    Texture large, medium, small;
    string currentSize="large";

public:
    Platform(): sprite(large) {
        large.loadFromFile("sprites/platforms/plat_big.png");
        medium.loadFromFile("sprites/platforms/plat_medium.png");
        small.loadFromFile("sprites/platforms/plat_small.png");
        sprite.setTexture(large, true);
        sprite.setScale({0.6f, 0.6f});
    }

    void setTextures(const string& pathLarge, const string& pathMedium, const string& pathSmall){
        large.loadFromFile(pathLarge);
        medium.loadFromFile(pathMedium);
        small.loadFromFile(pathSmall);

        if (currentSize=="large"){
                sprite.setTexture(large, true);
                sprite.setScale({0.6f, 0.6f});
        }
        if (currentSize=="medium"){
                sprite.setTexture(medium, true);
                sprite.setScale({0.36f, 0.36f});
        }
        if (currentSize=="small"){
            sprite.setTexture(small, true);
            sprite.setScale({0.47f, 0.47f});
        }
    }

    void medium_plat() { currentSize="medium"; sprite.setTexture(medium, true); sprite.setScale({0.36f, 0.36f}); }
    void small_plat() { currentSize="small"; sprite.setTexture(small, true); sprite.setScale({0.47f, 0.47f}); }
    FloatRect getBounds() { return getTransform().transformRect(sprite.getGlobalBounds()); }
    virtual void movement(){}
    virtual Vector2f getSpeed(){ return {0.f, 0.f}; }
    virtual void onStepped() {}
    virtual bool isBroken() const { return false; }
    virtual void reset(){}

    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform(); target.draw(sprite, states);
    }
};

class MovingPlatform: public Platform{
private:
    float left, right, speed;
    int direction;
public:
    MovingPlatform(float startX, float startY, float l){
        setPosition({startX, startY});
        left=startX; right=startX+l; speed=2.f; direction=1;
    }
    Vector2f getSpeed() override{ return {speed*direction, 0.f}; }
    void movement() override{
        move({speed*direction, 0.f});
        if (getPosition().x>=right) direction=-1;
        if (getPosition().x<=left) direction=1;
    }
};

class FragilePlatform: public Platform {
private:
    Clock lifeTimer;
    bool broken = false, timerStarted = false;
    Vector2f basePos;
public:
    void setStartPos(Vector2f pos) { basePos = pos; setPosition(pos); }
    void reset() { broken = false; timerStarted = false; sprite.setColor(Color::White); setPosition(basePos); lifeTimer.restart(); }
    void onStepped() override {
        if (!timerStarted) { lifeTimer.restart(); timerStarted = true; basePos = getPosition(); }
    }
    void movement() override {
        if (timerStarted && !broken) {
            float time = lifeTimer.getElapsedTime().asSeconds();
            if (time > 2.0f) { broken = true; sprite.setColor(Color::Transparent); }
            else {
                setPosition({basePos.x + static_cast<float>(rand() % 5 - 2), basePos.y});
                int alpha = 255 - static_cast<int>((time / 2.0f) * 255.f);
                sprite.setColor(Color(255, 255, 255, (alpha < 0 ? 0 : alpha)));
            }
        }
    }
    bool isBroken() const override { return broken; }
};

//......................SPLIKES....................................

class Spike: public Drawable, public Transformable {
private:
    ConvexShape triangle;
public:
    Spike() {
        triangle.setPointCount(3);
        triangle.setPoint(0, {0.f, 0.f});
        triangle.setPoint(1, {15.f, -25.f});
        triangle.setPoint(2, {30.f, 0.f});
        triangle.setFillColor(Color(32, 58, 39));
        triangle.setOutlineColor(Color::White);
        triangle.setOutlineThickness(2.f);
    }
    FloatRect getBounds() const { return getTransform().transformRect(triangle.getGlobalBounds()); }
    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform(); target.draw(triangle, states);
    }
};

//.................HEALTHBAR............................

class Health: public Drawable, public Transformable{
private:
    Texture healthTex[4];
    Sprite sprite;
public:
    Health(): sprite(healthTex[0]){
        healthTex[0].loadFromFile("sprites/health/3.png");
        healthTex[1].loadFromFile("sprites/health/2.png");
        healthTex[2].loadFromFile("sprites/health/1.png");
        healthTex[3].loadFromFile("sprites/health/0.png");
        sprite.setTexture(healthTex[0], true);
        sprite.setPosition({20.f, 20.f});
        sprite.setScale({1.1f, 1.1f});
    }
    void updateHealth(int damageCount){
        if (damageCount>=0 && damageCount<4) sprite.setTexture(healthTex[damageCount], true);
    }
    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform(); target.draw(sprite, states);
    }
};

//..........................CHECKPOINT............................

class Checkpoint: public Drawable, public Transformable{
private:
    Texture textures[2];
    Sprite sprite;
    bool activated=false;
public:
#if VERSION==3
    Checkpoint(float x, float y): sprite(textures[0]){
#else
    Checkpoint(float x, float y){
#endif
        textures[0].loadFromFile("sprites/checkpoint_false.png");
        textures[1].loadFromFile("sprites/checkpoint_true.png");
        sprite.setTexture(textures[0], true);


        sprite.setTexture(textures[0], true);
        sprite.setScale({0.5f, 0.5f});
        setPosition({x, y});
    }


    bool activate(){
        if (!activated){
            activated=true;
            sprite.setTexture(textures[1], true);
            return true;
        }
        return false;
    }

    FloatRect getBounds(){
        return getTransform().transformRect(sprite.getGlobalBounds());}

    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform(); target.draw(sprite, states);
    }
};


//......................COIN...........................................

class Coin: public Drawable, public Transformable {
private:
    Sprite sprite;
    Texture textures[8];
    Clock animationClock;
    int current;

public:
    bool onScreen=true;

    Coin():sprite(textures[0]){
        textures[0].loadFromFile("sprites/Coins/coin_01.png");
        textures[1].loadFromFile("sprites/Coins/coin_02.png");
        textures[2].loadFromFile("sprites/Coins/coin_03.png");
        textures[3].loadFromFile("sprites/Coins/coin_04.png");
        textures[4].loadFromFile("sprites/Coins/coin_05.png");
        textures[5].loadFromFile("sprites/Coins/coin_06.png");
        textures[6].loadFromFile("sprites/Coins/coin_07.png");
        textures[7].loadFromFile("sprites/Coins/coin_08.png");
        current=0;
        sprite.setTexture(textures[0], true);

    }


    void animation(){
        if (animationClock.getElapsedTime().asSeconds()>=0.15f) {
            current=(current+1)%8;
            sprite.setTexture(textures[current], true);
            animationClock.restart();
        }
    }


    FloatRect getBounds() const {
        return getTransform().transformRect(sprite.getGlobalBounds());
    }


    void draw(RenderTarget& target, RenderStates states) const override {
        if (onScreen){
            states.transform *= getTransform();
            target.draw(sprite, states);
        }
    }
};



//......................BONUS...........................................

class JumpBonus: public Drawable, public Transformable{
private:
    Sprite sprite;
    Texture texture;

public:
    bool onScreen=true;

    JumpBonus(): sprite(texture){
        texture.loadFromFile("sprites/jump_bonus.png");
        sprite.setTexture(texture, true);
        sprite.setOrigin({texture.getSize().x/2.f, texture.getSize().y/2.f});
        sprite.setScale({0.3f, 0.3f});
    }

    FloatRect getBounds() const{
        return getTransform().transformRect(sprite.getGlobalBounds());
    }


    void draw(RenderTarget& target, RenderStates states) const override {
        if (onScreen) {
            states.transform *= getTransform();
            target.draw(sprite, states);
        }
    }
};



class SpeedBonus: public Drawable, public Transformable{
private:
    Sprite sprite;
    Texture texture;

public:
    bool onScreen=true;

    SpeedBonus(): sprite(texture){
        texture.loadFromFile("sprites/jump_bonus.png");
        sprite.setTexture(texture, true);
        sprite.setOrigin({texture.getSize().x/2.f, texture.getSize().y/2.f});
        sprite.setScale({0.3f, 0.3f});
    }

    FloatRect getBounds() const{
        return getTransform().transformRect(sprite.getGlobalBounds());
    }

    void draw(RenderTarget& target, RenderStates states) const override {
        if (onScreen) {
            states.transform *= getTransform();
            target.draw(sprite, states);
        }
    }
};





//..........................ENEMY....................................

class Enemy: public Drawable, public Transformable {
private:
    Texture textures[4];
    int current;
    Clock animationClock;
    float leftBound;
    float rightBound;
    float speed=1.5f;
    Sprite sprite;
    float direct=1.f;

public:
    Enemy(float start_x, float start_y, float distance): sprite(textures[0]){
        textures[0].loadFromFile("sprites/enemy/run_1.png");
        textures[1].loadFromFile("sprites/enemy/run_2.png");
        textures[2].loadFromFile("sprites/enemy/run_3.png");
        textures[3].loadFromFile("sprites/enemy/run_2.png");
        current=0;

        sprite.setTexture(textures[current], true);
        sprite.setOrigin({textures[current].getSize().x/2.f, textures[current].getSize().y/2.f});
        sprite.setScale({0.4f, 0.4f});

        setPosition({start_x, start_y});
        leftBound=start_x-distance/2.f;
        rightBound=start_x+distance/2.f;
    }


    void animation(){
        if (animationClock.getElapsedTime().asSeconds()>=0.20f){
            current=(current+1)%4;
            sprite.setTexture(textures[current], true);
            animationClock.restart();
        }
    }


    void movement(){
        move({speed*direct, 0.f});
        animation();
        if(getPosition().x>=rightBound && direct>0.f){
            direct=-1.f;
            sprite.setScale({-0.4f, 0.4f});
        }
        else if(getPosition().x<=leftBound && direct<0.f){
            direct=1.f;
            sprite.setScale({0.4f, 0.4f});
        }
    }


    FloatRect getBounds() const {
        return getTransform().transformRect(sprite.getGlobalBounds());
    }


    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform();
        target.draw(sprite, states);
    }
};




// ...................ÊÍÎÏÊÈ...........................
class Button : public Drawable, public Transformable {
public:
    RectangleShape rect;
    Text text;
    function<void()> action;

public:
#if VERSION==3
    Button(float x, float y, float w, float h, const string& label, Font& font, function<void()> action1): text(font){
#else
    Button(float x, float y, float w, float h, const string& label, Font& font, function<void()> action1) {
        text.setFont(font);
#endif
        action=action1;

        rect.setSize({w, h});
        rect.setFillColor(Color(80, 140, 80));
        setPosition({x, y});

        text.setString(label);
        text.setCharacterSize(30);
        text.setFillColor(Color::White);

#if VERSION==3
        FloatRect textRect = text.getLocalBounds();
        text.setOrigin({textRect.position.x + textRect.size.x / 2.f, textRect.position.y + textRect.size.y / 2.f});
#else
        FloatRect textRect=text.getLocalBounds();
        text.setOrigin({textRect.left + textRect.width / 2.f, textRect.top + textRect.height / 2.f});
#endif
        text.setPosition({w / 2.f, h / 2.f});
    }

    FloatRect getBounds(){
        return getTransform().transformRect(rect.getGlobalBounds());
    }

    void pressed(Vector2f mousePos){
        if(getBounds().contains(mousePos))
            action();
    }


    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform();
        target.draw(rect, states);
        target.draw(text, states);
    }
};


    class ImageButton : public Drawable, public Transformable {
    private:
        Texture normalTex;
        Texture hoverTex;
        Sprite sprite;
        function<void()> action;

    public:

#if VERSION==3
        ImageButton(const string& normalPath, float x, float y,float scale, function<void()> action1)
                : sprite(normalTex), action(action1)  {
#else
        ImageButton(const string& normalPath, float x, float y,float scale, function<void()> action1)
                : action(action1)  {
        sprite.setTexture(normalTex);
#endif

            normalTex.loadFromFile(normalPath);
            sprite.setTexture(normalTex, true);
            sprite.setOrigin({normalTex.getSize().x / 2.f,
                              normalTex.getSize().y / 2.f});
            sprite.setScale({scale, scale});
            setPosition({x, y});


        }


        FloatRect getBounds() {
            return getTransform().transformRect(sprite.getGlobalBounds());
        }

        void pressed(Vector2f mousePos) {
            if (getBounds().contains(mousePos)) action();
        }

        void draw(RenderTarget& target, RenderStates states) const override {
            states.transform *= getTransform();
            target.draw(sprite, states);
        }
    };

class Menu {
        private:
            // --- 1. Ссылки на переменные игры (чтобы менять их)
            int& unlockedLevel;
            int& totalCoins;
            int& extraLives;
            int& extraTime;
            int& selectedSkin;
            bool& hasPanda;
            bool& hasFox;
            bool& hasPenguin;
            bool& hasLion;

            // 2. Состояние меню
            int page;
            int selectedLevel;
            int previewSkin;
            int selectedBonus;

            // 3. Графика и тексты
            Texture menuBgTex;
            Sprite menuBg;
            Texture lockTex;
            Sprite lockSprite;
            Font menuFont;

        #if VERSION==3
            Text coinsText;
            Text potionsText;
            Text lifeText;
            Text timeText;
        #else
            Text coinsText;
            Text potionsText;
            Text lifeText;
            Text timeText;
        #endif

            //  4. Указатели на кнопки (создание их в конструкторе)
            ImageButton* startBtn;
            ImageButton* exitBtn;
            ImageButton* levelsBtn;
            ImageButton* shopBtn;
            ImageButton* wardrobeBtn;
            ImageButton* backBtn_play;
            ImageButton* level1Btn;
            ImageButton* level2Btn;
            ImageButton* level3Btn;
            ImageButton* level4Btn;
            ImageButton* level5Btn;
            ImageButton* backBtn_levels;
            ImageButton* bonusesBtn;
            ImageButton* skinsBtn;
            ImageButton* backBtn_shop;
            ImageButton* lifePotionBtn;
            ImageButton* timePotionBtn;
            Button* buyLifeBtn;
            Button* buyTimeBtn;
            ImageButton* backBtn_bonuses;
            ImageButton* leftArrowShop;
            ImageButton* rightArrowShop;
            Button* buySkinBtn;
            ImageButton* backBtn_skins;
            ImageButton* leftArrowBtn;
            ImageButton* rightArrowBtn;
            Button* equipBtn;
            ImageButton* backBtn_wardrobe;
public:
    // Конструктор
    Menu(int& _unlocked, int& _coins, int& _lives, int& _time, int& _skin, bool& _panda, bool& _fox, bool& _penguin, bool& _lion, int startPage)
        : unlockedLevel(_unlocked), totalCoins(_coins), extraLives(_lives), extraTime(_time),
          selectedSkin(_skin), hasPanda(_panda), hasFox(_fox), hasPenguin(_penguin), hasLion(_lion),
          page(startPage), selectedLevel(-1), previewSkin(1), selectedBonus(0),  menuBg(menuBgTex), lockSprite(lockTex)
#if VERSION==3
          , coinsText(menuFont), potionsText(menuFont), lifeText(menuFont), timeText(menuFont)
#endif
    {
        // Загрузка фона и замка
        menuBgTex.loadFromFile("sprites/back_math.jpg");
        menuBg.setTexture(menuBgTex, true);
        menuBg.setScale({1.15f, 1.12f});

        lockTex.loadFromFile("sprites/lock.png");
        lockSprite.setTexture(lockTex, true);
        lockSprite.setOrigin({lockTex.getSize().x / 2.f, lockTex.getSize().y / 2.f});
        lockSprite.setScale({0.22f, 0.22f});

        // Загрузка шрифта и текстов
#if VERSION==3
        menuFont.openFromFile("pix2_1.ttf");
#else
        menuFont.loadFromFile("pix2.ttf");
        coinsText.setFont(menuFont); potionsText.setFont(menuFont);
        lifeText.setFont(menuFont); timeText.setFont(menuFont);
#endif
        coinsText.setCharacterSize(50); coinsText.setFillColor(Color(40, 70, 40)); coinsText.setPosition({680.f, 40.f});
        potionsText.setCharacterSize(50); potionsText.setFillColor(Color(40, 70, 40)); potionsText.setPosition({650.f, 110.f});

        // 3. СОЗДАНИЕ КНОПОК (через new)
        // В лямбда-функциях используем [this], чтобы менять поля класса!
        
        startBtn = new ImageButton("sprites/buttons/play.png", 760.f, 350.f, 0.34f, [this](){ page = 1; });
        exitBtn = new ImageButton("sprites/buttons/exit2.png", 760.f, 520.f, 0.34f, [this](){ /* выход обработаем в цикле */ });
        
        levelsBtn = new ImageButton("sprites/buttons/levels.png", 580.f, 250.f, 0.32f, [this](){ page = 2; });
        shopBtn = new ImageButton("sprites/buttons/shop.png", 960.f, 250.f, 0.32f, [this](){ page = 3; });
        wardrobeBtn = new ImageButton("sprites/buttons/wardrobe.png", 755.f, 440.f, 0.55f, [this](){ page = 4; });
        backBtn_play = new ImageButton("sprites/buttons/back.png", 750.f, 650.f, 0.32f, [this](){ page = 0; });

        level1Btn = new ImageButton("sprites/buttons/level_1.png", 600.f, 200.f, 0.33f, [this](){ selectedLevel = 1; });
        level2Btn = new ImageButton("sprites/buttons/level_2.png", 970.f, 200.f, 0.33f, [this](){ if (unlockedLevel >= 2) selectedLevel = 2; });
        level3Btn = new ImageButton("sprites/buttons/level_3.png", 600.f, 380.f, 0.33f, [this](){ if (unlockedLevel >= 3) selectedLevel = 3; });
        level4Btn = new ImageButton("sprites/buttons/level_4.png", 970.f, 380.f, 0.33f, [this](){ if (unlockedLevel >= 4) selectedLevel = 4; });
        level5Btn = new ImageButton("sprites/buttons/level_5.png", 780.f, 530.f, 0.35f, [this](){ if (unlockedLevel >= 5) selectedLevel = 5; });
        backBtn_levels = new ImageButton("sprites/buttons/back.png", 780.f, 750.f, 0.31f, [this](){ page = 1; });

        bonusesBtn = new ImageButton("sprites/buttons/bonuses.png", 530.f, 400.f, 0.45f, [this](){ page = 5; });
        skinsBtn = new ImageButton("sprites/buttons/skins.png", 1030.f, 400.f, 0.45f, [this](){ page = 6; });
        backBtn_shop = new ImageButton("sprites/buttons/back.png", 790.f, 600.f, 0.3f, [this](){ page = 1; });

        lifePotionBtn = new ImageButton("sprites/buttons/life_potion.png", 530.f, 400.f, 0.45f, [this](){ selectedBonus = 1; });
        timePotionBtn = new ImageButton("sprites/buttons/time_potion.png", 1030.f, 400.f, 0.45f, [this](){ selectedBonus = 2; });
        
        buyLifeBtn = new Button(430.f, 500.f, 200.f, 60.f, "BUY: 50", menuFont, [this](){
            if (totalCoins >= 50) { totalCoins -= 50; extraLives++; }
        });
        buyTimeBtn = new Button(930.f, 500.f, 200.f, 60.f, "BUY: 30", menuFont, [this](){
            if (totalCoins >= 30) { totalCoins -= 30; extraTime++; }
        });
        backBtn_bonuses = new ImageButton("sprites/buttons/back.png", 760.f, 700.f, 0.3f, [this](){ page = 3; });

        leftArrowShop = new ImageButton("sprites/buttons/left_2.png", 500.f, 420.f, 0.1f, [this](){ previewSkin--; if (previewSkin < 1) previewSkin = 5; });
        rightArrowShop = new ImageButton("sprites/buttons/right.png", 1000.f, 420.f, 0.1f, [this](){ previewSkin++; if (previewSkin > 5) previewSkin = 1; });
        
        buySkinBtn = new Button(650.f, 580.f, 200.f, 60.f, "BUY", menuFont, [this](){
            if (previewSkin == 2 && !hasPanda && totalCoins >= 100) { totalCoins -= 100; hasPanda = true; selectedSkin = 2; }
            else if (previewSkin == 3 && !hasFox && totalCoins >= 150) { totalCoins -= 150; hasFox = true; selectedSkin = 3; }
            else if (previewSkin == 4 && !hasPenguin && totalCoins >= 200) { totalCoins -= 200; hasPenguin = true; selectedSkin = 4; }
            else if (previewSkin == 5 && !hasLion && totalCoins >= 250) { totalCoins -= 250; hasLion = true; selectedSkin = 5; }
        });
        backBtn_skins = new ImageButton("sprites/buttons/back.png", 750.f, 750.f, 0.3f, [this](){ page = 3; });

        leftArrowBtn = new ImageButton("sprites/buttons/left_2.png", 500.f, 420.f, 0.1f, [this](){ previewSkin--; if (previewSkin < 1) previewSkin = 5; });
        rightArrowBtn = new ImageButton("sprites/buttons/right.png", 1000.f, 420.f, 0.1f, [this](){ previewSkin++; if (previewSkin > 5) previewSkin = 1; });
        
        equipBtn = new Button(650.f, 580.f, 200.f, 60.f, "PUT ON", menuFont, [this](){
            if (previewSkin == 1 || (previewSkin == 2 && hasPanda) || (previewSkin == 3 && hasFox) ||
                (previewSkin == 4 && hasPenguin) || (previewSkin == 5 && hasLion)) {
                selectedSkin = previewSkin;
            }
        });
        backBtn_wardrobe = new ImageButton("sprites/buttons/back.png", 750.f, 750.f, 0.3f, [this](){ page = 1; });
    }

    // ДЕСТРУКТОР (Обязательно удаляем память!)
    ~Menu() {
        delete startBtn; delete exitBtn; delete levelsBtn; delete shopBtn; delete wardrobeBtn; delete backBtn_play;
        delete level1Btn; delete level2Btn; delete level3Btn; delete level4Btn; delete level5Btn; delete backBtn_levels;
        delete bonusesBtn; delete skinsBtn; delete backBtn_shop; delete lifePotionBtn; delete timePotionBtn;
        delete buyLifeBtn; delete buyTimeBtn; delete backBtn_bonuses; delete leftArrowShop; delete rightArrowShop;
        delete buySkinBtn; delete backBtn_skins; delete leftArrowBtn; delete rightArrowBtn; delete equipBtn; delete backBtn_wardrobe;
    }
    
    int run(RenderWindow& window) {
        bool isWindowClosed = false;
        
        // Переопределяем кнопку выхода
        delete exitBtn;
        exitBtn = new ImageButton("sprites/buttons/exit2.png", 760.f, 520.f, 0.34f, [&isWindowClosed](){ isWindowClosed = true; });

        while (window.isOpen() && selectedLevel == -1 && !isWindowClosed) {
#if VERSION==3
            while (const std::optional event = window.pollEvent()) {
                if (event->is<Event::Closed>()) window.close();
                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()) {
                    if (mouse->button == Mouse::Button::Left) {
                        Vector2f mp = window.mapPixelToCoords(mouse->position);
                        if (page == 0) { startBtn->pressed(mp); exitBtn->pressed(mp); }
                        else if (page == 1) { levelsBtn->pressed(mp); shopBtn->pressed(mp); wardrobeBtn->pressed(mp); backBtn_play->pressed(mp); }
                        else if (page == 2) { level1Btn->pressed(mp); level2Btn->pressed(mp); level3Btn->pressed(mp); level4Btn->pressed(mp); level5Btn->pressed(mp); backBtn_levels->pressed(mp); }
                        else if (page == 3) { bonusesBtn->pressed(mp); skinsBtn->pressed(mp); backBtn_shop->pressed(mp); }
                        else if (page == 4) { leftArrowBtn->pressed(mp); rightArrowBtn->pressed(mp); equipBtn->pressed(mp); backBtn_wardrobe->pressed(mp); }
                        else if (page == 5) { lifePotionBtn->pressed(mp); timePotionBtn->pressed(mp); buyLifeBtn->pressed(mp); buyTimeBtn->pressed(mp); backBtn_bonuses->pressed(mp); }
                        else if (page == 6) { leftArrowShop->pressed(mp); rightArrowShop->pressed(mp); buySkinBtn->pressed(mp); backBtn_skins->pressed(mp); }
                    }
                }
            }
#else
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) window.close();
                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    Vector2f mp = window.mapPixelToCoords(Mouse::getPosition(window));
                    if (page == 0) { startBtn->pressed(mp); exitBtn->pressed(mp); }
                    else if (page == 1) { levelsBtn->pressed(mp); shopBtn->pressed(mp); wardrobeBtn->pressed(mp); backBtn_play->pressed(mp); }
                    else if (page == 2) { level1Btn->pressed(mp); level2Btn->pressed(mp); level3Btn->pressed(mp); level4Btn->pressed(mp); level5Btn->pressed(mp); backBtn_levels->pressed(mp); }
                    else if (page == 3) { bonusesBtn->pressed(mp); skinsBtn->pressed(mp); backBtn_shop->pressed(mp); }
                    else if (page == 4) { leftArrowBtn->pressed(mp); rightArrowBtn->pressed(mp); equipBtn->pressed(mp); backBtn_wardrobe->pressed(mp); }
                    else if (page == 5) { lifePotionBtn->pressed(mp); timePotionBtn->pressed(mp); buyLifeBtn->pressed(mp); buyTimeBtn->pressed(mp); backBtn_bonuses->pressed(mp); }
                    else if (page == 6) { leftArrowShop->pressed(mp); rightArrowShop->pressed(mp); buySkinBtn->pressed(mp); backBtn_skins->pressed(mp); }
                }
            }
#endif
            window.clear(Color(205, 220, 210));
            draw(window); // Вызов отрисовки
            window.display();
        }
        return selectedLevel;
    }
    
    void draw(RenderWindow& window) {
        window.draw(menuBg);
        coinsText.setString("Coins: " + to_string(totalCoins));
        potionsText.setString("Life: " + to_string(extraLives) + "        Time: " + to_string(extraTime));
        
        if (page == 0) {
            window.draw(*startBtn);
            window.draw(*exitBtn);
        } else if (page == 1) {
            window.draw(*levelsBtn);
            window.draw(*shopBtn);
            window.draw(*wardrobeBtn);
            window.draw(*backBtn_play);
        } else if (page == 2) {
            window.draw(*level1Btn);
            window.draw(*level2Btn);
            window.draw(*level3Btn);
            window.draw(*level4Btn);
            window.draw(*level5Btn);
            if (unlockedLevel < 2) { lockSprite.setPosition({970.f, 200.f}); window.draw(lockSprite); }
            if (unlockedLevel < 3) { lockSprite.setPosition({600.f, 380.f}); window.draw(lockSprite); }
            if (unlockedLevel < 4) { lockSprite.setPosition({970.f, 380.f}); window.draw(lockSprite); }
            if (unlockedLevel < 5) { lockSprite.setPosition({780.f, 530.f}); window.draw(lockSprite); }
            window.draw(*backBtn_levels);
        } else if (page == 3) {
            window.draw(coinsText);
            window.draw(*bonusesBtn);
            window.draw(*skinsBtn);
            window.draw(*backBtn_shop);
        }
        else if (page == 4) {
            window.draw(*leftArrowBtn);
            window.draw(*rightArrowBtn);
            window.draw(*backBtn_wardrobe);
            
            bool isSkinOwned = false;
            
            // СОБАКА (Всегда куплена)
            if (previewSkin == 1) {
                isSkinOwned = true;
                Texture t; t.loadFromFile("sprites/characters/dog/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({780.f, 380.f}); s.setScale({1.7f, 1.7f});
                window.draw(s);
            }
            // ПАНДА
            else if (previewSkin == 2) {
                Texture t; t.loadFromFile("sprites/characters/panda/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.7f, 1.7f});
                
                if (hasPanda) {
                    isSkinOwned = true;
                    window.draw(s);
                } else {
                    s.setColor(Color(255, 255, 255, 100)); // Бледный
                    window.draw(s);
                }
            }
            // 3. ЛИСА
            else if (previewSkin == 3) {
                Texture t; t.loadFromFile("sprites/characters/fox/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 360.f}); s.setScale({1.6f, 1.6f});
                
                if (hasFox) {
                    isSkinOwned = true;
                    window.draw(s);
                } else {
                    s.setColor(Color(255, 255, 255, 100));
                    window.draw(s);
                }
            }
            // 4. ПИНГВИН
            else if (previewSkin == 4) {
                Texture t; t.loadFromFile("sprites/characters/penguin/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.6f, 1.6f});
                
                if (hasPenguin) {
                    isSkinOwned = true;
                    window.draw(s);
                } else {
                    s.setColor(Color(255, 255, 255, 100));
                    window.draw(s);
                }
            }
            // лев
            else if (previewSkin == 5) {
                Texture t; t.loadFromFile("sprites/characters/lion/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.7f, 1.7f});
                
                if (hasLion) {
                    isSkinOwned = true;
                    window.draw(s);
                } else {
                    s.setColor(Color(255, 255, 255, 100));
                    window.draw(s);
                }
            }
            
            //  ЛОГИКА КНОПОК И НАДПИСЕЙ
            if (isSkinOwned) {
                if (previewSkin == selectedSkin) {
#if VERSION==3
                    Text activeText(menuFont);
#else
                    Text activeText; activeText.setFont(menuFont);
#endif
                    activeText.setString("ACTIVE SKIN");
                    activeText.setCharacterSize(50);
                    activeText.setFillColor(Color(100, 150, 100));
                    activeText.setPosition({610.f, 550.f});
                    window.draw(activeText);
                } else {
                    equipBtn->text.setString("PUT ON");
                    equipBtn->text.setFillColor(Color::White);
                    
                    FloatRect tRect = equipBtn->text.getLocalBounds();
#if VERSION==3
                    equipBtn->text.setOrigin({tRect.position.x + tRect.size.x/2.f, tRect.position.y + tRect.size.y/2.f});
#else
                    equipBtn->text.setOrigin({tRect.left + tRect.width/2.f, tRect.top + tRect.height/2.f});
#endif
                    equipBtn->text.setPosition({100.f, 30.f});
                    
                    window.draw(*equipBtn);
                }
            } else {
#if VERSION==3
                Text lockedText(menuFont);
#else
                Text lockedText; lockedText.setFont(menuFont);
#endif
                lockedText.setString("NOT PURCHASED");
                lockedText.setCharacterSize(50);
                lockedText.setFillColor(Color(200, 50, 50)); // Красный
                lockedText.setPosition({590.f, 550.f});
                window.draw(lockedText);
            }
        }
        
        
        else if (page == 5) {
            window.draw(coinsText);
            window.draw(potionsText);
            window.draw(*lifePotionBtn);
            window.draw(*timePotionBtn);
            window.draw(*backBtn_bonuses);
            
            // Рисуем цены под зельями (УНИВЕРСАЛЬНЫЙ КОД)
#if VERSION==3
            Text priceText(menuFont);
#else
            Text priceText;
            priceText.setFont(menuFont);
#endif
            // Рисуем цены под зельями
            priceText.setCharacterSize(30);
            priceText.setFillColor(Color::Black);
            
            priceText.setString("50 COINS");
            priceText.setPosition({480.f, 450.f});
            window.draw(priceText);
            
            priceText.setString("30 COINS");
            priceText.setPosition({980.f, 450.f});
            window.draw(priceText);
            
            if (selectedBonus == 1)
                window.draw(*buyLifeBtn);
            else if (selectedBonus == 2)
                window.draw(*buyTimeBtn);
            
        }
        
        else if (page == 6) {
            window.draw(coinsText);
            window.draw(*leftArrowShop);
            window.draw(*rightArrowShop);
            window.draw(*backBtn_skins);

            bool isSkinOwned = false;

            // СОБАКА (бесплатная, всегда есть)
            if (previewSkin == 1) {
                isSkinOwned = true;
                Texture t; t.loadFromFile("sprites/characters/dog/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({780.f, 380.f}); s.setScale({1.7f, 1.7f});
                window.draw(s);
            }
            // ПАНДА
            else if (previewSkin == 2) {
                Texture t; t.loadFromFile("sprites/characters/panda/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.7f, 1.7f});
                window.draw(s);
                if (hasPanda) isSkinOwned = true;
            }
            // ЛИСА
            else if (previewSkin == 3) {
                Texture t; t.loadFromFile("sprites/characters/fox/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 360.f}); s.setScale({1.5f, 1.5f});
                window.draw(s);
                if (hasFox) isSkinOwned = true;
            }
            // ПИНГВИН
            else if (previewSkin == 4) {
                Texture t; t.loadFromFile("sprites/characters/penguin/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.5f, 1.5f});
                window.draw(s);
                if (hasPenguin) isSkinOwned = true;
            }
            // ЛЕВ
            else if (previewSkin == 5) {
                Texture t; t.loadFromFile("sprites/characters/lion/run_1.png");
                Sprite s(t); s.setOrigin({t.getSize().x/2.f, t.getSize().y/2.f});
                s.setPosition({760.f, 380.f}); s.setScale({1.7f, 1.7f});
                window.draw(s);
                if (hasLion) isSkinOwned = true;
            }

            // --- ОДИН ТЕКСТ ДЛЯ ЛЮБОЙ НАДПИСИ ---
        #if VERSION==3
            Text infoText(menuFont);
        #else
            Text infoText; infoText.setFont(menuFont);
        #endif

            if (previewSkin == 1) {
                // Собака — стандартный скин
                infoText.setString("DEFAULT");
                infoText.setCharacterSize(45);
                infoText.setFillColor(Color(40, 70, 40));
                infoText.setPosition({670.f, 550.f});
                window.draw(infoText);
            }
            else if (isSkinOwned) {
                // Скин куплен
                infoText.setString("ALREADY OWNED");
                infoText.setCharacterSize(50);
                infoText.setFillColor(Color(100, 150, 100));
                infoText.setPosition({600.f, 550.f});
                window.draw(infoText);
            }
            else {
                // Скин не куплен — показываем цену и кнопку
                if (previewSkin == 2)
                    infoText.setString("100 COINS");
                else if (previewSkin == 3)
                    infoText.setString("150 COINS");
                else if (previewSkin == 4)
                    infoText.setString("200 COINS");
                else
                    infoText.setString("250 COINS");

                infoText.setCharacterSize(38);
                infoText.setFillColor(Color::Black);
                infoText.setPosition({680.f, 520.f});
                window.draw(infoText);
                window.draw(*buySkinBtn);
            }
        }

    }
};

class MathTask: public Drawable, public Transformable{
public:
    Texture texture;
    Sprite sprite;
    string answer;


    MathTask(string path, string ans): answer(ans)
#if VERSION == 3
        , sprite(texture)
#endif
    {
        texture.loadFromFile(path);
        sprite.setTexture(texture, true);
        sprite.setScale({0.5f, 0.5f});
    }

    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform();
        target.draw(sprite, states);
    }
};


//.........................MATH_TASK.......................................

class Math: public Drawable, public Transformable {
private:
    RectangleShape wall;
    Texture texture;
    Sprite sprite;

public:
    bool isWindowOpen=false;
    bool isSolved=false;

    Math(float x, float y)
#if VERSION == 3
        : sprite(texture)
#endif
    {

        wall.setPosition({x+30.f, 0.f});
        wall.setSize({10.f, 900.f});
        wall.setFillColor(Color(18, 47, 170, 100));

        texture.loadFromFile("sprites/math.png");
        sprite.setTexture(texture, true);
        sprite.setOrigin({texture.getSize().x/2.f, texture.getSize().y/2.f});
        sprite.setScale({0.2f, 0.2f});
        sprite.setPosition({x, y});
    }

    void setWallHeight(float h){
        wall.setSize({wall.getSize().x, h});
    }


    FloatRect getWallBounds() const {
        return wall.getGlobalBounds();}

    FloatRect getMathBounds() const {
        return sprite.getGlobalBounds();}


    bool activation(FloatRect charBounds){
        if (!isSolved && !isWindowOpen){
#if VERSION == 3
            if (sprite.getGlobalBounds().findIntersection(charBounds)) {
                return true;
            }
#else
            if (sprite.getGlobalBounds().intersects(charBounds)) {
                return true;
            }
#endif
        }
        return false;
    }


    void draw(RenderTarget& target, RenderStates states) const override {
        states.transform *= getTransform();
        target.draw(sprite, states);

        if (!isSolved){
            target.draw(wall, states);
        }
    }
};


class Key: public Drawable, public Transformable{
        private:
            Sprite sprite;
            Texture texture;
        public:
            bool onScreen=true;

            Key(): sprite(texture){
                texture.loadFromFile("sprites/key.png");
                sprite.setTexture(texture, true);
                sprite.setOrigin({texture.getSize().x/2.f, texture.getSize().y/2.f});
                sprite.setScale({0.09f, 0.09f});
            }

            FloatRect getBounds() const {
                return getTransform().transformRect(sprite.getGlobalBounds());
            }

            void draw(RenderTarget& target, RenderStates states) const override {
                if (onScreen) {
                    states.transform *= getTransform();
                    target.draw(sprite, states);
                }
            }

            void drawInv(RenderTarget& target) const {
                Sprite temp=sprite;
                temp.setPosition({1450.f, 50.f});
                target.draw(temp);
            }
        };


class Lockk: public Drawable, public Transformable{
    private:
            Sprite sprite;
            Texture texture;
    public:
            bool isOpen=false;

            Lockk(): sprite(texture){
                texture.loadFromFile("sprites/lock.png");
                sprite.setTexture(texture, true);
                sprite.setOrigin({texture.getSize().x/2.f, texture.getSize().y/2.f});
                sprite.setScale({0.1f, 0.1f});
            }

            FloatRect getBounds() const {
                return getTransform().transformRect(sprite.getGlobalBounds());
            }

            void draw(RenderTarget& target, RenderStates states) const override {
                if (!isOpen){
                    states.transform *= getTransform();
                    target.draw(sprite, states);
                }
            }
        };



//.........................LEVELS.......................................

class Level{

private:
    string backgroundPath="sprites/background.jpg";
    Texture backgroundTex;
    Sprite background;
public:
    vector<Platform*> platforms;
    vector<Spike> spikes;
    vector<Checkpoint*> checkpoints;
    Vector2f startPos;
    Sprite levelEnd;
    Texture levelEndTex;
    vector<Coin*> coins;
    vector<Enemy*> enemies;
    vector<JumpBonus*> bonuses;
    vector<Math*> maths;
    vector<Key*> keys;
    vector<Lockk*> locks;
    float levelWidth = 4000.f;
    vector<SpeedBonus*> speedBonuses;


    Level(): levelEnd(levelEndTex),  background(backgroundTex){}

    void create(int levelNumber, int skin){
        clearLevel();

        levelEndTex.loadFromFile("sprites/portal_1.png");
        levelEnd.setTexture(levelEndTex, true);
        levelEnd.setOrigin({levelEndTex.getSize().x/2.f, levelEndTex.getSize().y/2.f+10.f});
        levelEnd.setScale({0.2f, 0.2f});

        switch(levelNumber){
            case 1:{
                backgroundPath="sprites/background.jpg";
                startPos={50.f, 660.f};
                if (skin==1){
                    startPos.y-=20.f;
                }

                levelEnd.setPosition({3770.f, 445.f});
                Math* math1=new Math(250.f, 650.f);
                maths.push_back(math1);

                Platform* plat1=new Platform(); (*plat1).setPosition({0.f, 700.f}); (*plat1).medium_plat();
                Platform* plat2=new Platform(); (*plat2).setPosition({450.f, 560.f}); (*plat2).small_plat();
                Platform* plat3=new Platform(); (*plat3).setPosition({250.f, 420.f}); (*plat3).small_plat();
                Platform* plat4=new Platform(); (*plat4).setPosition({530.f, 265.f}); (*plat4).small_plat();
                MovingPlatform* plat5=new MovingPlatform(750.f, 265.f, 600.f); (*plat5).medium_plat();
                FragilePlatform* fragilePlat=new FragilePlatform();
                (*fragilePlat).setStartPos({1500.f, 500.f}); (*fragilePlat).medium_plat();
                Platform* plat6=new Platform(); (*plat6).setPosition({2000.f, 700.f}); (*plat6).medium_plat();
                MovingPlatform* plat7=new MovingPlatform(2330.f, 550.f, 250.f); (*plat7).small_plat();
                MovingPlatform* plat8=new MovingPlatform(2600.f, 400.f, 250.f); (*plat8).small_plat();
                Platform* plat9=new Platform(); (*plat9).setPosition({3000.f, 750.f});(*plat9).medium_plat();

                Enemy* hunter=new Enemy(3250.f, 710.f, 300.f); enemies.push_back(hunter);

                FragilePlatform* plat10=new FragilePlatform(); (*plat10).setStartPos({3100.f, 350.f}); (*plat10).small_plat();
                Platform* plat11=new Platform(); (*plat11).setPosition({3400.f, 500.f}); (*plat11).medium_plat();

                platforms={plat1, plat2, plat3, plat4, plat5, fragilePlat, plat6, plat7, plat8, plat9, plat10, plat11};

                Spike s1; s1.setPosition({2100.f, 700.f});
                Spike s2; s2.setPosition({2350.f, 700.f});
                Spike s3; s3.setPosition({3600.f, 500.f});
                Spike s4; s4.setPosition({3565.f, 500.f});
                spikes.push_back(s1); spikes.push_back(s2); spikes.push_back(s3); spikes.push_back(s4);

                checkpoints.push_back(new Checkpoint(610.f, 180.f));
                checkpoints.push_back(new Checkpoint(2210.f, 615.f));


                vector<Vector2f> coin_positions={ {510.f, 500.f},{920.f, 200.f}, {1200.f, 200.f}, {2600.f, 250.f}};
                for (int i=0; i<coin_positions.size(); i++) {
                    Coin* c=new Coin();
                    (*c).setPosition(coin_positions[i]);
                    coins.push_back(c);
                }


                break;
            }
            case 2:{
                backgroundPath="sprites/background_2.jpg";
                startPos={50.f, 550.f};

                if (skin==1){
                    startPos.y-=20.f;
                }

                levelEnd.setPosition({3850.f, 147.f});
                Math* math1=new Math(3300.f, 750.f);
                maths.push_back(math1);

                Platform* plat1=new Platform(); (*plat1).setPosition({0.f, 600.f}); (*plat1).medium_plat();
                Platform* plat2=new Platform(); (*plat2).setPosition({590.f, 600.f}); (*plat2).medium_plat();
                Platform* plat31=new Platform(); (*plat31).setPosition({1080.f, 450.f}); (*plat31).small_plat();
                Platform* plat41=new Platform(); (*plat41).setPosition({1310.f, 320.f}); (*plat41).small_plat();
                Platform* plat51=new Platform(); (*plat51).setPosition({1600.f, 320.f}); (*plat51).small_plat();

                FragilePlatform* plat32=new FragilePlatform();
                (*plat32).setStartPos({1150.f, 700.f}); (*plat32).small_plat();
                FragilePlatform* plat42=new FragilePlatform();
                (*plat42).setStartPos({1350.f, 700.f}); (*plat42).small_plat();
                FragilePlatform* plat52=new FragilePlatform();
                (*plat52).setStartPos({1550.f, 700.f}); (*plat52).small_plat();


                MovingPlatform* plat6=new MovingPlatform(1750.f, 550.f, 400.f); (*plat6).small_plat();
                Platform* plat7=new Platform(); (*plat7).setPosition({2400.f, 550.f});
                Platform* plat8=new Platform(); (*plat8).setPosition({3200.f, 800.f});
                Platform* plat9=new Platform(); (*plat9).setPosition({3200.f, 200.f}); (*plat9).small_plat();
                Platform* plat10=new Platform(); (*plat10).setPosition({3500.f, 200.f}); (*plat10).medium_plat();


                platforms={plat1, plat2, plat31, plat32, plat41, plat42, plat51, plat52, plat6, plat7, plat8, plat9, plat10};

                Spike s1; s1.setPosition({130.f, 600.f});
                Spike s2; s2.setPosition({330.f, 600.f});
                Spike s3; s3.setPosition({1380.f, 320.f});
                Spike s4; s4.setPosition({2550.f, 550.f});
                Spike s5; s5.setPosition({2750.f, 550.f});
                Spike s6; s6.setPosition({2950.f, 550.f});

                spikes={s1, s2, s3, s4, s5, s6};

                checkpoints.push_back(new Checkpoint(2460.f, 467.f));


                vector<Vector2f> coin_positions={{950.f, 540.f},{1200.f, 640.f}, {1390.f, 640.f}, {1450.f, 640.f}, {1610.f, 640.f}, {3260.f, 140.f}};
                for (int i=0; i<coin_positions.size(); i++) {
                    Coin* c=new Coin();
                    (*c).setPosition(coin_positions[i]);
                    coins.push_back(c);
                }

                Enemy* hunter=new Enemy(750.f, 560.f, 200.f); enemies.push_back(hunter);

                JumpBonus* jumpBonus=new JumpBonus();
                (*jumpBonus).setPosition({3800.f, 750.f});
                bonuses.push_back(jumpBonus);

                break;
            }

            case 3: {
                backgroundPath="sprites/background_31.jpg";

                startPos={50.f, 360.f};
                if (skin==1){
                    startPos.y-=20.f;
                }

                levelWidth = 4920.f;
                levelEnd.setPosition({4840.f, 345.f});
                Math* math1=new Math(1400.f, 530.f);
                maths.push_back(math1);


                Platform* plat1=new Platform(); (*plat1).setPosition({0.f, 400.f}); (*plat1).medium_plat();
                MovingPlatform* plat2=new MovingPlatform(420.f, 250.f, 300.f); (*plat2).small_plat();
                MovingPlatform* plat3=new MovingPlatform(450.f, 550.f, 250.f); (*plat3).small_plat();
                Platform* plat4=new Platform(); (*plat4).setPosition({870.f, 400.f}); (*plat4).medium_plat();
                Enemy* enemy1 = new Enemy(1100.f, 360.f, 400.f);
                               enemies.push_back(enemy1);

                FragilePlatform* plat5=new FragilePlatform(); (*plat5).setStartPos({790.f, 700.f}); (*plat5).small_plat();
                Platform* plat6=new Platform(); (*plat6).setPosition({1050.f, 580.f}); (*plat6).medium_plat();


                Platform* plat7=new Platform(); (*plat7).setPosition({1530.f, 400.f}); (*plat7).small_plat();
                checkpoints.push_back(new Checkpoint(1600.f, 317.f));

                Platform* plat8=new Platform(); (*plat8).setPosition({1730.f, 230.f}); (*plat8).small_plat();
                Spike s2; s2.setPosition({1850.f, 230.f});

                MovingPlatform* plat9=new MovingPlatform(1850.f, 100.f, 250.f); (*plat9).small_plat();

                Platform* plat10=new Platform(); (*plat10).setPosition({2250.f, 350.f}); (*plat10).medium_plat();
                Enemy* enemy2 = new Enemy(2500.f, 310.f, 400.f);
                               enemies.push_back(enemy2);


                Platform* plat11=new Platform(); (*plat11).setPosition({2000.f, 500.f}); (*plat11).small_plat();
                Spike s1; s1.setPosition({2010.f, 500.f});

                Platform* plat12=new Platform(); (*plat12).setPosition({2300.f, 630.f}); (*plat12).small_plat();


                MovingPlatform* plat13=new MovingPlatform(2380.f, 210.f, 400.f); (*plat13).medium_plat();


                FragilePlatform* plat14=new FragilePlatform(); (*plat14).setStartPos({3180.f, 400.f}); (*plat14).small_plat();
                Platform* plat15=new Platform(); (*plat15).setPosition({3450.f, 600.f}); (*plat15).medium_plat();
                checkpoints.push_back(new Checkpoint(3500.f, 520.f));

                Spike s3; s3.setPosition({3650.f, 600.f});
                Spike s4; s4.setPosition({3680.f, 600.f});


                Platform* plat16=new Platform(); (*plat16).setPosition({3920.f, 440.f}); (*plat16).small_plat();
                Platform* plat17=new Platform(); (*plat17).setPosition({3650.f, 290.f}); (*plat17).small_plat();

                FragilePlatform* plat18=new FragilePlatform(); (*plat18).setStartPos({4200.f, 300.f}); (*plat18).small_plat();

                Platform* plat19=new Platform(); (*plat19).setPosition({4500.f, 400.f}); (*plat19).medium_plat();


                spikes.push_back(s1); spikes.push_back(s2);
                spikes.push_back(s3); spikes.push_back(s4);


                platforms={plat1, plat2, plat3, plat4, plat5, plat6, plat7, plat8, plat9, plat10, plat11, plat12, plat13,plat14, plat15, plat16, plat17, plat18, plat19};

                vector<Vector2f> coin_positions={
                {450.f, 70.f}, {1000.f, 350.f},{780.f, 650.f}, {2200.f, 50.f}, {2350.f, 580.f}, {3670.f, 90.f},
                };
                for (int i=0; i<coin_positions.size(); i++) {
                    Coin* c=new Coin();
                    (*c).setPosition(coin_positions[i]);
                    coins.push_back(c);
                }

                for (int i=0; i<platforms.size(); i++) {
                    (*platforms[i]).setTextures("sprites/platforms/plat_big_snow.png", "sprites/platforms/plat_medium_snow.png", "sprites/platforms/plat_small_snow.png");
                }

                break;

            }
            case 4: {
                backgroundPath="sprites/background_42 (1) (1).png";
                levelWidth=4900.f;
                startPos={50.f, 160.f};
                if (skin==1){
                    startPos.y-=20.f;
                }

                levelEnd.setPosition({4750.f, 600.f});

                Key* key=new Key();
                (*key).setPosition({140.f, 550.f});
                keys.push_back(key);

                Lockk* lock=new Lockk();
                (*lock).setPosition({4750.f, 600.f});
                locks.push_back(lock);

                SpeedBonus* speedBonus=new SpeedBonus();
                (*speedBonus).setPosition({2460.f, 160.f});
                speedBonuses.push_back(speedBonus);

                Platform* plat1=new Platform(); (*plat1).setPosition({0.f, 200.f}); (*plat1).medium_plat();
                Platform* plat2=new Platform(); (*plat2).setPosition({80.f, 400.f}); (*plat2).small_plat();
                MovingPlatform* plat3=new MovingPlatform(190.f, 550.f, 200.f); (*plat3).small_plat();
                Platform* plat33=new Platform(); (*plat33).setPosition({80.f, 670.f}); (*plat33).small_plat();
                Platform* plat4=new Platform(); (*plat4).setPosition({650.f, 650.f}); (*plat4).small_plat();
                Platform* plat5=new Platform(); (*plat5).setPosition({950.f, 800.f}); (*plat5).medium_plat();
                MovingPlatform* plat6=new MovingPlatform(880.f, 510.f, 250.f); (*plat6).small_plat();
                Platform* plat8=new Platform(); (*plat8).setPosition({1300.f, 400.f}); (*plat8).small_plat();
                Platform* plat9=new Platform(); (*plat9).setPosition({1600.f, 220.f}); (*plat9).small_plat();
                Platform* plat10=new Platform(); (*plat10).setPosition({2000.f, 220.f}); (*plat10).small_plat();
                Platform* plat11=new Platform(); (*plat11).setPosition({2400.f, 220.f}); (*plat11).small_plat();
                Platform* plat00=new Platform(); (*plat00).setPosition({1500.f, 400.f});
                Platform* plat000=new Platform(); (*plat000).setPosition({2270.f, 400.f});

                FragilePlatform* plat7=new FragilePlatform(); (*plat7).setStartPos({1630.f, 800.f});
                Platform* plat12=new Platform(); (*plat12).setPosition({2500.f, 800.f}); (*plat12).medium_plat();


                vector<Vector2f> coin_positions={{140.f, 340.f},{710.f, 590.f}, {1080.f, 200.f}, {2060.f, 160.f}, {1720.f, 740.f}, {1820.f, 640.f},
                                                {1920.f, 540.f}, {2020.f, 640.f}, {2120.f, 740.f}, {140.f, 610.f}, {3160.f, 590.f}
                                                };
                for (int i=0; i<coin_positions.size(); i++){
                    Coin* c=new Coin();
                    (*c).setPosition(coin_positions[i]);
                    coins.push_back(c);
                }



                for (int i=0; i<40; i++){
                    Spike s;
                    s.setPosition({1500.f+i*38, 400});
                    spikes.push_back(s);
                }

                //Spike s; s.setPosition({2590.f, 800.f}); spikes.push_back(s);



                maths.push_back(new Math(2800.f, 750.f));
                checkpoints.push_back(new Checkpoint(2580.f, 717.f));

                Platform* plat13=new Platform(); (*plat13).setPosition({3100.f, 650.f}); (*plat13).small_plat();
                Platform* plat14=new Platform(); (*plat14).setPosition({3500.f, 650.f}); (*plat14).medium_plat();
                Platform* plat15=new Platform(); (*plat15).setPosition({4150.f, 650.f});

                Enemy* enemy1=new Enemy(1155.f, 760.f, 300.f); enemies.push_back(enemy1);
                Enemy* enemy2=new Enemy(3650.f, 610.f, 200.f); enemies.push_back(enemy2);
                Enemy* enemy3=new Enemy(3850.f, 610.f, 100.f); enemies.push_back(enemy3);


                platforms={plat1, plat2, plat3, plat33, plat4, plat5, plat6, plat7, plat8, plat9, plat10, plat11, plat00, plat000, plat12, plat13, plat14,
                plat15};

                for (int i=0; i<platforms.size(); i++) {
                    (*platforms[i]).setTextures("sprites/platforms/plat_big_sand.png", "sprites/platforms/plat_medium_sand.png", "sprites/platforms/plat_small_sand.png");
                }

                break;

            }

            case 5: {
                backgroundPath = "sprites/back_africa.png";
                startPos = {50.f, 660.f};
                if (skin == 1) {
                startPos.y -= 20.f;
                }

                levelWidth = 4800.f;
                levelEnd.setPosition({4600.f, 480.f});

                Platform* p1 = new Platform(); (*p1).setPosition({0.f, 750.f}); (*p1).medium_plat();

                FragilePlatform* p2 = new FragilePlatform();
                (*p2).setStartPos({350.f, 580.f}); (*p2).small_plat();
                FragilePlatform* p3 = new FragilePlatform();
                (*p3).setStartPos({540.f, 400.f}); (*p3).small_plat();

                MovingPlatform* p4 = new MovingPlatform(710.f, 240.f, 300.f); (*p4).small_plat();

                Platform* p5 = new Platform(); (*p5).setPosition({260.f, 200.f}); (*p5).medium_plat();

                Key* key=new Key();
                (*key).setPosition({300.f, 160.f});
                keys.push_back(key);

                Lockk* lock=new Lockk();
                (*lock).setPosition({4600.f, 480.f});
                locks.push_back(lock);


                MovingPlatform* p6 = new MovingPlatform(1000.f, 400.f, 200.f); (*p6).small_plat();

                Platform* p7 = new Platform(); (*p7).setPosition({1350.f, 600.f});
                checkpoints.push_back(new Checkpoint(1800.f, 520.f));
                Enemy* enemy1 = new Enemy(1600.f, 560.f, 150.f);
                enemies.push_back(enemy1);

                Math* math1=new Math(2000.f, 550.f);
                maths.push_back(math1);

                Platform* p8= new Platform(); (*p8).setPosition({2200.f, 700.f}); (*p8).medium_plat();

                Spike s1; s1.setPosition({2220.f, 700.f});
                Spike s2; s2.setPosition({2250.f, 700.f});
                Spike s3; s3.setPosition({2280.f, 700.f});
                Spike s4; s4.setPosition({4250.f, 530.f});
                Spike s5; s5.setPosition({4350.f, 530.f});
                spikes.push_back(s1); spikes.push_back(s2); spikes.push_back(s3);spikes.push_back(s4);
                spikes.push_back(s5);

                Platform* p9= new Platform(); (*p9).setPosition({2600.f, 700.f}); (*p9).medium_plat();

                Platform* p10= new Platform(); (*p10).setPosition({2950.f, 530.f}); (*p10).medium_plat();
                Enemy* enemy2 = new Enemy(3100.f, 490.f, 200.f);
                enemies.push_back(enemy2);

                FragilePlatform* p11 = new FragilePlatform();
                (*p11).setStartPos({3450.f, 530.f}); (*p11).small_plat();

                JumpBonus* jumpBonus=new JumpBonus();
                (*jumpBonus).setPosition({3500.f, 440.f});
                bonuses.push_back(jumpBonus);

                Platform* p12= new Platform(); (*p12).setPosition({4000.f, 530.f});

                platforms = {p1, p2, p3, p4, p5, p7, p6, p8, p9, p10, p11, p12};

                // МОНЕТКИ
                vector<Vector2f> coin_positions = {
                    {100.f, 650.f},   // Над стартовой платформой p1
                    {350.f, 480.f},// Над хрупкой p2
                    {370.f, 30.f},
                    {540.f, 300.f},   // Над хрупкой p3
                    {850.f, 150.f},   // Над движущейся p4
                    {1100.f, 300.f},  // Над движущейся p6
                    {1350.f, 500.f},  // Над платформой p7
                    {2600.f, 600.f},  // Над платформой p9
                    {2950.f, 430.f},  // Над платформой p10
                    {4000.f, 430.f}
                };
                for (int i = 0; i < coin_positions.size(); i++) {
                    Coin* c = new Coin();
                    (*c).setPosition(coin_positions[i]);
                    coins.push_back(c);
                }




        for (int i=0; i<platforms.size(); i++) {
        (*platforms[i]).setTextures("sprites/platforms/plat_big_savana.png",
                            "sprites/platforms/plat_medium_savana.png",
                            "sprites/platforms/plat_small_savana.png");
                }

                break;
            }

        }
        backgroundTex.loadFromFile(backgroundPath);
        backgroundTex.setRepeated(true);
        background.setTexture(backgroundTex, true);

        background.setTextureRect(sf::IntRect({0, 0}, {7000, 900}));
        background.setScale({1.5f, 1.5f});

    }

    void clearLevel(){
        for (int i=0; i<platforms.size(); i++) delete platforms[i];
        platforms.clear();

        for (int i=0; i<checkpoints.size(); i++) delete checkpoints[i];
        checkpoints.clear();

        spikes.clear();

        for (int i=0; i<coins.size(); i++) delete coins[i];
        coins.clear();

        for (int i=0; i<enemies.size(); i++) delete enemies[i];
        enemies.clear();

        for (int i=0; i<bonuses.size(); i++) delete bonuses[i];
        bonuses.clear();

        for (int i=0; i<maths.size(); i++) delete maths[i];
        maths.clear();

        for (int i=0; i<speedBonuses.size(); i++) delete speedBonuses[i];
        speedBonuses.clear();

        for (int i=0; i<keys.size(); i++) delete keys[i];
        keys.clear();

        for (int i=0; i<locks.size(); i++) delete locks[i];
        locks.clear();
    }

    void drawBackground(RenderTarget& target) {
        target.draw(background);
    }
};

int main(){

#if VERSION==2
    RenderWindow window(VideoMode({1500, 900}), "Platformer");
    window.setFramerateLimit(60);

    View view(FloatRect({0.f, 0.f}, {1500.f, 900.f}));
    View view1=window.getDefaultView();
    View view2=window.getDefaultView();

#else
    RenderWindow window(VideoMode({1000, 600}), "Platformer");
    window.setFramerateLimit(60);

    View view(FloatRect({0.f, 0.f}, {1500.f, 900.f}));

    View view1=window.getDefaultView();
    view1.zoom(1.5f);
    view1.setCenter({1500.f/2.f, 900.f/2.f});
    window.setView(view1);

    View view2=window.getDefaultView();
    view2.zoom(1.5f);
    view2.setCenter({1500.f/2.f, 900.f/2.f});
#endif


    int unlockedLevel = 1;
    int totalCoins=10000;
    int extraLives = 0;       // Купленные зелья жизни
    int extraTime = 0;        // Купленные зелья времени
    int selectedSkin = 4; // выбранный скил (собака 1, панда 2, и тд)
    bool hasPandaSkin = false;
    bool hasFoxSkin = false;
    bool hasPenguinSkin = false;
    bool hasLionSkin = false;

    bool goToLevels = false;




    // Level 1
    MathTask l1_easy1("sprites/tasks/level1/l1_easy1.jpg", "-3");
    MathTask l1_easy2("sprites/tasks/level1/l1_easy2.jpg", "9.7");
    MathTask l1_easy3("sprites/tasks/level1/l1_easy3.jpg", "7");
    MathTask l1_easy4("sprites/tasks/level1/l1_easy4.jpg", "-2.5");
    MathTask l1_easy5("sprites/tasks/level1/l1_easy5.jpg", "-0.7");

    MathTask l1_med1("sprites/tasks/level1/l1_med1.jpg", "-44");
    MathTask l1_med2("sprites/tasks/level1/l1_med2.jpg", "-8");
    MathTask l1_med3("sprites/tasks/level1/l1_med3.jpg", "-1");
    MathTask l1_med4("sprites/tasks/level1/l1_med4.jpg", "-1");
    MathTask l1_med5("sprites/tasks/level1/l1_med5.jpg", "4");

    MathTask l1_hard1("sprites/tasks/level1/l1_hard1.jpg", "14");
    MathTask l1_hard2("sprites/tasks/level1/l1_hard2.jpg", "06");
    MathTask l1_hard3("sprites/tasks/level1/l1_hard3.jpg", "0.5");
    MathTask l1_hard4("sprites/tasks/level1/l1_hard4.jpg", "8");
    MathTask l1_hard5("sprites/tasks/level1/l1_hard5.jpg", "0.6");

    vector<MathTask*> level1_easy={&l1_easy1, &l1_easy2, &l1_easy3, &l1_easy4, &l1_easy5};
    vector<MathTask*> level1_med={&l1_med1, &l1_med2, &l1_med3, &l1_med4, &l1_med5};
    vector<MathTask*> level1_hard={&l1_hard1, &l1_hard2, &l1_hard3, &l1_hard4, &l1_hard5};


    // Level 2
    MathTask l2_easy1("sprites/tasks/level2/l2_easy1.jpg", "4");
    MathTask l2_easy2("sprites/tasks/level2/l2_easy2.jpg", "2");
    MathTask l2_easy3("sprites/tasks/level2/l2_easy3.jpg", "4");
    MathTask l2_easy4("sprites/tasks/level2/l2_easy4.jpg", "2");
    MathTask l2_easy5("sprites/tasks/level2/l2_easy5.jpg", "3");

    MathTask l2_med1("sprites/tasks/level2/l2_med1.jpg", "4");
    MathTask l2_med2("sprites/tasks/level2/l2_med2.jpg", "1");
    MathTask l2_med3("sprites/tasks/level2/l2_med3.jpg", "3");
    MathTask l2_med4("sprites/tasks/level2/l2_med4.jpg", "3");
    MathTask l2_med5("sprites/tasks/level2/l2_med5.jpg", "3");

    MathTask l2_hard1("sprites/tasks/level2/l2_hard1.jpg", "1");
    MathTask l2_hard2("sprites/tasks/level2/l2_hard2.jpg", "2");
    MathTask l2_hard3("sprites/tasks/level2/l2_hard3.jpg", "2");
    MathTask l2_hard4("sprites/tasks/level2/l2_hard4.jpg", "1");
    MathTask l2_hard5("sprites/tasks/level2/l2_hard5.jpg", "3");

    vector<MathTask*> level2_easy={&l2_easy1, &l2_easy2, &l2_easy3, &l2_easy4, &l2_easy5};
    vector<MathTask*> level2_med={&l2_med1, &l2_med2, &l2_med3, &l2_med4, &l2_med5};
    vector<MathTask*> level2_hard={&l2_hard1, &l2_hard2, &l2_hard3, &l2_hard4, &l2_hard5};


    // Level 3
    MathTask l3_easy1("sprites/tasks/level3/l3_easy1.jpg", "-0.3");
    MathTask l3_easy2("sprites/tasks/level3/l3_easy2.jpg", "0.32");
    MathTask l3_easy3("sprites/tasks/level3/l3_easy3.jpg", "1.2");
    MathTask l3_easy4("sprites/tasks/level3/l3_easy4.jpg", "6.7");
    MathTask l3_easy5("sprites/tasks/level3/l3_easy5.jpg", "2.7");

    MathTask l3_med1("sprites/tasks/level3/l3_med1.jpg", "2.06");
    MathTask l3_med2("sprites/tasks/level3/l3_med2.jpg", "20.16");
    MathTask l3_med3("sprites/tasks/level3/l3_med3.jpg", "0.8");
    MathTask l3_med4("sprites/tasks/level3/l3_med4.jpg", "6");
    MathTask l3_med5("sprites/tasks/level3/l3_med5.jpg", "0.1");

    MathTask l3_hard1("sprites/tasks/level3/l3_hard1.jpg", "22");
    MathTask l3_hard2("sprites/tasks/level3/l3_hard2.jpg", "17.5");
    MathTask l3_hard3("sprites/tasks/level3/l3_hard3.jpg", "13");
    MathTask l3_hard4("sprites/tasks/level3/l3_hard4.jpg", "1.8");
    MathTask l3_hard5("sprites/tasks/level3/l3_hard5.jpg", "8");

    vector<MathTask*> level3_easy={&l3_easy1, &l3_easy2, &l3_easy3, &l3_easy4, &l3_easy5};
    vector<MathTask*> level3_med={&l3_med1, &l3_med2, &l3_med3, &l3_med4, &l3_med5};
    vector<MathTask*> level3_hard={&l3_hard1, &l3_hard2, &l3_hard3, &l3_hard4, &l3_hard5};

    // Level 4
        MathTask l4_easy1("sprites/tasks/level4/l4_easy1.jpg", "0.81");
        MathTask l4_easy2("sprites/tasks/level4/l4_easy2.jpg", "0.94");
        MathTask l4_easy3("sprites/tasks/level4/l4_easy3.jpg", "0.97");
        MathTask l4_easy4("sprites/tasks/level4/l4_easy4.jpg", "0.15");
        MathTask l4_easy5("sprites/tasks/level4/l4_easy5.jpg", "0.69");

        MathTask l4_med1("sprites/tasks/level4/l4_med1.jpg", "0.88");
        MathTask l4_med2("sprites/tasks/level4/l4_med2.jpg", "0.2");
        MathTask l4_med3("sprites/tasks/level4/l4_med3.jpg", "0.75");
        MathTask l4_med4("sprites/tasks/level4/l4_med4.jpg", "0.6");
        MathTask l4_med5("sprites/tasks/level4/l4_med5.jpg", "0.55");

        MathTask l4_hard1("sprites/tasks/level4/l4_hard1.jpg", "0.375");
        MathTask l4_hard2("sprites/tasks/level4/l4_hard2.jpg", "0.25");
        MathTask l4_hard3("sprites/tasks/level4/l4_hard3.jpg", "0.25");
        MathTask l4_hard4("sprites/tasks/level4/l4_hard4.jpg", "0.25");
        MathTask l4_hard5("sprites/tasks/level4/l4_hard5.jpg", "0.5");

        vector<MathTask*> level4_easy={&l4_easy1, &l4_easy2, &l4_easy3, &l4_easy4, &l4_easy5};
        vector<MathTask*> level4_med={&l4_med1, &l4_med2, &l4_med3, &l4_med4, &l4_med5};
        vector<MathTask*> level4_hard={&l4_hard1, &l4_hard2, &l4_hard3, &l4_hard4, &l4_hard5};


        // Level 5
        MathTask l5_easy1("sprites/tasks/level5/l5_easy1.jpg", "17");
        MathTask l5_easy2("sprites/tasks/level5/l5_easy2.jpg", "9");
        MathTask l5_easy3("sprites/tasks/level5/l5_easy3.jpg", "71");
        MathTask l5_easy4("sprites/tasks/level5/l5_easy4.jpg", "13");
        MathTask l5_easy5("sprites/tasks/level5/l5_easy5.jpg", "25");

        MathTask l5_med1("sprites/tasks/level5/l5_med1.jpg", "0.8");
        MathTask l5_med2("sprites/tasks/level5/l5_med2.jpg", "0.8");
        MathTask l5_med3("sprites/tasks/level5/l5_med3.jpg", "9");
        MathTask l5_med4("sprites/tasks/level5/l5_med4.jpg", "37");
        MathTask l5_med5("sprites/tasks/level5/l5_med5.jpg", "66");

        MathTask l5_hard1("sprites/tasks/level5/l5_hard1.jpg", "0.2");
        MathTask l5_hard2("sprites/tasks/level5/l5_hard2.jpg", "24");
        MathTask l5_hard3("sprites/tasks/level5/l5_hard3.jpg", "63");
        MathTask l5_hard4("sprites/tasks/level5/l5_hard4.jpg", "140");
        MathTask l5_hard5("sprites/tasks/level5/l5_hard5.jpg", "388");

        vector<MathTask*> level5_easy={&l5_easy1, &l5_easy2, &l5_easy3, &l5_easy4, &l5_easy5};
        vector<MathTask*> level5_med={&l5_med1, &l5_med2, &l5_med3, &l5_med4, &l5_med5};
        vector<MathTask*> level5_hard={&l5_hard1, &l5_hard2, &l5_hard3, &l5_hard4, &l5_hard5};


    srand(time(0));
        while (window.isOpen()) {
            // Передаем goToLevels ? 2 : 0. Если true, меню откроется на 2 странице (список уровней)
            
            Menu mainMenu(unlockedLevel, totalCoins, extraLives, extraTime, selectedSkin, hasPandaSkin, hasFoxSkin, hasPenguinSkin, hasLionSkin, goToLevels ? 1 : 0);
            int selectedLevel = mainMenu.run(window);
           // int selectedLevel = runMenu(window, unlockedLevel, totalCoins, extraLives, extraTime, selectedSkin, hasPandaSkin, hasFoxSkin, hasPenguinSkin, hasLionSkin, goToLevels ? 1 : 0);


            if (selectedLevel == -1) return 0;
            goToLevels = false;

    Font font;
#if VERSION==3
    font.openFromFile("pix2_1.ttf");
#else
    font.loadFromFile("pix2.ttf");
#endif

    RectangleShape backk({7000.f, 900.f});
    backk.setFillColor(Color(172, 231, 242));

    Level level;
    int levelNumb=selectedLevel; // исправить
    level.create(levelNumb, selectedSkin);

    Character character(selectedSkin);
    character.setPosition(level.startPos);
    Vector2f respawn=level.startPos;

    Health health;
    int damageCount=0;

    int countCoins=0;
    Texture moneyTex;
    moneyTex.loadFromFile("sprites/Coins/coin_01.png");
    Sprite moneySprite(moneyTex);
    moneySprite.setTexture(moneyTex, true);
    moneySprite.setPosition({20.f, 70.f});
    moneySprite.setScale({0.8f, 0.8f});


    #if VERSION==3
    Text difText(font);
#else
    Text difText;
    difText.setFont(font);
#endif


    difText.setString("SOLVE THE TASK");

    difText.setCharacterSize(50);
    difText.setFillColor(Color(20, 40, 20));
    difText.setPosition({590.f, 230.f});



#if VERSION==3
    Text moneyText(font);
#else
    Text moneyText;
    moneyText.setFont(font);
#endif
    moneyText.setString("x 0");
    moneyText.setCharacterSize(35);
    moneyText.setFillColor(Color::White);
    moneyText.setPosition({70.f, 65.f});


    bool levelCompleted = false;
    bool isGameOver=false;

    RectangleShape winPanel({540.f, 470.f});
    winPanel.setFillColor(Color(200, 230, 200, 220));
    winPanel.setPosition({480.f, 230.f});
    winPanel.setOutlineColor(Color(90.f, 112.f, 58.f));
    winPanel.setOutlineThickness(6.f);


#if VERSION==3
    Text winText(font);
#else
    Text winText;
    winText.setFont(font);
#endif


    winText.setString("LEVEL COMPLETED!");

    winText.setCharacterSize(55);
    winText.setFillColor(Color(20, 40, 20));
    winText.setPosition({550.f, 250.f});



    RectangleShape losePanel({540.f, 400.f});
    losePanel.setFillColor(Color(230, 200, 200, 220));
    losePanel.setPosition({480.f, 260.f});
    losePanel.setOutlineColor(Color(139, 0, 0));
    losePanel.setOutlineThickness(6.f);

#if VERSION==3
    Text loseText(font);
#else
    Text loseText;
    loseText.setFont(font);
#endif
    loseText.setString("GAME OVER");
    loseText.setCharacterSize(60);
    loseText.setFillColor(Color(139, 0, 0));
    loseText.setPosition({610.f, 300.f});


#if VERSION==3
    Text collectedText(font);
    Text totalText(font);
    Text hpBonusText(font);
    Text coinsBonusText(font);

#else
    Text collectedText;
    Text totalText;
    Text hpBonusText;
    Text coinsBonusText;
    collectedText.setFont(font);
    totalText.setFont(font);
    hpBonusText.setFont(font);
    coinsBonusText.setFont(font);

#endif

    collectedText.setCharacterSize(30);
    collectedText.setFillColor(Color(40, 70, 40));
    collectedText.setPosition({550.f, 330.f});

    hpBonusText.setCharacterSize(30);
    hpBonusText.setFillColor(Color(40, 70, 40));
    hpBonusText.setPosition({550.f, 365.f});

    coinsBonusText.setCharacterSize(30);
    coinsBonusText.setFillColor(Color(40, 70, 40));
    coinsBonusText.setPosition({550.f, 400.f});

    totalText.setCharacterSize(30);
    totalText.setFillColor(Color(40, 70, 40));
    totalText.setPosition({550.f, 435.f});

    bool hasKey=false;
    bool returnToMenu = false;
    Button btnMenu(550.f, 490.f, 400.f, 50.f, "Main menu", font, [&](){
                                                                        returnToMenu = true;
                                                                });

    Button btnRetry(550.f, 560.f, 400.f, 50.f, "Retry level", font, [&](){ levelCompleted=false;
                                                                            level.create(levelNumb, selectedSkin);
                                                                            character.setPosition(level.startPos);
                                                                            respawn=level.startPos;
                                                                            damageCount=0;
                                                                            health.updateHealth(0);
                                                                            moneyText.setString("x 0");
                                                                            countCoins=0;
                                                    hasKey=false;
                                                                        });


    Button btnNext(550.f, 630.f, 400.f, 50.f, "Next level", font, [&](){levelCompleted=false;
                if (levelNumb + 1 > unlockedLevel) {
                    unlockedLevel = levelNumb + 1;
                                                    }

                        levelCompleted=false;
                        levelNumb++;

                        level.create(levelNumb, selectedSkin);
                        character.setPosition(level.startPos);
                        respawn=level.startPos;
                        damageCount=0;
                        health.updateHealth(0);
                        moneyText.setString("x 0");
                        countCoins=0;
                        hasKey=false;
        });


    bool isPaused=false;
    ImageButton pauseBtn("sprites/buttons/pause.png", 35.f, 140.f, 0.25f, [&](){ isPaused=true; });

    RectangleShape pausePanel({540.f, 400.f});
    pausePanel.setFillColor(Color(200, 230, 200, 220));
    pausePanel.setPosition({480.f, 250.f});


    Button btnResume(550.f, 350.f, 400.f, 50.f, "Resume", font, [&](){ isPaused=false; });


    Button btnRestartPause(550.f, 420.f, 400.f, 50.f, "Restart Level", font, [&](){
                        isPaused=false;
                        levelCompleted=false;
                        isGameOver=false;
                        level.create(levelNumb, selectedSkin);
                        character.setPosition(level.startPos);
                            respawn=level.startPos;
                            damageCount=0;
                        health.updateHealth(0);
                        moneyText.setString("x 0");
                        countCoins=0;
                        hasKey=false;
                                                                            });

    Button btnMenuPause(550.f, 490.f, 400.f, 50.f, "Main Menu", font, [&](){ returnToMenu=true; isGameOver=false;});


    bool showMathMenu=false;
    bool showMathTask=false;
    MathTask* currentTask=nullptr;
    string userInput="";
    int coinsForMath=0;

    Clock mathTimer;
    float mathLimit=60.f;

    ImageButton timeBonusBtn("sprites/buttons/time_potion_1.png", 550.f, 245.f, 0.25f, [&](){
                                                                                if (extraTime>0){
                                                                                                extraTime--;
                                                                                                mathLimit+=30.f;
                                                                                            }});

#if VERSION==3
    Text extraTimeText(font);
#else
    Text extraTimeText;
    extraTimeText.setFont(font);
#endif
    extraTimeText.setCharacterSize(36);
    extraTimeText.setFillColor(Color::Black);
    extraTimeText.setPosition({660.f, 225.f});
    extraTimeText.setString("x " +to_string(extraTime));

    ImageButton lifeBonusBtn("sprites/buttons/life_potion.png", 90.f, 190.f, 0.2f, [&](){
                if (extraLives > 0 && damageCount > 0) {
                    extraLives--;
                    damageCount--; // Восстанавливаем 1 жизнь
                    health.updateHealth(damageCount);
                }
            });

#if VERSION==3
    Text extraLifeText(font);
#else
    Text extraLifeText;
    extraLifeText.setFont(font);
#endif
    extraLifeText.setCharacterSize(28);
    extraLifeText.setFillColor(Color::White);
    extraLifeText.setPosition({175.f, 170.f}); // Текст правее кнопки
    extraLifeText.setString("x " + to_string(extraLives));


    RectangleShape mathWindow({600.f, 450.f});
    mathWindow.setPosition({450.f, 200.f});
    mathWindow.setFillColor(Color(200, 230, 200));
    mathWindow.setOutlineColor(Color(90.f, 112.f, 58.f));
    mathWindow.setOutlineThickness(6.f);

    RectangleShape input({500.f, 40.f});
    input.setPosition({500.f, 570.f});
    input.setFillColor(Color::White);
    input.setOutlineThickness(2.f);
    input.setOutlineColor(Color::Black);

#if VERSION==3
    Text inputText(font);
#else
    Text inputText;
    inputText.setFont(font);
#endif

    inputText.setCharacterSize(30);
    inputText.setFillColor(Color::Black);
    inputText.setPosition({515.f, 570.f});

#if VERSION==3
    Text timerText(font);
#else
    Text timerText;
    timerText.setFont(font);
#endif
    timerText.setCharacterSize(40);
    timerText.setFillColor(Color::Black);
    timerText.setPosition({950.f, 215.f});
    timerText.setString("1:00");


    Button btnEasy(600.f, 350.f, 300.f, 50.f, "Easy (1)", font, [&](){
                                                        mathLimit=60.f;
                                                        mathTimer.restart();

                                                        if(levelNumb==1){ currentTask=level1_easy[rand()%level1_easy.size()]; }
                                                        if(levelNumb==2){ currentTask=level2_easy[rand()%level2_easy.size()]; }
                                                        if(levelNumb==3){ currentTask=level3_easy[rand()%level3_easy.size()]; }
                                                        if(levelNumb==4){ currentTask=level4_easy[rand()%level4_easy.size()]; }
                                                        if(levelNumb==5){ currentTask=level5_easy[rand()%level5_easy.size()]; }

                                                        (*currentTask).setPosition({470.f, 300.f});
                                                        showMathMenu=false;
                                                        showMathTask=true;
                                                        coinsForMath=1;
                                                        });

    Button btnMed(600.f, 420.f, 300.f, 50.f, "Meduim (3)", font, [&](){
                                                        mathLimit=120.f;
                                                        mathTimer.restart();
                                                        if(levelNumb==1){ currentTask=level1_med[rand()%level1_med.size()]; }
                                                        if(levelNumb==2){ currentTask=level2_med[rand()%level2_med.size()]; }
                                                        if(levelNumb==3){ currentTask=level3_med[rand()%level3_med.size()]; }
                                                        if(levelNumb==4){ currentTask=level4_med[rand()%level4_med.size()]; } // <--- ИСПРАВЛЕНО
                                                        if(levelNumb==5){ currentTask=level5_med[rand()%level5_med.size()]; } // <--- ИСПРАВЛЕНО

                                                        (*currentTask).setPosition({470.f, 300.f});
                                                        showMathMenu=false;
                                                        showMathTask=true;
                                                        coinsForMath=3;
                                                        });

    Button btnHard(600.f, 490.f, 300.f, 50.f, "Hard (5)", font, [&](){
                                                        mathLimit=180.f;
                                                        mathTimer.restart();

                                                        if(levelNumb==1){ currentTask=level1_hard[rand()%level1_hard.size()]; }
                                                        if(levelNumb==2){ currentTask=level2_hard[rand()%level2_hard.size()]; }
                                                        if(levelNumb==3){ currentTask=level3_hard[rand()%level3_hard.size()]; }
                                                        if(levelNumb==4){ currentTask=level4_hard[rand()%level4_hard.size()]; } // <--- ИСПРАВЛЕНО
                                                        if(levelNumb==5){ currentTask=level5_hard[rand()%level5_hard.size()]; } // <--- ИСПРАВЛЕНО

                                                        (*currentTask).setPosition({470.f, 300.f});
                                                        showMathMenu=false;
                                                        showMathTask=true;
                                                        coinsForMath=5;
                                                        });



    while (window.isOpen() && !returnToMenu)
    {

         if (showMathMenu || showMathTask){
            character.isMovingLeft=false;
            character.isMovingRight=false;
        }
#if VERSION==3
        while (const std::optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) window.close();


            if (isPaused) {
                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()) {
                    if (mouse->button == Mouse::Button::Left) {
                        Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        btnResume.pressed(mousePos);
                        btnRestartPause.pressed(mousePos);
                        btnMenuPause.pressed(mousePos);
                    }
                }
                continue;
            }

            if (showMathTask) {
                if (const auto* text = event->getIf<Event::TextEntered>()) {
                    char c = (char)text->unicode;
                    if (c == '\b') {
                        if (!userInput.empty()) userInput.pop_back();
                    } else if ((c >= '0' && c <= '9') || c == '.' || c == '-') {
                        userInput += c;
                    }
                    inputText.setString(userInput);
                }

                if (const auto* key = event->getIf<Event::KeyPressed>()) {
                    if (key->code == Keyboard::Key::Enter) {
                        if (userInput == currentTask->answer) {
                            countCoins += coinsForMath;
                            moneyText.setString("x " + to_string(countCoins));
                        } else {
                            damageCount++;
                            health.updateHealth(damageCount);
                        }

                        for (int i = 0; i < level.maths.size(); i++) {
                            if (level.maths[i]->activation(character.getBounds())) {
                                level.maths[i]->isSolved = true;
                            }
                        }

                        showMathTask = false;
                        showMathMenu = false;
                        userInput = "";
                        inputText.setString("");
                    }
                }


                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()) {
                    if (mouse->button == Mouse::Button::Left) {
                        Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        timeBonusBtn.pressed(mousePos);
                    }
                }

                continue;
            }
            else if (showMathMenu) {
                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()) {
                    if (mouse->button == Mouse::Button::Left) {
                        Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        btnEasy.pressed(mousePos);
                        btnMed.pressed(mousePos);
                        btnHard.pressed(mousePos);
                    }
                }
                continue;
            }

            if (!isPaused && !showMathMenu && !showMathTask && !levelCompleted) {
                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()) {
                    if (mouse->button == Mouse::Button::Left) {
                        Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        pauseBtn.pressed(mousePos);
                        lifeBonusBtn.pressed(mousePos);
                    }
                }
            }


            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
                if (keyPressed->code == Keyboard::Key::Space) character.jump();
                if (keyPressed->code == Keyboard::Key::A || keyPressed->code == Keyboard::Key::Left) character.isMovingLeft = true;
                if (keyPressed->code == Keyboard::Key::D || keyPressed->code == Keyboard::Key::Right) character.isMovingRight = true;
            }
            if (const auto* keyReleased = event->getIf<Event::KeyReleased>()) {
                if (keyReleased->code == Keyboard::Key::A || keyReleased->code == Keyboard::Key::Left) character.isMovingLeft = false;
                if (keyReleased->code == Keyboard::Key::D || keyReleased->code == Keyboard::Key::Right) character.isMovingRight = false;
            }

#else



        Event event;
        while(window.pollEvent(event)){
            if(event.type==Event::Closed)
                window.close();

            if(isPaused){
                if (event.type==Event::MouseButtonPressed && event.mouseButton.button==Mouse::Left){
                    Vector2f mousePos=window.mapPixelToCoords(Mouse::getPosition(window));
                    btnResume.pressed(mousePos);
                    btnRestartPause.pressed(mousePos);
                    btnMenuPause.pressed(mousePos);
                }
                continue;
            }

             if (showMathTask){
                if (event.type==Event::TextEntered){
                    char c=(char)event.text.unicode;
                    if (c=='\b'){
                        if (!userInput.empty()) userInput.pop_back();
                    }

                    else if ((c>='0'&&c<='9') || c=='.' || c=='-'){
                        userInput+=c;
                    }
                    inputText.setString(userInput);
                }

                if (event.type==Event::KeyPressed && event.key.code==Keyboard::Enter){
                    if (userInput==(*currentTask).answer){

                        for (int i=0; i<level.maths.size(); i++){
                            if((*level.maths[i]).activation(character.getBounds()))
                                (*level.maths[i]).isSolved=true;
                        }
                        showMathTask=false;
                        showMathMenu=false;
                        countCoins+=coinsForMath;
                        moneyText.setString("x " + to_string(countCoins));
                    }
                    else {
                        damageCount++;
                        health.updateHealth(damageCount);
                        showMathTask=false;
                        showMathMenu=false;
                    }
                    userInput= "";
                    inputText.setString("");

                    for (int i=0; i<level.maths.size(); i++){
                            if ((*level.maths[i]).activation(character.getBounds())) {
                                (*level.maths[i]).isSolved=true;
                            }
                    }
                }

                if (event.type==Event::MouseButtonPressed){
                    if (event.mouseButton.button==Mouse::Left){
                        Vector2f mousePos=window.mapPixelToCoords(Mouse::getPosition(window));
                        timeBonusBtn.pressed(mousePos);
                    }
                }

                continue;
            }


            else if (showMathMenu){
                if(event.type==Event::MouseButtonPressed && event.mouseButton.button==Mouse::Left){
                   if(event.mouseButton.button==Mouse::Left){
                        Vector2f mousePos=window.mapPixelToCoords(Mouse::getPosition(window));
                        btnEasy.pressed(mousePos);
                        btnMed.pressed(mousePos);
                        btnHard.pressed(mousePos);
                   }
                }

                continue;
            }


            if(!showMathMenu && !showMathTask && !levelCompleted){
                if (event.type==Event::MouseButtonPressed && event.mouseButton.button==Mouse::Left){
                    Vector2f mousePos=window.mapPixelToCoords(Mouse::getPosition(window));
                    pauseBtn.pressed(mousePos);
                    lifeBonusBtn.pressed(mousePos);
                }
            }


            if (event.type==Event::KeyPressed){
                if (event.key.code==Keyboard::Space)
                    character.jump();
                if (event.key.code==Keyboard::A || event.key.code==Keyboard::Left)
                    character.isMovingLeft=true;
                if (event.key.code==Keyboard::D || event.key.code==Keyboard::Right)
                    character.isMovingRight=true;
            }
            if (event.type==Event::KeyReleased){
                if (event.key.code==Keyboard::A || event.key.code==Keyboard::Left)
                    character.isMovingLeft=false;
                if (event.key.code==Keyboard::D || event.key.code==Keyboard::Right)
                    character.isMovingRight=false;
            }

#endif


#if VERSION==3
            if (levelCompleted || isGameOver){
                if (const auto* mouse = event->getIf<Event::MouseButtonPressed>()){
                    if (mouse->button == Mouse::Button::Left){
                        Vector2f mousePos=window.mapPixelToCoords(mouse->position);
                        if (levelCompleted){
                            btnMenu.pressed(mousePos);
                            btnRetry.pressed(mousePos);
                            if (levelNumb<5)
                                btnNext.pressed(mousePos);
                        }
                        else if (isGameOver){
                            btnMenuPause.pressed(mousePos);
                            btnRestartPause.pressed(mousePos);
                        }
                    }
                }
            }

#else
            if (levelCompleted || isGameOver){
                if (event.type==Event::MouseButtonPressed){
                    if (event.mouseButton.button==Mouse::Left){
                        Vector2f mousePos=window.mapPixelToCoords(Mouse::getPosition(window));
                        if (levelCompleted){
                            btnMenu.pressed(mousePos);
                            btnRetry.pressed(mousePos);
                            if (levelNumb<5)
                                btnNext.pressed(mousePos);
                        }
                        else if (isGameOver){
                            btnMenuPause.pressed(mousePos);
                            btnRestartPause.pressed(mousePos);
                        }
                    }
                }
            }
#endif

        }

        if(!isPaused && !isGameOver && !levelCompleted){

            Vector2f prevPos=character.getPosition();
            character.movement();


            if (damageCount>=3 && !isGameOver){
                isGameOver=true;
            }

            for (int i=0; i<level.platforms.size(); i++)
                (*level.platforms[i]).movement();


            for (int i=0; i<level.enemies.size(); i++) {
                (*level.enemies[i]).movement();
            }

            if (character.getPosition().y>900.f) {
                damageCount++;
                health.updateHealth(damageCount);
                character.setPosition(respawn);
                character.direct=1.f;
                character.landing();

                for(int i=0; i<level.platforms.size(); i++)
                    (*level.platforms[i]).reset();

                for (int i=0; i<level.bonuses.size(); i++){
                    (*level.bonuses[i]).onScreen=true;
                }

                for (int i=0; i<level.speedBonuses.size(); i++){
                    (*level.speedBonuses[i]).onScreen=true;
                }

                prevPos=character.getPosition();
                continue;
            }

            FloatRect characterBounds=character.getBounds();
             bool hitSpike = false;
            for (auto& spike : level.spikes) {
#if VERSION==3
                if (characterBounds.findIntersection(spike.getBounds())) { hitSpike = true; break; }
#else
                if (characterBounds.intersects(spike.getBounds())){
                        hitSpike = true;
                        break;}
#endif
            }


            if (hitSpike){
                if (!character.invuln){
                    character.getDamage();
                    damageCount++;
                    health.updateHealth(damageCount);
                }
            }

            for (int i=0; i<level.bonuses.size(); i++){
                if ((*level.bonuses[i]).onScreen) {
#if VERSION==3
                    if (character.getBounds().findIntersection((*level.bonuses[i]).getBounds())) {
#else
                    if (character.getBounds().intersects((*level.bonuses[i]).getBounds())){
#endif
                        (*level.bonuses[i]).onScreen=false;
                        character.activateBonus();
                    }
                }
            }

            for (int i=0; i<level.speedBonuses.size(); i++){
                if ((*level.speedBonuses[i]).onScreen) {
#if VERSION==3
                    if (character.getBounds().findIntersection((*level.speedBonuses[i]).getBounds())) {
#else
                    if (character.getBounds().intersects((*level.speedBonuses[i]).getBounds())){
#endif
                        (*level.speedBonuses[i]).onScreen=false;
                        character.activateSpeedBonus();
                    }
                }
            }


            for (auto* checkpoint: level.checkpoints){
#if VERSION==3
                if (characterBounds.findIntersection(checkpoint->getBounds())){
#else
                if (characterBounds.intersects(checkpoint->getBounds())){
#endif
                    if (checkpoint->activate()) {
                        respawn=checkpoint->getPosition();
                    }
                }
            }


            for (int i=0; i<level.coins.size(); i++) {
                if ((*level.coins[i]).onScreen) {
                    (*level.coins[i]).animation();
#if VERSION==3
        if(characterBounds.findIntersection(level.coins[i]->getBounds())){
#else
        if (characterBounds.intersects((*level.coins[i]).getBounds())){
#endif

                        (*level.coins[i]).onScreen=false;
                        countCoins++;
                        moneyText.setString("x " + to_string(countCoins));
                    }
                }
            }

            for (int i=0; i<level.keys.size(); i++){
                               if ((*level.keys[i]).onScreen){
               #if VERSION==3
        if (characterBounds.findIntersection(level.keys[i]->getBounds())) {
               #else
            if (characterBounds.intersects((*level.keys[i]).getBounds())) {
               #endif
                    (*level.keys[i]).onScreen=false;
                    hasKey=true;
                        }
                }
        }



            for (int i=0; i<level.enemies.size(); i++) {
#if VERSION==3
                if (characterBounds.findIntersection(level.enemies[i]->getBounds())){
#else
                if (characterBounds.intersects(level.enemies[i]->getBounds())){
#endif
                    if (!character.invuln) {
                        character.getDamage();
                        damageCount++;
                        health.updateHealth(damageCount);
                    }
                }
            }


            for(int i=0; i<level.maths.size(); i++){
                if((*level.maths[i]).activation(characterBounds)){
                    showMathMenu=true;
                }

                if(!(*level.maths[i]).isSolved){
#if VERSION == 3
                    if (characterBounds.findIntersection((*level.maths[i]).getWallBounds())){
#else
                    if (characterBounds.intersects((*level.maths[i]).getWallBounds())){
#endif
                        if(character.direct>0)
                            character.setPosition({character.getPosition().x-5.f, character.getPosition().y});
                        else
                            character.setPosition({character.getPosition().x+5.f, character.getPosition().y});
                    }
                }
            }

            if (showMathTask){

                extraTimeText.setString("x "+to_string(extraTime));

                float elapsed=mathTimer.getElapsedTime().asSeconds();
                float remain=mathLimit-elapsed;

                if (remain<0.f){
                    remain=0.f;
                }

                int minutes=(int)(remain/60);
                int seconds=(int)(remain)%60;

                string secStr;
                if(seconds<10){
                    secStr="0"+to_string(seconds);
                }
                else{
                    secStr=to_string(seconds);
                }

                timerText.setString(to_string(minutes)+ ":" +secStr);

                if (remain<=10.f){
                    timerText.setFillColor(Color(204, 0, 0));
                }
                else{
                    timerText.setFillColor(Color::Black);
                }


                if (remain<=0.f){
                    damageCount++;
                    health.updateHealth(damageCount);

                    for (int i=0; i<level.maths.size(); i++) {
                        if ((*level.maths[i]).activation(character.getBounds())) {
                            (*level.maths[i]).isSolved=true;
                        }
                    }

                    showMathTask=false;
                    showMathMenu=false;
                    userInput="";
                    inputText.setString("");
                }
            }



            if (characterBounds.contains(level.levelEnd.getPosition()) && !levelCompleted){
                levelCompleted=true;

                if (levelNumb + 1 > unlockedLevel) {
                        unlockedLevel = levelNumb + 1;
                }

                totalCoins+=countCoins;

                if(countCoins==level.coins.size()+coinsForMath){
                    totalCoins+=10;
                    coinsBonusText.setString("All coins bonus: +10");
                }
                else{
                    coinsBonusText.setString("All coins bonus: --");
                }


                if(damageCount==0){
                    totalCoins+=10;
                    hpBonusText.setString("Full HP bonus: +10");
                }
                else{
                    hpBonusText.setString("Full HP bonus: --");
                }

                collectedText.setString("Collected coins: " + to_string(countCoins));
                totalText.setString("Total coins: " + to_string(totalCoins));
                countCoins=0;
            }



                bool onPlatform=false;

                for (int i=0; i<level.platforms.size(); i++) {
                    FloatRect platfBounds=(*level.platforms[i]).getBounds();

#if VERSION==3
                    if (characterBounds.findIntersection(platfBounds)) {
                        if ((*level.platforms[i]).isBroken()) continue;
                        if (character.dy >= 0.f && (prevPos.y + characterBounds.size.y / 2.f) <= platfBounds.position.y + 5.f) {
                            float pos_y = platfBounds.position.y - (characterBounds.size.y / 2.f);
                            character.setPosition({character.getPosition().x, pos_y});
                            character.landing();
                            onPlatform = true;
                            (*level.platforms[i]).onStepped();
                            character.move((*level.platforms[i]).getSpeed());
                        }
                        else if (character.dy < 0.f && (prevPos.y - characterBounds.size.y / 2.f) >= (platfBounds.position.y + platfBounds.size.y - 5.f)) {
                            character.setPosition({character.getPosition().x, prevPos.y});
                            character.dy = 0.f;
                        }
                        else {
                            if (prevPos.x < platfBounds.position.x) character.setPosition({platfBounds.position.x - characterBounds.size.x / 2.f, character.getPosition().y});
                            else if (prevPos.x > platfBounds.position.x + platfBounds.size.x) character.setPosition({platfBounds.position.x + platfBounds.size.x + characterBounds.size.x / 2.f, character.getPosition().y});
                        }
                    }
#else
                    if (characterBounds.intersects(platfBounds)) {
                        if ((*level.platforms[i]).isBroken())
                            continue;
                        if (character.dy >= 0.f && (prevPos.y + characterBounds.height / 2.f) <= platfBounds.top + 5.f) {
                            float pos_y = platfBounds.top - (characterBounds.height / 2.f);
                            character.setPosition(character.getPosition().x, pos_y);
                            character.landing();
                            onPlatform = true;
                            (*level.platforms[i]).onStepped();
                            character.move((*level.platforms[i]).getSpeed());
                        }
                        else if (character.dy < 0.f && (prevPos.y - characterBounds.height / 2.f) >= (platfBounds.top + platfBounds.height - 5.f)) {
                            character.setPosition(character.getPosition().x, prevPos.y);
                            character.dy = 0.f;
                        }
                        else {
                            if (prevPos.x < platfBounds.left) character.setPosition(platfBounds.left - characterBounds.width / 2.f, character.getPosition().y);
                            else if (prevPos.x > platfBounds.left + platfBounds.width) character.setPosition(platfBounds.left + platfBounds.width + characterBounds.width / 2.f, character.getPosition().y);
                        }
                    }
#endif
                }

                if (!onPlatform) character.isJump=true;

                for (int i=0; i<level.locks.size(); i++) {
                                   if (!(*level.locks[i]).isOpen){
                                       FloatRect lockBounds=(*level.locks[i]).getBounds();

               #if VERSION==3
                                       bool isIntersecting = characterBounds.findIntersection(lockBounds).has_value();
                                       float charW = characterBounds.size.x;
                                       float charH = characterBounds.size.y;
               #else
                                       bool isIntersecting=characterBounds.intersects(lockBounds);
                                       float charW=characterBounds.width;
                                       float charH=characterBounds.height;
               #endif

                                       if (isIntersecting){

                                           if (hasKey) {
                                               (*level.locks[i]).isOpen=true;
                                               hasKey=false;
                                               continue;
                                           }

                                           float prevBottom=prevPos.y+charH/2.f;
                                           float prevTop=prevPos.y-charH/2.f;

#if VERSION==3
            if (character.dy>=0.f && prevBottom <= lockBounds.position.y + 5.f){
                character.setPosition({character.getPosition().x, lockBounds.position.y - charH/2.f});
                                                   character.landing();
                                               }
                                               else if(character.dy < 0.f && prevTop >= lockBounds.position.y + lockBounds.size.y - 5.f) {
                                                   character.setPosition({character.getPosition().x, lockBounds.position.y + lockBounds.size.y + charH / 2.f});
                                                   character.dy = 0.f;
                                               }
                                               else{
                                                   if(prevPos.x < lockBounds.position.x)
                                                       character.setPosition({lockBounds.position.x - charW/2.f, character.getPosition().y});
                                                   else
                                                       character.setPosition({lockBounds.position.x + lockBounds.size.x + charW/2.f, character.getPosition().y});
                                               }
#else
                                               if (character.dy>=0.f && prevBottom <= lockBounds.top + 5.f){
                                                   character.setPosition({character.getPosition().x, lockBounds.top - charH/2.f});
                                                   character.landing();
                                               }
                                               else if(character.dy < 0.f && prevTop >= lockBounds.top + lockBounds.height - 5.f) {
                                                   character.setPosition({character.getPosition().x, lockBounds.top + lockBounds.height + charH / 2.f});
                                                   character.dy = 0.f;
                                               }
                                               else{
                                                   if(prevPos.x < lockBounds.left)
                                                       character.setPosition({lockBounds.left - charW/2.f, character.getPosition().y});
                                                   else
                                                       character.setPosition({lockBounds.left + lockBounds.width + charW/2.f, character.getPosition().y});
                                               }
#endif

                                       }
                                   }
                               }
        }

            float cameraX=character.getPosition().x +250.f;
            if (cameraX<750.f) cameraX=750.f;
            if (cameraX > level.levelWidth - 750.f) {
                cameraX = level.levelWidth - 750.f;
            }
            view.setCenter({cameraX, 450.f});

            window.clear();
            window.setView(view);

            window.draw(backk);
            level.drawBackground(window);

            for (int i=0; i<level.platforms.size(); i++) window.draw(*level.platforms[i]);

            for (auto& spike : level.spikes)
                window.draw(spike);

            for (auto* i: level.checkpoints){
                window.draw(*i);

            }

            for (int i=0; i<level.coins.size(); i++) {
                window.draw(*level.coins[i]);
            }

            for (int i=0; i<level.enemies.size(); i++) {
                window.draw(*level.enemies[i]);
            }

            for (int i=0; i<level.keys.size(); i++){
                window.draw(*level.keys[i]);
            }

            for (int i=0; i<level.locks.size(); i++){
                    if(!hasKey){
                        window.draw(*level.locks[i]);
                                }
            }


            for (int i=0; i<level.bonuses.size(); i++) {
                window.draw(*level.bonuses[i]);
            }

            for (int i=0; i<level.speedBonuses.size(); i++){
                window.draw(*level.speedBonuses[i]);
            }


            window.draw(level.levelEnd);
            for (int i=0; i<level.locks.size(); i++){
                window.draw(*level.locks[i]);
            }


            for (int i=0; i<level.maths.size(); i++){
                window.draw(*level.maths[i]);
            }

            window.draw(character);


            window.setView(view2);
            window.draw(health);
            window.draw(moneySprite);
            window.draw(moneyText);

            if (hasKey){
                (*level.keys[0]).drawInv(window);
                }

            extraLifeText.setString("x " + to_string(extraLives));
            window.draw(lifeBonusBtn);
            window.draw(extraLifeText);

            window.draw(pauseBtn);
            if(isPaused){
                window.draw(pausePanel);
                window.draw(btnResume);
                window.draw(btnRestartPause);
                window.draw(btnMenuPause);
            }


            if (levelCompleted) {
                window.draw(winPanel);
                window.draw(winText);
                window.draw(btnMenu);
                window.draw(btnRetry);
                if (levelNumb<5){
                    window.draw(btnNext);
                }
                window.draw(collectedText);
                window.draw(hpBonusText);
                window.draw(coinsBonusText);
                window.draw(totalText);
            }

            if (isGameOver){
                window.draw(losePanel);
                window.draw(loseText);
                window.draw(btnMenuPause);
                window.draw(btnRestartPause);
            }



            if (showMathMenu){
                window.draw(mathWindow);
                window.draw(difText);
                window.draw(btnEasy);
                window.draw(btnMed);
                window.draw(btnHard);
            }

            if (showMathTask){
                window.draw(mathWindow);
                window.draw(*currentTask);
                window.draw(input);
                window.draw(timerText);
                window.draw(inputText);
                window.draw(timeBonusBtn);
                window.draw(extraTimeText);
            }


            window.display();
    }

    if (returnToMenu) {
        goToLevels = true;
    }

    level.clearLevel();
    }

    return 0;
}
