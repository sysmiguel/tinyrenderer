// Copyright 2026 <miguel>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "./tgaimage.h"

constexpr TGAColor white = {255, 255, 255, 255};  // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

void drawLine(TGAImage& framebuffer, const TGAColor& c, int ax, int ay, int bx,
              int by) {
  // if line is more vertical than horizontal,we iterate over y instead of x
  bool steep = std::abs(ax - bx) < std::abs(ay - by);
  if (steep) {
    std::swap(ax, ay);
    std::swap(bx, by);
  }
  // swap coordinates so we draw from left to right
  if (ax > bx) {
    std::swap(ax, bx);
    std::swap(ay, by);
  }
  for (int x = ax; x <= bx; x++) {
    float t = (x - ax) / static_cast<float>(bx - ax);
    int y = std::round(ay + t * (by - ay));
    if (steep) {
      framebuffer.set(y, x, c);
    } else {
      framebuffer.set(x, y, c);
    }
  }
}

int main(int argc, char** argv) {
  constexpr int width = 800;
  constexpr int height = 800;
  TGAImage framebuffer(width, height, TGAImage::RGB);

  int ax = 7, ay = 3;
  int bx = 12, by = 37;
  int cx = 62, cy = 53;

  framebuffer.set(ax, ay, white);
  framebuffer.set(bx, by, white);
  framebuffer.set(cx, cy, white);
  drawLine(framebuffer, blue, ax, ay, bx, by);
  drawLine(framebuffer, green, cx, cy, bx, by);
  drawLine(framebuffer, yellow, cx, cy, ax, ay);
  drawLine(framebuffer, red, ax, ay, cx, cy);

  framebuffer.write_tga_file("framebuffer.tga");
  return 0;
}
