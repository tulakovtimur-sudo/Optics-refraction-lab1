#include <SDL.h>

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

const double PI = 3.14159265358979323846;

struct Vec3 {
  double x, y, z;
  Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
  Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
  Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }
};

double dot(const Vec3& a, const Vec3& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 normalize(const Vec3& v) {
  double len = std::sqrt(dot(v, v));
  return (len > 1e-9) ? Vec3{v.x / len, v.y / len, v.z / len} : Vec3{0, 0, 0};
}

bool refract(const Vec3& I, const Vec3& N, double n1, double n2,
             Vec3& refracted) {
  double eta = n1 / n2;
  double cosI = -dot(N, I);
  double sinT2 = eta * eta * (1.0 - cosI * cosI);
  if (sinT2 > 1.0) return false;
  double cosT = std::sqrt(1.0 - sinT2);
  refracted = normalize(I * eta + N * (eta * cosI - cosT));
  return true;
}

void drawChar(SDL_Renderer* r, char c, int x, int y, int s) {
  auto seg = [&](float x1, float y1, float x2, float y2) {
    SDL_RenderDrawLine(r, x + int(x1 * s), y + int(y1 * s), x + int(x2 * s),
                       y + int(y2 * s));
  };
  switch (c) {
    case '0':
      seg(0, 0, 1, 0);
      seg(1, 0, 1, 2);
      seg(1, 2, 0, 2);
      seg(0, 2, 0, 0);
      break;
    case '1':
      seg(0.5, 0, 0.5, 2);
      seg(0.2, 0.4, 0.5, 0);
      break;
    case '2':
      seg(0, 0, 1, 0);
      seg(1, 0, 1, 1);
      seg(1, 1, 0, 1);
      seg(0, 1, 0, 2);
      seg(0, 2, 1, 2);
      break;
    case '3':
      seg(0, 0, 1, 0);
      seg(1, 0, 1, 2);
      seg(0, 1, 1, 1);
      seg(0, 2, 1, 2);
      break;
    case '4':
      seg(0, 0, 0, 1);
      seg(0, 1, 1, 1);
      seg(1, 0, 1, 2);
      break;
    case '5':
      seg(1, 0, 0, 0);
      seg(0, 0, 0, 1);
      seg(0, 1, 1, 1);
      seg(1, 1, 1, 2);
      seg(1, 2, 0, 2);
      break;
    case '6':
      seg(1, 0, 0, 0);
      seg(0, 0, 0, 2);
      seg(0, 2, 1, 2);
      seg(1, 2, 1, 1);
      seg(1, 1, 0, 1);
      break;
    case '7':
      seg(0, 0, 1, 0);
      seg(1, 0, 0.4, 2);
      break;
    case '8':
      seg(0, 0, 1, 0);
      seg(1, 0, 1, 2);
      seg(1, 2, 0, 2);
      seg(0, 2, 0, 0);
      seg(0, 1, 1, 1);
      break;
    case '9':
      seg(1, 1, 0, 1);
      seg(0, 1, 0, 0);
      seg(0, 0, 1, 0);
      seg(1, 0, 1, 2);
      seg(1, 2, 0, 2);
      break;
    case '.':
      seg(0.4, 1.8, 0.6, 1.8);
      seg(0.6, 1.8, 0.6, 2.0);
      seg(0.6, 2.0, 0.4, 2.0);
      break;
    case '=':
      seg(0, 0.7, 1, 0.7);
      seg(0, 1.3, 1, 1.3);
      break;
    case 'o':
      seg(0.2, 0, 0.8, 0);
      seg(0.8, 0, 0.8, 0.6);
      seg(0.8, 0.6, 0.2, 0.6);
      seg(0.2, 0.6, 0.2, 0);
      break;
    case 'T':
      seg(0.1, 0.2, 0.9, 0.2);
      seg(0.9, 0.2, 0.9, 1.8);
      seg(0.9, 1.8, 0.1, 1.8);
      seg(0.1, 1.8, 0.1, 0.2);
      seg(0.1, 1.0, 0.9, 1.0);
      break;
    case 'n':
      seg(0, 0.8, 0, 2);
      seg(0, 0.8, 1, 0.8);
      seg(1, 0.8, 1, 2);
      break;
    case 'd':
      seg(1, 0, 1, 2);
      seg(1, 1, 0, 1);
      seg(0, 1, 0, 2);
      seg(0, 2, 1, 2);
      break;
  }
}

void drawText(SDL_Renderer* r, const std::string& text, int x, int y,
              int size = 10) {
  int cursor = x;
  for (char c : text) {
    if (c != ' ') drawChar(r, c, cursor, y, size);
    cursor += int(size * 1.5);
  }
}

void drawAngleArc(SDL_Renderer* r, int cx, int cy, int radius, double startRad,
                  double endRad) {
  if (startRad > endRad) std::swap(startRad, endRad);
  int steps = 24;
  for (int i = 0; i < steps; ++i) {
    double a1 = startRad + (endRad - startRad) * i / steps;
    double a2 = startRad + (endRad - startRad) * (i + 1) / steps;
    SDL_RenderDrawLine(
        r, cx + int(radius * std::cos(a1)), cy + int(radius * std::sin(a1)),
        cx + int(radius * std::cos(a2)), cy + int(radius * std::sin(a2)));
  }
}

int main(int argc, char* argv[]) {
  if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;

  const int VIEW_W = 500;
  const int VIEW_H = 500;
  const int WIN_W = VIEW_W * 2;
  const int WIN_H = VIEW_H;

  SDL_Window* window = SDL_CreateWindow(
      "Optics: Refraction through Glass Plate [TAB - switch 2D scheme]",
      SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_W, WIN_H,
      SDL_WINDOW_SHOWN);
  SDL_Renderer* renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  double n_air = 1.0;
  double n_glass = 1.5;
  double thickness = 1.2;
  double z_front = 2.0;
  double z_grid = 5.0;

  Vec3 camPos = {0.0, 0.0, 0.0};
  bool showScheme2D = false;
  bool needPrintStats = true;

  auto getGridColor = [](double x, double y, SDL_Color& col) {
    double cell = 0.5;
    double lineW = 0.035;
    double fx = std::abs(std::fmod(std::abs(x), cell));
    double fy = std::abs(std::fmod(std::abs(y), cell));
    bool onAxis = (std::abs(x) < 0.04 || std::abs(y) < 0.04);
    bool onGrid =
        (fx < lineW || fx > cell - lineW || fy < lineW || fy > cell - lineW);

    if (onAxis) {
      col = {220, 60, 60, 255};
    } else if (onGrid) {
      col = {40, 60, 90, 255};
    } else {
      int ix = int(std::floor(x / cell));
      int iy = int(std::floor(y / cell));
      if ((ix + iy) % 2 == 0)
        col = {245, 248, 252, 255};
      else
        col = {225, 232, 242, 255};
    }
  };

  bool running = true;
  SDL_Event e;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) running = false;
      if (e.type == SDL_KEYDOWN) {
        switch (e.key.keysym.sym) {
          case SDLK_ESCAPE:
            running = false;
            break;
          case SDLK_TAB:
            showScheme2D = !showScheme2D;
            break;
          case SDLK_LEFT:
          case SDLK_a:
            camPos.x -= 0.15;
            needPrintStats = true;
            break;
          case SDLK_RIGHT:
          case SDLK_d:
            camPos.x += 0.15;
            needPrintStats = true;
            break;
          case SDLK_UP:
          case SDLK_w:
            camPos.y += 0.15;
            needPrintStats = true;
            break;
          case SDLK_DOWN:
          case SDLK_s:
            camPos.y -= 0.15;
            needPrintStats = true;
            break;
          case SDLK_q:
            thickness = std::max(0.2, thickness - 0.2);
            needPrintStats = true;
            break;
          case SDLK_e:
            thickness = std::min(2.5, thickness + 0.2);
            needPrintStats = true;
            break;
          case SDLK_z:
            n_glass = std::max(1.0, n_glass - 0.1);
            needPrintStats = true;
            break;
          case SDLK_x:
            n_glass = std::min(2.5, n_glass + 0.1);
            needPrintStats = true;
            break;
          case SDLK_r:
            camPos = {0.0, 0.0, 0.0};
            thickness = 1.2;
            n_glass = 1.5;
            needPrintStats = true;
            break;
        }
      }
    }

    Vec3 targetOnGlass = {1.0, 0.0, z_front};
    Vec3 rayDir = normalize(targetOnGlass - camPos);
    Vec3 N1 = {0.0, 0.0, -1.0};

    double cosT1 = std::min(1.0, std::max(-1.0, -dot(N1, rayDir)));
    double theta1 = std::acos(cosT1);
    Vec3 dirInGlass;
    refract(rayDir, N1, n_air, n_glass, dirInGlass);
    double cosT2 = std::min(1.0, std::max(-1.0, -dot(N1, dirInGlass)));
    double theta2 = std::acos(cosT2);

    double shiftX = thickness * (std::tan(theta1) - std::tan(theta2));
    double fovScale = 1.2;
    double pixelShift = (shiftX / (z_grid * fovScale)) * VIEW_W;

    if (needPrintStats) {
      std::cout << std::fixed << std::setprecision(2) << "n = " << n_glass
                << " | d = " << thickness << " | CamX = " << camPos.x
                << " | theta1 = " << (theta1 * 180.0 / PI) << " deg"
                << " | theta2 = " << (theta2 * 180.0 / PI) << " deg"
                << " | Shift dX = " << shiftX << " (" << std::abs(pixelShift)
                << " px)\n";
      needPrintStats = false;
    }

    if (!showScheme2D) {
      double z_back = z_front + thickness;

      for (int py = 0; py < VIEW_H; ++py) {
        for (int px = 0; px < VIEW_W; ++px) {
          double u = (px / double(VIEW_W) - 0.5) * fovScale;
          double v = (0.5 - py / double(VIEW_H)) * fovScale;

          Vec3 dir = normalize({u, v, 1.0});

          double t_direct = (z_grid - camPos.z) / dir.z;
          Vec3 hitDirect = camPos + dir * t_direct;
          SDL_Color colLeft;
          getGridColor(hitDirect.x, hitDirect.y, colLeft);
          SDL_SetRenderDrawColor(renderer, colLeft.r, colLeft.g, colLeft.b,
                                 255);
          SDL_RenderDrawPoint(renderer, px, py);

          double t1 = (z_front - camPos.z) / dir.z;
          Vec3 p1 = camPos + dir * t1;

          Vec3 dirGlass;
          if (refract(dir, {0, 0, -1}, n_air, n_glass, dirGlass)) {
            double t2 = (z_back - p1.z) / dirGlass.z;
            Vec3 p2 = p1 + dirGlass * t2;

            Vec3 dirOut;
            if (refract(dirGlass, {0, 0, -1}, n_glass, n_air, dirOut)) {
              double t3 = (z_grid - p2.z) / dirOut.z;
              Vec3 hitGlass = p2 + dirOut * t3;

              SDL_Color colRight;
              getGridColor(hitGlass.x, hitGlass.y, colRight);
              SDL_SetRenderDrawColor(
                  renderer, Uint8(colRight.r * 0.90), Uint8(colRight.g * 0.96),
                  Uint8(std::min(255.0, colRight.b * 1.02)), 255);
              SDL_RenderDrawPoint(renderer, VIEW_W + px, py);
            }
          }
        }
      }
      SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
      SDL_RenderDrawLine(renderer, VIEW_W, 0, VIEW_W, VIEW_H);

    } else {
      SDL_SetRenderDrawColor(renderer, 250, 250, 252, 255);
      SDL_RenderClear(renderer);

      auto toScreenX = [&](double z) { return int(120 + z * 140); };
      auto toScreenY = [&](double x) { return int(WIN_H / 2 - x * 120); };

      int xFront = toScreenX(z_front);
      int xBack = toScreenX(z_front + thickness);

      SDL_Rect glassRect = {xFront, 40, xBack - xFront, WIN_H - 80};
      SDL_SetRenderDrawColor(renderer, 200, 230, 255, 255);
      SDL_RenderFillRect(renderer, &glassRect);
      SDL_SetRenderDrawColor(renderer, 70, 130, 180, 255);
      SDL_RenderDrawRect(renderer, &glassRect);

      double t1 = (z_front - camPos.z) / rayDir.z;
      Vec3 p1 = camPos + rayDir * t1;

      double t2 = ((z_front + thickness) - p1.z) / dirInGlass.z;
      Vec3 p2 = p1 + dirInGlass * t2;

      Vec3 dirOut;
      refract(dirInGlass, {0, 0, -1}, n_glass, n_air, dirOut);
      double t3 = (z_grid - p2.z) / dirOut.z;
      Vec3 p3 = p2 + dirOut * t3;

      int sx0 = toScreenX(camPos.z), sy0 = toScreenY(camPos.x);
      int sx1 = toScreenX(p1.z), sy1 = toScreenY(p1.x);
      int sx2 = toScreenX(p2.z), sy2 = toScreenY(p2.x);
      int sx3 = toScreenX(p3.z), sy3 = toScreenY(p3.x);

      SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
      SDL_RenderDrawLine(renderer, sx1 - 90, sy1, sx1 + 90, sy1);
      SDL_RenderDrawLine(renderer, sx2 - 90, sy2, sx2 + 90, sy2);

      Vec3 pNoGlass = camPos + rayDir * ((z_grid - camPos.z) / rayDir.z);
      SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
      SDL_RenderDrawLine(renderer, sx1, sy1, toScreenX(pNoGlass.z),
                         toScreenY(pNoGlass.x));

      SDL_SetRenderDrawColor(renderer, 220, 30, 30, 255);
      SDL_RenderDrawLine(renderer, sx0, sy0, sx1, sy1);
      SDL_RenderDrawLine(renderer, sx1, sy1, sx2, sy2);
      SDL_RenderDrawLine(renderer, sx2, sy2, sx3, sy3);

      SDL_Rect camRect = {sx0 - 5, sy0 - 5, 10, 10};
      SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
      SDL_RenderFillRect(renderer, &camRect);

      double angIn = std::atan2(sy0 - sy1, sx0 - sx1);
      double angNormLeft = PI;
      double angGlass = std::atan2(sy2 - sy1, sx2 - sx1);
      double angNormRight = 0.0;

      SDL_SetRenderDrawColor(renderer, 0, 140, 60, 255);
      drawAngleArc(renderer, sx1, sy1, 45, angIn, angNormLeft);
      drawAngleArc(renderer, sx1, sy1, 55, angGlass, angNormRight);

      double angGlassBack = std::atan2(sy1 - sy2, sx1 - sx2);
      double angOut = std::atan2(sy3 - sy2, sx3 - sx2);
      drawAngleArc(renderer, sx2, sy2, 45, angGlassBack, angNormLeft);
      drawAngleArc(renderer, sx2, sy2, 55, angOut, angNormRight);

      int deg1 = int(std::round(theta1 * 180.0 / PI));
      int deg2 = int(std::round(theta2 * 180.0 / PI));

      SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
      drawText(renderer, "T1=" + std::to_string(deg1) + "o", sx1 - 110,
               sy1 - 35, 9);
      drawText(renderer, "T2=" + std::to_string(deg2) + "o", sx1 + 20, sy1 - 35,
               9);
      drawText(renderer, "T2=" + std::to_string(deg2) + "o", sx2 - 110,
               sy2 + 20, 9);
      drawText(renderer, "T1=" + std::to_string(deg1) + "o", sx2 + 20, sy2 + 20,
               9);

      std::string nStr = std::to_string(n_glass).substr(0, 3);
      std::string dStr = std::to_string(thickness).substr(0, 3);
      drawText(renderer, "n=" + nStr + "  d=" + dStr, 30, 25, 11);
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}