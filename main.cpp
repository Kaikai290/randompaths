#include <SDL2/SDL.h>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

#undef main

#define PATH_LENGTH 7

#define PIXEL 2

int height = 600, width = 900;

enum { UP, DOWN, LEFT, RIGHT };

class entity {
public:
  int xpos, ypos;
  int old_xpos, old_ypos;
  int direction;
  uint32_t colour;

public:
  entity(int Xpos, int Ypos)
      : xpos(Xpos), ypos(Ypos), old_xpos(Xpos), old_ypos(Ypos) {
    colour = this->getColour();
  }

  uint32_t getColour() {

    int randomValue = std::rand();
    uint32_t randomColour = randomValue;
    randomColour = randomColour << 16;
    randomValue = std::rand();
    randomColour = randomColour | randomValue;

    return randomColour;
  }

  void findPath() {
    int findDirection = rand() % 4;
    switch (findDirection) {
    case UP:
      if (direction == DOWN){
        findDirection = DOWN;
      }
      calcPath(findDirection);
      return;
    case DOWN:
      if (direction == UP) {
        findDirection = UP;
      }
      calcPath(findDirection);
      return;
    case LEFT:
      if (direction == RIGHT){
        findDirection = RIGHT;
      }
      calcPath(findDirection);
      return;
    case RIGHT:
      if (direction == LEFT) {
        findDirection = LEFT;
      }
      calcPath(findDirection);
      return;
    }
  }
  void calcPath(int Direction) {
    switch (Direction) {
    case UP:
      old_ypos = ypos;
      old_xpos = xpos;
      ypos -= PATH_LENGTH;
      break;
    case DOWN:
      old_ypos = ypos;
      old_xpos = xpos;
      ypos += PATH_LENGTH;
      break;
    case LEFT:
      old_xpos = xpos;
      old_ypos = ypos;
      xpos -= PATH_LENGTH;
      break;
    case RIGHT:
      old_xpos = xpos;
      old_ypos = ypos;
      xpos += PATH_LENGTH;
      break;
    }
    direction = Direction;
    return;
  }
  void drawPath(SDL_Surface *surface) {
    SDL_Rect oldRect = {old_xpos, old_ypos, PIXEL, PIXEL};
    SDL_FillRect(surface, &oldRect, colour);
    SDL_Rect newRect = {xpos, ypos, PIXEL, PIXEL};
    SDL_FillRect(surface, &newRect, colour);
    int x = 0, y = 0;
    x = old_xpos - xpos;
    y = old_ypos - ypos;
    if (x == 0) {
      if (y > 0) {
        SDL_Rect yline = {xpos, ypos, PIXEL, PATH_LENGTH};
        SDL_FillRect(surface, &yline, colour);
      } else {
        SDL_Rect yline = {old_xpos, old_ypos, PIXEL, PATH_LENGTH};
        SDL_FillRect(surface, &yline, colour);
      }
    } else {
      if (x > 0) {
        SDL_Rect xline = {xpos, ypos, PATH_LENGTH, PIXEL};
        SDL_FillRect(surface, &xline, colour);
      } else {
        SDL_Rect xline = {old_xpos, old_ypos, PATH_LENGTH, PIXEL};
        SDL_FillRect(surface, &xline, colour);
      }
    }
  }
};

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Wrong Use Case: Provide 1 Argument." << std::endl;
    return -1;
  }

  std::srand((unsigned int)std::time({}));
  for (int i = 0; i != 30; i++) {
    std::rand();
  }

  int playerCount = atoi(argv[1]);
  std::vector<entity> players;

  for (int i = 0; i != (playerCount); i++) {
    entity player(width / 2, height / 2);
    players.push_back(player);
  }

  SDL_Window *window =
      SDL_CreateWindow("Random Paths", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, width, height, 0);
  SDL_Surface *surface = SDL_GetWindowSurface(window);
  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) { // poll until all events are handled!
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }
    for (int i = 0; i != (playerCount); i++) {
      players[i].findPath();
      players[i].drawPath(surface);
      //std::cout << players[i].xpos << " " << players[i].ypos << std::endl;
    }

    SDL_UpdateWindowSurface(window);
    SDL_Delay(50);
  }

  return 0;
}
