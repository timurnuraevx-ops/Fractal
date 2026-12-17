#pragma once
#include "Cell.hpp"
#include "FractalSpec.hpp"
#include "FractalType.hpp"

class Fractal {
  protected:
    FractalSpec spec_;
    virtual void OneThreadBuildFractal_(int) = 0;
    Fractal(const FractalSpec&);

  public:
    virtual ~Fractal() = default;
    double scale;
    int height;
    int width;
    double x_center;
    double y_center;
    int threads_num;
    std::vector<Cell> window;
    void BuildFractal();
    void SetMaxIter(int);
};