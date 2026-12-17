#pragma once
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class PhoenixFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    double re_c;
    double im_c;
    double re_p;
    double im_p;
    PhoenixFractal(const FractalSpec&);
};