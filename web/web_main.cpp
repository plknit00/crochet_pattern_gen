#include <emscripten/bind.h>
#include <iostream>
#include <sstream>
#include <string>

#include "circle.h"
#include "rectangle.h"
#include "sphere.h"

namespace {

// Temporarily redirects cout/cerr into a string buffer.
struct CaptureOutput {
  std::ostringstream buffer;
  std::streambuf* old_out;
  std::streambuf* old_err;

  CaptureOutput()
      : old_out(std::cout.rdbuf(buffer.rdbuf())),
        old_err(std::cerr.rdbuf(buffer.rdbuf())) {}
  ~CaptureOutput() {
    std::cout.rdbuf(old_out);
    std::cerr.rdbuf(old_err);
  }
};

}  // namespace

// For circle/sphere: dim1 = diameter, dim2 is ignored.
// For rectangle:     dim1 = length,   dim2 = width.
std::string generate(const std::string& shape, double dim1, double dim2,
                     double yarn_thickness, int knot_type) {
  CaptureOutput capture;

  if (knot_type != 1 && knot_type != 2) {
    std::cout << "Invalid knot type.\n";
  } else if (shape == "circle") {
    pattern::Circle circle;
    if (knot_type == 1)
      circle.single_crochet_dim(dim1, yarn_thickness);
    else
      circle.half_double_crochet_dim(dim1, yarn_thickness);
  } else if (shape == "sphere") {
    pattern::Sphere sphere;
    if (knot_type == 1)
      sphere.single_crochet_dim(dim1, yarn_thickness);
    else
      sphere.half_double_crochet_dim(dim1, yarn_thickness);
  } else if (shape == "rectangle") {
    pattern::Rectangle rectangle;
    if (knot_type == 1)
      rectangle.single_crochet_dim(dim1, dim2, yarn_thickness);
    else
      rectangle.half_double_crochet_dim(dim1, dim2, yarn_thickness);
  } else {
    std::cout << "Invalid shape: " << shape << "\n";
  }

  return capture.buffer.str();
}

EMSCRIPTEN_BINDINGS(crochet) {
  emscripten::function("generate", &generate);
}