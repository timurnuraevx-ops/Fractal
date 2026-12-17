#pragma once
#include <vector>
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class MandelbrotFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    MandelbrotFractal(const FractalSpec&);
};