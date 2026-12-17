#include <complex>
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"
#include "NovaFractal.hpp"

NovaFractal::NovaFractal(const FractalSpec& spec) 
    : Fractal(spec), re_c(spec.re_c), im_c(spec.im_c),
    re_p(spec.re_p), im_p(spec.im_p) {
    roots.resize(3);
    aver_iter.resize(3);
}

void NovaFractal::OneThreadBuildFractal_(int id) {
    for (int i = id; i < height * width; i += threads_num) {
        int x_index = i % width - width / 2;
        int y_index = i / width - height / 2;
        double x = x_center + static_cast<double>(x_index) * scale;
        double y = y_center - static_cast<double>(y_index) * scale;
        window[i].re = x;
        window[i].im = y;
        window[i].max_iter = spec_.max_iter;
        window[i].NovaBuildCell(re_c, im_c, re_p, im_p, roots);
    }
}

void NovaFractal::FindRoots() {
    std::complex<double> c(re_c, im_c);
    std::complex<double> a(re_p, im_p);
    if (std::abs(a) < 1e-14) {
        throw std::runtime_error("Nova: alpha is too close to zero");
    }
    std::complex<double> q = 3.0 * c / a;
    std::complex<double> D = 0.25 + q * q * q / 27.0;
    std::complex<double> U = 0.5 + q * q * q / 27.0 + std::sqrt(D);
    std::complex<double> V = 0.5 + q * q * q / 27.0 - std::sqrt(D);

    std::complex<double> A = std::pow(
        std::abs(U) >= std::abs(V) ? U : V,
        1.0 / 3.0
    );

    std::complex<double> omega(-0.5, std::sqrt(3.0) / 2.0);
    if (std::abs(A) < 1e-14) {
        throw std::runtime_error("Cardano: degenerate cube root");
    }
    std::complex<double> B = q * q / (9.0 * A);
    roots[0] = q / 3.0 + A + B;
    roots[1] = q / 3.0 + omega * A + omega * omega * B;
    roots[2] = q / 3.0 + omega * omega * A + omega * B;
}

void NovaFractal::FindAverIter() {
    std::vector<int> cnt(3, 0);
    std::vector<double> aver(3);
    for (int i = 0; i < width * height; i++) {
        if (window[i].pool_id == 0) {
            cnt[0]++;
            aver[0] += window[i].iter;
        } else if (window[i].pool_id == 1) {
            cnt[1]++;
            aver[1] += window[i].iter;
        } else if (window[i].pool_id == 2) {
            cnt[2]++;
            aver[2] += window[i].iter;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (cnt[i] == 0) {
            aver_iter[i] = 0;
        } else {
            aver_iter[i] = aver[i] / cnt[i];
        }
    }
}