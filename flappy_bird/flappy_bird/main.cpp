//
//  main.cpp
//  flappy_bird
//
//  Created by Owen Habkirk on 5/11/26.
//

#include <SFML/Graphics.hpp>
#include <iostream>
#include <random>
#include <string>

enum game_state_enum {
    menu,
    paused,
    alive,
    dead,
    waiting,
};

game_state_enum game_state = menu;
game_state_enum last_game_state = menu;

float bird_velocity = 0.f;
float jump_strength = -50.f;
float gravity = 140.f;
float jump_position = 0.f;
int score = 0;
int high_score = 0;
int last_score = 0;
int last_high_score = 0;
bool bird_moved = false;
bool show_hitboxes = false;
bool play_button_pressed = false;

int random_pipe_y() {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dist(70, 300);

    return dist(gen);
}

class base {
protected:
    sf::Texture texture;
    sf::Sprite sprite;

public:
    base() : sprite(texture) {}

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }

    float get_y() {
        return sprite.getPosition().y;
    }

    float get_x() {
        return sprite.getPosition().x;
    }

    void move(float x, float y) {
        sprite.move({x, y});
    }

    void set_position(float x, float y) {
        sprite.setPosition({x, y});
    }
};

class bird : public base {
public:
    bird() {
        if (!texture.loadFromFile("flappy_bird_assests/bird.png")) {
            std::cout << "couldn't load bird texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({150.f, 200.f});
        sprite.setScale({4.f, 4.f});
    }

    void set_rotate_angle(float x) {
        sprite.setRotation(sf::degrees(x));
    }

    sf::FloatRect get_bounds() {
        sf::FloatRect bounds = sprite.getGlobalBounds();
        bounds.position.x += 20;
        bounds.position.y += 35;
        bounds.size.x -= 52;
        bounds.size.y -= 70;

        return bounds;
    }

    void draw_bounds(sf::RenderWindow& window) {
        sf::FloatRect top = get_bounds();
        sf::RectangleShape top_rect;

        top_rect.setPosition(top.position);
        top_rect.setSize(top.size);
        top_rect.setFillColor(sf::Color::Transparent);
        top_rect.setOutlineColor(sf::Color::Red);
        top_rect.setOutlineThickness(2.f);
        window.draw(top_rect);
    }

    void set_rotation(float degrees) {
        sprite.setRotation(sf::degrees(degrees));
    }

    float get_rotation() {
        return sprite.getRotation().asDegrees();
    }
};

class death_screen : public base {
public:
    death_screen() {
        if (!texture.loadFromFile("flappy_bird_assests/death_screen.png")) {
            std::cout << "couldn't load death screen texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({150.f, 75.f});
        sprite.setScale({2.5f, 2.5f});
    }
};

class play_button : public base {
public:
    play_button() {
        if (!texture.loadFromFile("flappy_bird_assests/play_button.png")) {
            std::cout << "couldn't load play button texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({300.f, 300.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }
};

class back_arrow : public base {
public:
    back_arrow() {
        if (!texture.loadFromFile("flappy_bird_assests/back_arrow.png")) {
            std::cout << "couldn't load back arrow texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({175.f, 340.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }
};

class restart_arrow : public base {
public:
    restart_arrow() {
        if (!texture.loadFromFile("flappy_bird_assests/return_arrow.png")) {
            std::cout << "couldn't load restart arrow texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({425.f, 340.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }
};

class pause_button : public base {
public:
    pause_button() {
        if (!texture.loadFromFile("flappy_bird_assests/pause_button.png")) {
            std::cout << "couldn't load pause button texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({20.f, 20.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }

    void change_texture(){
        if (game_state != paused) {
            if (!texture.loadFromFile("flappy_bird_assests/pause_button.png")) {
                std::cout << "couldn't load pause button texture" << std::endl;
            }
        }
        if (game_state == paused) {
            if (!texture.loadFromFile("flappy_bird_assests/resume_button.png")) {
                std::cout << "couldn't load resume button texture" << std::endl;
            }
        }
    }
};

class paused_escape : public base {
public:
    paused_escape() {
        if (!texture.loadFromFile("flappy_bird_assests/paused_escape.png")) {
            std::cout << "couldn't load pause button texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({100.f, 20.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }
};

class paused_restart : public base {
public:
    paused_restart() {
        if (!texture.loadFromFile("flappy_bird_assests/paused_restart.png")) {
            std::cout << "couldn't load pause button texture" << std::endl;
        }

        sprite.setTexture(texture, true);
        sprite.setPosition({180.f, 20.f});
        sprite.setScale({2.f, 2.f});
    }

    sf::FloatRect get_bounds() {
        return sprite.getGlobalBounds();
    }
};

class pipe {
private:
    sf::Sprite top_pipe_sprite;
    sf::Sprite bottom_pipe_sprite;

public:
    bool has_scored = false;

    pipe(float x, float y, const sf::Texture& top_pipe_texture, const sf::Texture& bottom_pipe_texture)
        : top_pipe_sprite(top_pipe_texture), bottom_pipe_sprite(bottom_pipe_texture) {
        top_pipe_sprite.setPosition({x, y - 0 - 310});
        top_pipe_sprite.setScale({3.f, 6.f});

        bottom_pipe_sprite.setPosition({x, y});
        bottom_pipe_sprite.setScale({3.f, 6.f});
    }

    void draw(sf::RenderWindow& window) {
        window.draw(top_pipe_sprite);
        window.draw(bottom_pipe_sprite);
    }

    float get_x() {
        return top_pipe_sprite.getPosition().x;
    }

    void move(float x, float y) {
        top_pipe_sprite.move({x, y});
        bottom_pipe_sprite.move({x, y});
    }

    void set_position(float x, float y) {
        top_pipe_sprite.setPosition({x, y - 320.f});
        bottom_pipe_sprite.setPosition({x, y + 10.f});
        has_scored = false;
    }

    sf::FloatRect get_bottom_bounds() {
        sf::FloatRect bounds = bottom_pipe_sprite.getGlobalBounds();
        bounds.position.x += 36;
        bounds.position.y += 230;
        bounds.size.x -= 70;
        bounds.size.y -= 222;

        return bounds;
    }

    sf::FloatRect get_top_bounds() {
        sf::FloatRect bounds = top_pipe_sprite.getGlobalBounds();
        bounds.position.x += 36;
        bounds.size.x -= 70;
        bounds.size.y -= 230;

        return bounds;
    }

    void draw_bounds(sf::RenderWindow& window) {
        sf::FloatRect top = get_top_bounds();
        sf::RectangleShape top_rect;

        top_rect.setPosition(top.position);
        top_rect.setSize(top.size);
        top_rect.setFillColor(sf::Color::Transparent);
        top_rect.setOutlineColor(sf::Color::Blue);
        top_rect.setOutlineThickness(2.f);

        sf::FloatRect bottom = get_bottom_bounds();
        sf::RectangleShape bottom_rect;

        bottom_rect.setPosition(bottom.position);
        bottom_rect.setSize(bottom.size);
        bottom_rect.setFillColor(sf::Color::Transparent);
        bottom_rect.setOutlineColor(sf::Color::Blue);
        bottom_rect.setOutlineThickness(2.f);

        window.draw(top_rect);
        window.draw(bottom_rect);
    }
};

class background {
private:
    sf::Texture background_texture;
    sf::Sprite background_sprite;

public:
    background() : background_sprite(background_texture) {
        if (!background_texture.loadFromFile("flappy_bird_assests/background.jpg")) {
            std::cout << "couldn't load background image" << std::endl;
        }

        background_sprite.setTexture(background_texture, true);
        background_sprite.setScale({
            800.f / background_texture.getSize().x,
            600.f / background_texture.getSize().y,
        });
    }

    void draw(sf::RenderWindow& window) {
        window.draw(background_sprite);
    }
};

class font {
private:
    sf::Font font_style;
    sf::Text score_text;
    bool should_center;
    float center_x;
    float center_y;

    void center_text() {
        if (!should_center) {
            return;
        }

        sf::FloatRect bounds = score_text.getLocalBounds();
        score_text.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f,
        });
        score_text.setPosition({center_x, center_y});
    }

public:
    font(float x, float y, unsigned int size, bool center = false)
        : score_text(font_style), should_center(center), center_x(x), center_y(y) {
        if (!font_style.openFromFile("flappy_bird_assests/flappy_font/04B_19__.TTF")) {
            std::cout << "failed to load font" << std::endl;
        }

        score_text.setCharacterSize(size);
        score_text.setPosition({x, y});
        score_text.setFillColor(sf::Color::White);
        score_text.setOutlineColor(sf::Color::Black);
        score_text.setOutlineThickness(4.f);
        center_text();
    }

    void draw(sf::RenderWindow& window) {
        window.draw(score_text);
    }

    void set_string(const std::string& value) {
        score_text.setString(value);
        center_text();
    }

    void set_size(unsigned int size) {
        score_text.setCharacterSize(size);
        center_text();
    }
};

void death_animation(bird& entity, float delta_time) {
    entity.set_rotation(90);
    entity.move(0, 150.f * delta_time);

    if (score > high_score) {
        high_score = score;
    }
}

float calculate_rotation(bird& bird) {
    if (bird.get_y() < jump_position) {
        return -15.f;
    }

    return bird_velocity / 3.f;
}

void restart(bird& bird, pipe& pipe1, pipe& pipe2) {
    bird.set_position(150.f, 200.f);
    bird.set_rotation(0.f);
    pipe1.set_position(400.f, random_pipe_y());
    pipe2.set_position(800.f, random_pipe_y());

    score = 0;
    bird_velocity = 0.f;
    bird_moved = false;
    game_state = waiting;
    last_score = 0;
}

void game_loop(pipe& pipe1, pipe& pipe2, bird& bird, float delta_time) {
    if (game_state != alive) {
        return;
    }

    pipe1.move(-250.f * delta_time, 0.f);
    pipe2.move(-250.f * delta_time, 0.f);
    bird.set_rotate_angle(calculate_rotation(bird));

    bird_velocity += gravity * delta_time;
    bird.move(0.f, bird_velocity * delta_time * 10.f);
}

void collision_check(pipe& pipe1, pipe& pipe2, bird& bird) {
    bool hit_pipe = bird.get_bounds().findIntersection(pipe1.get_top_bounds()) ||
        bird.get_bounds().findIntersection(pipe1.get_bottom_bounds()) ||
        bird.get_bounds().findIntersection(pipe2.get_top_bounds()) ||
        bird.get_bounds().findIntersection(pipe2.get_bottom_bounds());

    if (!hit_pipe) {
        return;
    }

    if (game_state == alive) {
        score--;
    }

    if (game_state != menu) {
        game_state = dead;
    }
}

void handle_key_press(const sf::Event::KeyPressed& key_pressed, bird& bird, pipe& pipe1, pipe& pipe2) {
    if (key_pressed.code == sf::Keyboard::Key::Space && game_state != dead) {
        if (game_state == alive) {
            bird_velocity = jump_strength;
            jump_position = bird.get_y();
        } else if (game_state != paused) {
            game_state = alive;
        }
    }

    if (key_pressed.code == sf::Keyboard::Key::R) {
        restart(bird, pipe1, pipe2);
    }

    if (key_pressed.code == sf::Keyboard::Key::F1) {
        show_hitboxes = !show_hitboxes;
    }

    if (key_pressed.code == sf::Keyboard::Key::Backspace) {
        game_state = menu;
    }
}

void handle_mouse_press(
    const sf::Event::MouseButtonPressed& mouse_pressed,
    bird& bird,
    pipe& pipe1,
    pipe& pipe2,
    play_button& play_button,
    back_arrow& back_arrow,
    restart_arrow& restart_arrow,
    pause_button& pause_button,
    paused_escape& paused_escape,
    paused_restart& paused_restart
) {
    if (mouse_pressed.button != sf::Mouse::Button::Left) {
        return;
    }

    sf::Vector2f mouse_pos(
        static_cast<float>(mouse_pressed.position.x),
        static_cast<float>(mouse_pressed.position.y)
    );

    if (play_button.get_bounds().contains(mouse_pos) && game_state == menu) {
        game_state = waiting;
        restart(bird, pipe1, pipe2);
    }

    if (back_arrow.get_bounds().contains(mouse_pos) && game_state == dead) {
        game_state = menu;
    }

    if (restart_arrow.get_bounds().contains(mouse_pos) && game_state == dead) {
        restart(bird, pipe1, pipe2);
    }

    if(pause_button.get_bounds().contains(mouse_pos) && (game_state == alive or game_state == paused)) {
        if (game_state != paused) {
            game_state = paused;
        } else {
            game_state = alive;
        }
    }
    if(paused_escape.get_bounds().contains(mouse_pos) && game_state == paused) {
        game_state = menu;
    }

    if (paused_restart.get_bounds().contains(mouse_pos) && game_state == paused) {
        restart(bird, pipe1, pipe2);
    }
}

void update_score(pipe& pipe1, pipe& pipe2, bird& bird) {
    if (pipe1.get_x() < bird.get_x() && !pipe1.has_scored) {
        score++;
        pipe1.has_scored = true;
    }

    if (pipe2.get_x() < bird.get_x() && !pipe2.has_scored) {
        score++;
        pipe2.has_scored = true;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Flappy Bird");
    window.setKeyRepeatEnabled(false);

    sf::Texture top_pipe_texture;
    sf::Texture bottom_pipe_texture;

    if (!top_pipe_texture.loadFromFile("flappy_bird_assests/pipe.png")) {
        std::cout << "couldn't load top pipe texture" << std::endl;
    }

    if (!bottom_pipe_texture.loadFromFile("flappy_bird_assests/bottome_pipe.png")) {
        std::cout << "couldn't load bottom pipe texture" << std::endl;
    }

    bird bird;
    pipe pipe1(400.f, random_pipe_y(), top_pipe_texture, bottom_pipe_texture);
    pipe pipe2(800.f, random_pipe_y(), top_pipe_texture, bottom_pipe_texture);
    background background;
    font score_font(400.f, 90.f, 80, true);
    sf::Clock clock;
    death_screen death_screen;
    font ds_score(435.f, 175.f, 35);
    font ds_high_score(435.f, 270.f, 35);
    font flappy_bird_logo(400.f, 100.f, 80, true);
    play_button play_button;
    back_arrow back_arrow;
    restart_arrow restart_arrow;
    pause_button pause_button;
    paused_escape paused_escape;
    paused_restart paused_restart;

    while (window.isOpen()) {
        float delta_time = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* key_pressed = event->getIf<sf::Event::KeyPressed>()) {
                handle_key_press(*key_pressed, bird, pipe1, pipe2);
            }

            if (const auto* mouse_pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                handle_mouse_press(*mouse_pressed, bird, pipe1, pipe2, play_button, back_arrow, restart_arrow, pause_button, paused_escape, paused_restart);
            }
        }

        if (bird.get_y() >= 500.f && game_state != menu) {
            game_state = dead;
        }

        if (game_state == alive) {
            collision_check(pipe1, pipe2, bird);
        }

        game_loop(pipe1, pipe2, bird, delta_time);

        if (pipe1.get_x() <= 0.f) {
            pipe1.set_position(800.f, random_pipe_y());
        }

        if (pipe2.get_x() <= 0.f) {
            pipe2.set_position(800.f, random_pipe_y());
        }

        update_score(pipe1, pipe2, bird);

        if (game_state == dead && bird.get_y() < 500.f) {
            if (!bird_moved) {
                bird.move(100.f, 0.f);
                bird_moved = true;
            }

            death_animation(bird, delta_time);
        }

        if (game_state == waiting) {
            score_font.set_string("PRESS SPACE TO START");
            score_font.set_size(60);
            //last_game_state = waiting;
        }

        if (game_state == alive) {
            score_font.set_string(std::to_string(score));
            score_font.set_size(100);
            //last_game_state = game_state;
        }

        if (score > last_score) {
            ds_score.set_string(std::to_string(score));
            last_score = score;
        }

        if (high_score > last_high_score) {
            ds_high_score.set_string(std::to_string(high_score));
            last_high_score = high_score;
        }

        if (score > high_score) {
            high_score = score;
        }

        flappy_bird_logo.set_string("FLAPPY BIRD");

        window.clear(sf::Color::White);
        background.draw(window);

        if (game_state != menu) {
            bird.draw(window);
            pipe1.draw(window);
            pipe2.draw(window);
        }

        if (game_state != menu && game_state != dead) {
            score_font.draw(window);
        }

        if (game_state != menu && game_state != dead && game_state != waiting) {
            pause_button.draw(window);
        }

        if (game_state == menu) {
            play_button.draw(window);
            flappy_bird_logo.draw(window);
        }

        if (show_hitboxes && game_state != menu) {
            bird.draw_bounds(window);
            pipe1.draw_bounds(window);
            pipe2.draw_bounds(window);
        }

        if (game_state == dead && bird.get_y() >= 500.f) {
            death_screen.draw(window);
            ds_score.draw(window);
            ds_high_score.draw(window);
            back_arrow.draw(window);
            restart_arrow.draw(window);
        }

        if (game_state == paused) {
            score_font.set_string("PAUSED");
            score_font.set_size(90);
            paused_escape.draw(window);
            paused_restart.draw(window);
        }
        if (last_game_state != game_state) {
            pause_button.change_texture();
            last_game_state = game_state;
        }

        window.display();
    }

    return 0;
}
