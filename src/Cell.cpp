#include <vector>
#include <cmath>
#include <complex>
#include <complex>
#include "Cell.hpp"

Cell::Cell(const FractalSpec& spec, double re, double im) 
            : spec_(spec), re(re), im(im), max_iter(spec.max_iter) {
}

void Cell::MandelbrotBuildCell() {
    int cnt = 0;
    double mod = 0.0;
    double re_z = 0.0;
    double im_z = 0.0;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        next_re = re_z * re_z - im_z * im_z + re;
        next_im = 2 * re_z * im_z + im;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }
    iter = cnt;
    mod_z = mod;
}

void Cell::BurnShipBuildCell() {
    int cnt = 0;
    double mod = 0.0;
    double re_z = 0.0;
    double im_z = 0.0;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        next_re = re_z * re_z - im_z * im_z + re;
        next_im = std::abs(2 * re_z * im_z) + im;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }
    iter = cnt;
    mod_z = mod;
}

void Cell::JuliaBuildCell(double re_c, double im_c) {
    int cnt = 0;
    double mod = 0.0;
    double re_z = im;
    double im_z = re;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        next_re = re_z * re_z - im_z * im_z + re_c;
        next_im = 2 * re_z * im_z + im_c;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }
    iter = cnt;
    mod_z = mod;
}

void Cell::TricornBuildCell() {
    int cnt = 0;
    double mod = 0.0;
    double re_z = 0.0;
    double im_z = 0.0;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        im_z *= -1;
        next_re = re_z * re_z - im_z * im_z + re;
        next_im = 2 * re_z * im_z + im;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }
    iter = cnt;
    mod_z = mod;
}

void Cell::PhoenixBuildCell(double re_c, double im_c, double re_p, double im_p) {
    int cnt = 0;
    double mod = im * im + re * re;
    double re_z = re;
    double im_z = im;
    double re_prev = 0.0;
    double im_prev = 0.0;
    while (cnt < max_iter && mod < 4.0) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        next_re = re_z * re_z - im_z * im_z + re_c + re_p * re_prev - im_p * im_prev;
        next_im = 2 * re_z * im_z + im_c + im_p * re_prev + im_prev * re_p;
        re_prev = re_z;
        im_prev = im_z;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
    }
    iter = cnt;
    mod_z = mod;
}

void Cell::NovaBuildCell(double re_c, double im_c, double re_p, 
                double im_p, std::vector<std::complex<double>> roots) {
    int cnt = 0;
    double mod = im * im + re * re;
    double re_z = re;
    double im_z = im;
    std::pair<double, double> first_root(roots[0].real(), roots[0].real());
    std::pair<double, double> second_root(roots[1].real(), roots[1].imag());
    std::pair<double, double> third_root(roots[2].real(), roots[2].imag());
    double eps = 1e-12;

    std::complex<double> alpha(re_p, im_p);
    std::vector<bool> attracting(3);
    for (int i = 0; i < 3; i++) {
        std::complex<double> derivative =
                1.0 - alpha / 3.0 - 2.0 * alpha / (3.0 * roots[i] * roots[i] * roots[i]);
        attracting[i] = std::norm(derivative) < 1.0;
    }
    pool_id = -1;
    while (cnt < max_iter && pool_id == -1) {
        double next_im = 0.0;
        double next_re = 0.0;
        cnt++;
        if (im_z * im_z + re_z * re_z < 1e-14) {
            pool_id = -1;
            return;
        }
        double re_quadratic_part = re_p * (re_z * re_z - im_z * im_z) 
            + 2 * re_z * im_z * im_p;
        re_quadratic_part /= 3 * (im_z * im_z + re_z * re_z) * (im_z * im_z + re_z * re_z);
        double im_quadratic_part = im_p * (re_z * re_z - im_z * im_z) 
            - 2 * re_z * im_z * re_p;
        im_quadratic_part /= 3 * (im_z * im_z + re_z * re_z) * (im_z * im_z + re_z * re_z);
        re_quadratic_part;
        next_re = (1 - re_p / 3) * re_z + im_p / 3 * im_z + re_c + re_quadratic_part;
        next_im = (1 - re_p / 3) * im_z - im_p / 3 * re_z + im_c + im_quadratic_part;
        re_z = next_re;
        im_z = next_im;
        mod = re_z * re_z + im_z * im_z;
        for (int k = 0; k < 3; ++k) {
           if (!attracting[k]) {
                continue;
            }

            double dx = re_z - roots[k].real();
            double dy = im_z - roots[k].imag();
        
            if (dx * dx + dy * dy < eps * eps) {
                pool_id = k;
                break;
            }
        }
        if (pool_id != -1) {
            break;
        }
    }
    iter = cnt;
    mod_z = mod;
}