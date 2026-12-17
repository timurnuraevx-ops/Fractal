#pragma once
#include <SFML/Graphics.hpp>
#include "FractalSpec.hpp"
#include "Fractal.hpp"

constexpr std::vector<FractalType::FractalType> fractal({
    FractalType::Julia,
    FractalType::Mandelbrot,
    FractalType::Tricorn,
    FractalType::Phoenix,
    FractalType::Nova,
    FractalType::BurnShip
});

class Renderer {
  public:
    int width;
    int height;
    int threads_num;

  private:
    FractalSpec spec_;
    sf::RenderWindow window_;
    sf::Image image_;
    sf::Texture texture_;
    sf::Sprite sprite_;
    sf::Vector2i mouse_position_;
    bool is_pressed;
    bool up_to_date;
    bool high_quality;
    sf::Clock clock_;
    sf::Shader shader_;
    sf::RectangleShape quad_;
    sf::RenderTexture render_texture_;
    void OneThreadColorizeFrame_(int);

  public:
    std::unique_ptr<Fractal> fractal;
    Renderer(const FractalSpec&);
    void ChooseColorPixel(int);
    void Move(double, double);
    void MoveInterraction(const std::optional<sf::Event>);
    void Zoom(double, int, int);
    void ZoomInteraction(const std::optional<sf::Event>);
    void JuliaSetC();
    void ColorizeFrame();
    void SetUpShader();
    void GPURender();
    void CPURender();
    void RunAnimation();
    void SetA();
    void NovaSetC();
    void ChangeType();
    void ChooseNovaColor(int);
    std::string GetFragFileName(const FractalSpec&);
};