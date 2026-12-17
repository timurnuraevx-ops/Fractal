#include <SFML/Graphics.hpp>
#include <cmath>
#include <thread>
#include <iostream>
#include "FractalSpec.hpp"
#include "MandelbrotFractal.hpp"
#include "Cell.hpp"
#include "BurnShipFractal.hpp"
#include "JuliaFractal.hpp"
#include "Renderer.hpp"

int main() {
    FractalSpec spec;
    LoadSpec load_spec("../config/config.json");
    load_spec.load_spec(spec);

    Renderer render(spec);
    render.RunAnimation();
    return 0;
}