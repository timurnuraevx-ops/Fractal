#include <vector>
#include <thread>
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

Fractal::Fractal(const FractalSpec& spec) 
                : spec_(spec), height(spec.height), width(spec.width), 
                x_center(0.0), y_center(0.0), threads_num(spec.threads_num) {
    window.resize(width * height);
    scale = 4.0 / static_cast<double>(height);
}

void Fractal::BuildFractal() {
    std::vector<std::thread> threads(threads_num);
    for (int i = 0; i < threads_num; i++) {
        threads[i] = std::thread(
            &Fractal::OneThreadBuildFractal_,
            this,
            i);
    }
    for (int i = 0; i < threads_num; i++) {
        threads[i].join();
    }
}

void Fractal::SetMaxIter(int n) {
    spec_.max_iter = n;
}