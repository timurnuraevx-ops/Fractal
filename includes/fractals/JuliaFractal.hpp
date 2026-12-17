#pragma once
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class JuliaFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    double re_c;
    double im_c;
    JuliaFractal(const FractalSpec&);
};