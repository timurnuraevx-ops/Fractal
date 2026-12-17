#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"
#include "PhoenixFractal.hpp"

PhoenixFractal::PhoenixFractal(const FractalSpec& spec) 
    : Fractal(spec), re_c(spec.re_c), im_c(spec.im_c),
    re_p(spec.re_p), im_p(spec.im_p) {
}

void PhoenixFractal::OneThreadBuildFractal_(int id) {
    for (int i = id; i < height * width; i += threads_num) {
        int x_index = i % width - width / 2;
        int y_index = i / width - height / 2;
        double x = x_center + static_cast<double>(x_index) * scale;
        double y = y_center - static_cast<double>(y_index) * scale;
        window[i].re = x;
        window[i].im = y;
        window[i].max_iter = spec_.max_iter;
        window[i].PhoenixBuildCell(re_c, im_c, re_p, im_p);
    }
}