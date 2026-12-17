#pragma once
#include <vector>
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class TricornFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    TricornFractal(const FractalSpec&);
};