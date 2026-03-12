// Copyright 2026 <miguel>
#include <cmath>
#include <cstdlib>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "./model.h"
#include "./tgaimage.h"

constexpr int width = 150;
constexpr int height = 150;

constexpr TGAColor white = {255, 255, 255, 255};  // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

struct Vec3 {
  float x, y, z;
};
struct Face {
  int a[3], b[3], c[3];
};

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

void drawTriangle(int ax, int ay, int bx, int by, int cx, int cy,
                  TGAImage& framebuffer, const TGAColor& c) {
  drawLine(framebuffer, c, ax, ay, bx, by);
  drawLine(framebuffer, c, bx, by, cx, cy);
  drawLine(framebuffer, c, cx, cy, ax, ay);

  // ay < by < cy
  if (ay < by) {
    std::swap(ax, bx);
    std::swap(ay, by);
  }
  if (ay < cy) {
    std::swap(ax, cx);
    std::swap(ay, cy);
  }
  if (by < cy) {
    std::swap(bx, cx);
    std::swap(by, cy);
  }

  for (int y = ay; y > by; y--) {
    float t1 = (y - ay) / static_cast<float>(by - ay);
    float t2 = (y - ay) / static_cast<float>(cy - ay);
    int x1 = std::round(ax + t1 * (bx - ax));
    int x2 = std::round(ax + t2 * (cx - ax));
    if (x1 > x2) std::swap(x1, x2);
    drawLine(framebuffer, c, x1, y, x2, y);
  }
  for (int y = by; y > cy; y--) {
    float t1 = (y - by) / static_cast<float>(cy - by);
    float t2 = (y - ay) / static_cast<float>(cy - ay);
    int x1 = std::round(bx + t1 * (cx - bx));
    int x2 = std::round(ax + t2 * (cx - ax));
    if (x1 > x2) std::swap(x1, x2);
    drawLine(framebuffer, c, x1, y, x2, y);
  }
}

int transformScreen(float k, int l) {
  k += 1;
  k /= 2;
  k *= l;
  return std::round(k);
}

std::tuple<int, int> project(vec3 v) {
  return {(v.x + 1.) * width / 2, (v.y + 1.) * height / 2};
}

int main(int argc, char** argv) {
  TGAImage framebuffer(width, height, TGAImage::RGB);
  // std::string path = "./obj/african_head/african_head.obj";
  // std::vector<Vec3> vertices;
  // std::vector<Face> faces;
  //
  // Model model(path);
  // for (int i = 0; i < model.nfaces(); i++) {
  //   auto [ax, ay] = project(model.vert(i, 0));
  //   auto [bx, by] = project(model.vert(i, 1));
  //   auto [cx, cy] = project(model.vert(i, 2));
  //   drawLine(framebuffer, blue, ax, ay, bx, by);
  //   drawLine(framebuffer, blue, bx, by, cx, cy);
  //   drawLine(framebuffer, blue, cx, cy, ax, ay);
  // }
  //
  // for (int i = 0; i < model.nverts(); i++) {
  //   vec3 v = model.vert(i);
  //   auto [x, y] = project(v);
  //   framebuffer.set(x, y, white);
  // }
  //

  drawTriangle(7, 45, 35, 100, 45, 60, framebuffer, red);
  drawTriangle(120, 35, 90, 5, 45, 110, framebuffer, white);
  drawTriangle(115, 83, 80, 90, 85, 120, framebuffer, green);

  framebuffer.write_tga_file("framebuffer.tga");
  return 0;
}
