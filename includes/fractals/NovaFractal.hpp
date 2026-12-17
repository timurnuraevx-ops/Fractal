#pragma once
#include <complex>
#include <vector>
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class NovaFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    double re_c;
    double im_c;
    double re_p;
    double im_p;
    std::vector<double> aver_iter;
    std::vector<std::complex<double>> roots;
    NovaFractal(const FractalSpec&);
    void FindAverIter();
    void FindRoots();
};