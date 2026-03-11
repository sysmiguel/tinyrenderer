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

struct Vec3 {
  float x, y, z;
};
struct Face {
  int a[3], b[3], c[3];
};

std::vector<std::string> splitString(const std::string& input, char delimiter) {
  std::vector<std::string> content;
  std::stringstream line(input);
  std::string temp;

  while (std::getline(line, temp, delimiter)) {
    content.push_back(temp);
  }

  return content;
}

void readObj(const std::string path, std::vector<Vec3>& vertices,
             std::vector<Face>& faces) {
  std::ifstream file(path);
  if (!file) {
    std::cout << "File cannot be opened!" << std::endl;
  }
  std::string line;
  while (getline(file, line)) {
    if (line.empty()) continue;
    std::vector<std::string> content = splitString(line, ' ');
    if (content.at(0) == "v") {
      Vec3 vertex = {std::stof(content.at(1)), std::stof(content.at(2)),
                     std::stof(content.at(3))};
      vertices.push_back(vertex);
    } else if (content[0] == "f") {
      std::vector<std::string> contentFacesA = splitString(content[1], '/');
      std::vector<std::string> contentFacesB = splitString(content[2], '/');
      std::vector<std::string> contentFacesC = splitString(content[3], '/');
      // Decrement by ones because obj file indices start at 1
      Face face = {{std::stoi(contentFacesA[0]) - 1,
                    std::stoi(contentFacesA[1]), std::stoi(contentFacesA[2])},
                   {std::stoi(contentFacesB[0]) - 1,
                    std::stoi(contentFacesB[1]), std::stoi(contentFacesB[2])},
                   {std::stoi(contentFacesC[0]) - 1,
                    std::stoi(contentFacesC[1]), std::stoi(contentFacesC[2])}};
      faces.push_back(face);
    }
  }
}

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

int transformScreen(float k, int l) {
  k += 1;
  k /= 2;
  k *= l;
  return std::round(k);
}

int main(int argc, char** argv) {
  constexpr int width = 800;
  constexpr int height = 800;
  TGAImage framebuffer(width, height, TGAImage::RGB);
  std::string path = "./obj/diablo3_pose/diablo3_pose.obj";
  std::vector<Vec3> vertices;
  std::vector<Face> faces;

  readObj(path, vertices, faces);
  for (Face face : faces) {
    Vec3 vertexA = vertices.at(face.a[0]);
    Vec3 vertexB = vertices.at(face.b[0]);
    Vec3 vertexC = vertices.at(face.c[0]);
    drawLine(framebuffer, red, transformScreen(vertexA.x, width),
             transformScreen(vertexA.y, height),
             transformScreen(vertexB.x, width),
             transformScreen(vertexB.y, height));
    drawLine(framebuffer, red, transformScreen(vertexA.x, width),
             transformScreen(vertexA.y, height),
             transformScreen(vertexC.x, width),
             transformScreen(vertexC.y, height));
    drawLine(framebuffer, red, transformScreen(vertexC.x, width),
             transformScreen(vertexC.y, height),
             transformScreen(vertexB.x, width),
             transformScreen(vertexB.y, height));
    framebuffer.set(transformScreen(vertexA.x, width),
                    transformScreen(vertexA.y, height), white);
    framebuffer.set(transformScreen(vertexB.x, width),
                    transformScreen(vertexB.y, height), white);
    framebuffer.set(transformScreen(vertexC.x, width),
                    transformScreen(vertexC.y, height), white);
  }

  framebuffer.write_tga_file("framebuffer.tga");
  return 0;
}
