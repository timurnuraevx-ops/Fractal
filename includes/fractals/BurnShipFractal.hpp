#pragma once
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "Fractal.hpp"

class BurnShipFractal : public Fractal {
  protected:
    void OneThreadBuildFractal_(int) override;

  public:
    BurnShipFractal(const FractalSpec&);
};