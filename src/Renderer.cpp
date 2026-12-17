#include <SFML/Graphics.hpp>
#include <cmath>
#include <thread>
#include <stdexcept>
#include <iostream>
#include "FractalSpec.hpp"
#include "Fractal.hpp"
#include "Renderer.hpp"
#include "Cell.hpp"
#include "FractalType.hpp"
#include "JuliaFractal.hpp"
#include "BurnShipFractal.hpp"
#include "MandelbrotFractal.hpp"
#include "TricornFractal.hpp"
#include "ComputingType.hpp"
#include "PhoenixFractal.hpp"
#include "NovaFractal.hpp"

struct SplitDouble {
    float hi;
    float lo;
    explicit SplitDouble(double num) {
        lo = static_cast<float>(num);
        hi = num - static_cast<double>(lo);
        hi = static_cast<float>(hi);
    }
};

std::string Renderer::GetFragFileName(const FractalSpec& spec) {
    if (spec_.fractal_type == FractalType::Julia) {
        return "../src/frags/julia.frag";
    } else if (spec_.fractal_type == FractalType::Mandelbrot) {
        return "../src/frags/mandelbrot.frag";
    } else if (spec_.fractal_type == FractalType::BurnShip) {
        return "../src/frags/burnship.frag";
    } else if (spec_.fractal_type == FractalType::Tricorn) {
        return "../src/frags/tricorn.frag";
    } else if (spec_.fractal_type == FractalType::Phoenix) {
        return "../src/frags/phoenix.frag";
    } else if (spec_.fractal_type == FractalType::Nova) {
        return "../src/frags/nova.frag";
    } else {
        throw std::runtime_error("Incorrect type of fractal");
    }
}

Renderer::Renderer(const FractalSpec& spec) 
                    : spec_(spec), width(spec.width), height(spec.height), threads_num(spec.threads_num),
                    image_({static_cast<unsigned>(spec.width), static_cast<unsigned>(spec.height)}, sf::Color::Black), 
                    texture_(image_), sprite_(texture_), is_pressed(false), up_to_date(false), high_quality(true),
                    quad_({static_cast<float>(spec_.width), static_cast<float>(spec_.height)}),
                    render_texture_({spec_.width, spec_.height}) {
    if (spec_.fractal_type == FractalType::Julia) {
        fractal = std::make_unique<JuliaFractal>(spec_);
    } else if (spec_.fractal_type == FractalType::Mandelbrot) {
        fractal = std::make_unique<MandelbrotFractal>(spec_);
    } else if (spec_.fractal_type == FractalType::BurnShip) {
        fractal = std::make_unique<BurnShipFractal>(spec_);
    } else if (spec_.fractal_type == FractalType::Tricorn) {
        fractal = std::make_unique<TricornFractal>(spec_);
    } else if (spec_.fractal_type == FractalType::Phoenix) {
        fractal = std::make_unique<PhoenixFractal>(spec_);
    } else if (spec_.fractal_type == FractalType::Nova) {
        fractal = std::make_unique<NovaFractal>(spec_);
    }
    if (spec_.computing_type == ComputingType::GPU) {
        if (!shader_.loadFromFile(
        GetFragFileName(spec_),
            sf::Shader::Type::Fragment)) {
            throw std::runtime_error("Shader loading failed");
        }
        sprite_ = sf::Sprite(render_texture_.getTexture());
    }
    fractal->BuildFractal();
}

void Renderer::ChooseNovaColor(int x) {
    Cell& cell = fractal->window[x];
    int id = cell.pool_id;
    if (id == -1) {
        image_.setPixel({static_cast<unsigned>(x % width),
                        static_cast<unsigned>(x / width)},
                        sf::Color::Black);
        return;
    }
    int R = 0;
    int G = 0;
    int B = 0;

    auto* nova = dynamic_cast<NovaFractal*>(fractal.get());
    double brightness = 0.35 + 0.65 * std::exp(-0.7 * cell.iter / nova->aver_iter[id]);
    if (id == 0) {
        R = 195 * brightness;
        G = 119 * brightness;
        B = 117 * brightness;
    } else if (id == 1) {
        R = 131 * brightness;
        G = 168 * brightness;
        B = 139 * brightness;
    } else if (id == 2) {
        R = 120 * brightness;
        G = 142 * brightness;
        B = 195 * brightness;
    }
    image_.setPixel(
        {static_cast<unsigned>(x % width), 
        static_cast<unsigned>(x / width)}, 
        sf::Color(R, G, B));
}

void Renderer::ChooseColorPixel(int x) {
    Cell& cell = fractal->window[x];
    if (cell.iter == spec_.max_iter) {
        image_.setPixel({static_cast<unsigned>(x % width),
                        static_cast<unsigned>(x / width)},
                        sf::Color::Black);
        return;
    }
    double nu = static_cast<double>(cell.iter) + 1 - std::log2(std::log2(cell.mod_z) / 2.0);
    int R = static_cast<int>(127.5 + 127.5 * std::cos(nu * 0.35));
    int G = static_cast<int>(127.5 + 127.5 * std::cos(nu * 0.35 + 2));
    int B = static_cast<int>(127.5 + 127.5 * std::cos(nu * 0.35 + 4));
    image_.setPixel(
        {static_cast<unsigned>(x % width), 
        static_cast<unsigned>(x / width)}, 
        sf::Color(R, G, B));
}

void Renderer::Move(double new_x, double new_y) {
    double delta_x = new_x - mouse_position_.x;
    double delta_y = new_y - mouse_position_.y;
    fractal->x_center -= delta_x * fractal->scale;
    fractal->y_center += delta_y * fractal->scale;
}

void Renderer::MoveInterraction(const std::optional<sf::Event> event) {
    double new_x = 0;
    double new_y = 0;
    if (const auto* released = event->getIf<sf::Event::MouseButtonReleased>()) {
        clock_.restart();
        high_quality = false;
        is_pressed = false;
    }
    if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
        is_pressed = true;
        mouse_position_ = pressed->position;
    }
    if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
        if (is_pressed) {
            new_x = moved->position.x;
            new_y = moved->position.y;
            Move(new_x, new_y);
            mouse_position_ = moved->position;
            up_to_date = false;
        }
    }
}

void Renderer::Zoom(double delta, int x, int y) {
    double new_x_center = fractal->x_center + (x - width / 2) * 
                (fractal->scale - fractal->scale * std::pow(0.9, delta));
    double new_y_center = fractal->y_center - (y - height / 2) * 
                (fractal->scale - fractal->scale * std::pow(0.9, delta));
    fractal->scale = fractal->scale * std::pow(0.9, delta);
    fractal->x_center = new_x_center;
    fractal->y_center = new_y_center;
}

void Renderer::ZoomInteraction(const std::optional<sf::Event> event) {
    double delta = 0;
    if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
        clock_.restart();
        high_quality = false;
        if (wheel->wheel == sf::Mouse::Wheel::Vertical) {
            delta = wheel->delta;
            up_to_date = false;
            Zoom(delta, wheel->position.x, wheel->position.y);
        }
    }
}

void Renderer::SetA() {
    if (spec_.fractal_type != FractalType::Phoenix) {
        return;
    }
    clock_.restart();
    high_quality = false;
    auto* phoenix = dynamic_cast<PhoenixFractal*>(fractal.get());
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        phoenix->im_p += 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        phoenix->im_p -= 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        phoenix->re_p += 0.1;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        phoenix->re_p -= 0.1;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        phoenix->im_c += 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        phoenix->im_c -= 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        phoenix->re_c += 0.1;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        phoenix->re_c -= 0.1;
        up_to_date = false;
    }
}

void Renderer::JuliaSetC() {
    if (spec_.fractal_type != FractalType::Julia) {
        return;
    }
    clock_.restart();
    high_quality = false;
    auto* julia = dynamic_cast<JuliaFractal*>(fractal.get());
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        julia->im_c += 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        julia->im_c -= 0.01;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        julia->re_c += 0.1;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        julia->re_c -= 0.1;
        up_to_date = false;
    }
}

void Renderer::NovaSetC() {
    if (spec_.fractal_type != FractalType::Nova) {
        return;
    }
    clock_.restart();
    high_quality = false;
    auto* nova = dynamic_cast<NovaFractal*>(fractal.get());
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        nova->im_p += 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        nova->im_p -= 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        nova->re_p += 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        nova->re_p -= 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        nova->im_c += 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        nova->im_c -= 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        nova->re_c += 0.005;
        up_to_date = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        nova->re_c -= 0.005;
        up_to_date = false;
    }
    if (!up_to_date) {
        nova->FindRoots();
    }
}

void Renderer::OneThreadColorizeFrame_(int id) {
    if (spec_.fractal_type == FractalType::Nova) {
        for (int i = id; i < width * height; i += threads_num) {
            Renderer::ChooseNovaColor(i);
        }
        return;
    }
    for (int i = id; i < width * height; i += threads_num) {
        Renderer::ChooseColorPixel(i);
    }
}

void Renderer::ColorizeFrame() {
    std::vector<std::thread> threads(threads_num);
    if (auto* nova = dynamic_cast<NovaFractal*>(fractal.get())) {
        nova->FindAverIter();
    }
    for (int i = 0; i < threads_num; i++) {
        threads[i] = std::thread(
                    &Renderer::OneThreadColorizeFrame_,
                this,
                i);
    }
    for (int i = 0; i < threads_num; i++) {
        threads[i].join();
    }
    texture_.update(image_);
}

void Renderer::SetUpShader() {
    shader_.setUniform("max_iter", spec_.high_quality_max_iter);
    SplitDouble scale(fractal->scale);
    shader_.setUniform("scale_hi", scale.hi);
    shader_.setUniform("scale_lo", scale.lo);
    SplitDouble x_center(fractal->x_center);
    SplitDouble y_center(fractal->y_center);
    shader_.setUniform("x_center_lo", x_center.lo);
    shader_.setUniform("x_center_hi", x_center.hi);
    shader_.setUniform("y_center_lo", y_center.lo);
    shader_.setUniform("y_center_hi", y_center.hi);
    shader_.setUniform("window", sf::Glsl::Vec2{
        static_cast<float>(width),
        static_cast<float>(height)
    });
    if (auto* julia = dynamic_cast<JuliaFractal*>(fractal.get())) {
        SplitDouble re_c(julia->re_c);
        SplitDouble im_c(julia->im_c);
        shader_.setUniform("re_c_lo", re_c.lo);
        shader_.setUniform("re_c_hi", re_c.hi);
        shader_.setUniform("im_c_lo", im_c.lo);
        shader_.setUniform("im_c_hi", im_c.hi);
    }
    if (auto* phoenix = dynamic_cast<PhoenixFractal*>(fractal.get())) {
        SplitDouble re_p(phoenix->re_p);
        SplitDouble im_p(phoenix->im_p);
        shader_.setUniform("re_p_lo", re_p.lo);
        shader_.setUniform("re_p_hi", re_p.hi);
        shader_.setUniform("im_p_lo", im_p.lo);
        shader_.setUniform("im_p_hi", im_p.hi);
        SplitDouble re_c(phoenix->re_c);
        SplitDouble im_c(phoenix->im_c);
        shader_.setUniform("re_c_lo", re_c.lo);
        shader_.setUniform("re_c_hi", re_c.hi);
        shader_.setUniform("im_c_lo", im_c.lo);
        shader_.setUniform("im_c_hi", im_c.hi);
    }
    if (auto* nova = dynamic_cast<NovaFractal*>(fractal.get())) {
        SplitDouble re_p(nova->re_p);
        SplitDouble im_p(nova->im_p);
        shader_.setUniform("re_p_lo", re_p.lo);
        shader_.setUniform("re_p_hi", re_p.hi);
        shader_.setUniform("im_p_lo", im_p.lo);
        shader_.setUniform("im_p_hi", im_p.hi);
        SplitDouble re_c(nova->re_c);
        SplitDouble im_c(nova->im_c);
        shader_.setUniform("re_c_lo", re_c.lo);
        shader_.setUniform("re_c_hi", re_c.hi);
        shader_.setUniform("im_c_lo", im_c.lo);
        shader_.setUniform("im_c_hi", im_c.hi);
        for (int i = 0; i < 3; i++) {
            SplitDouble re_root(nova->roots[i].real());
            SplitDouble im_root(nova->roots[i].imag());
            shader_.setUniform("re_root" + std::to_string(i + 1) + "_lo", re_root.lo);
            shader_.setUniform("re_root" + std::to_string(i + 1) + "_hi", re_root.hi);
            shader_.setUniform("im_root" + std::to_string(i + 1) + "_lo", im_root.lo);
            shader_.setUniform("im_root" + std::to_string(i + 1) + "_hi", im_root.hi);
        }
    }
}

void Renderer::GPURender() {
    if (!up_to_date) {
        Renderer::SetUpShader();
        render_texture_.clear();
        render_texture_.draw(quad_, &shader_);
        render_texture_.display();
        up_to_date = true;
    }
    window_.draw(sprite_);
}

void Renderer::CPURender() {
    if (up_to_date && !high_quality &&
        clock_.getElapsedTime().asMilliseconds() >= 300) {
        fractal->SetMaxIter(spec_.high_quality_max_iter);
        fractal->BuildFractal();
        Renderer::ColorizeFrame();
        texture_.update(image_);
        high_quality = true;
    } else if (!up_to_date) {
        fractal->SetMaxIter(spec_.max_iter);
        fractal->BuildFractal();
        Renderer::ColorizeFrame();
        texture_.update(image_);
        up_to_date = true;
    }
    window_.draw(sprite_);
}

void Renderer::RunAnimation() {
    window_.create(sf::VideoMode({
        static_cast<unsigned>(width),
        static_cast<unsigned>(height)}),
        "Fractal Explorer");
    window_.setFramerateLimit(30);
    if (spec_.computing_type == ComputingType::CPU) {
        Renderer::ColorizeFrame();
    }
    while (window_.isOpen()) {
        while (const std::optional event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window_.close();
            }
            Renderer::MoveInterraction(event);
            Renderer::ZoomInteraction(event);
        }
        Renderer::JuliaSetC();
        Renderer::NovaSetC();
        Renderer::SetA();
        window_.clear();
        if (spec_.computing_type == ComputingType::GPU) {
            Renderer::GPURender();
        } else if (spec_.computing_type == ComputingType::CPU) {
            Renderer::CPURender();
        }
        window_.display();
    }
}
