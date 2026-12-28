#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;
const float GRAVITY = 1.0f;
const float DELTA_TIME = 1.0f / 60.0f;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    SDL_Color color;
    Vec2 prevPos;
    Vec2 currPos;
    float mass;
    float radius;
} Point;

void applyCollision(Point* pArr, Point* p, int pArrCount);
void constrainPoint(Point* p);
void updatePoint(Point* p, Vec2* force);
void renderPoint(SDL_Renderer* renderer, Point* p);
void renderPoints(SDL_Renderer* renderer, Point* pArr, int pArrCount);

Point newPoint(SDL_Color color, Vec2 prevPos, Vec2 currPos, float mass, float radius);
Vec2 newForce(int minXRange, int maxXRange, int minYRange, int maxYRange);
SDL_Color newRandomColor();

void pollInput(SDL_Event* event, bool* running, bool* mouseDown);

int main(int argc, char** argv) {
    srand(time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "ERROR: SDL_Init error = %s", SDL_GetError());
    }

    SDL_Window* window = SDL_CreateWindow("Newtonian Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        SDL_Quit();
        fprintf(stderr, "ERROR: SDL_CreateRender error = %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_Quit();
        fprintf(stderr, "ERROR: SDL_CreateRender error = %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    bool simulationRunning = true;
    bool mouseDown = false;

    SDL_Event event;

    int FORCE_COUNT = 10;
    int POINT_COUNT = 10;

    Vec2 forces[100];
    Point points[100];

    int mouseX, mouseY;

    for (int i = 0; i < POINT_COUNT; i++) {
        points[i] = newPoint(newRandomColor(), (Vec2){WINDOW_WIDTH/2 + (i*50), WINDOW_HEIGHT/2}, (Vec2){WINDOW_WIDTH/2 + (i*50), WINDOW_HEIGHT/2}, 1.0f, 10.0f);
    }

    for (int i = 0; i < FORCE_COUNT; i++) {
        forces[i] = newForce(-25, 25, 50, 50);
    }

    while (simulationRunning) {
        pollInput(&event, &simulationRunning, &mouseDown);

        SDL_GetMouseState(&mouseX, &mouseY);

        for (int i = 0; i < POINT_COUNT; i++) {
            applyCollision(points, &points[i], POINT_COUNT);
            constrainPoint(&points[i]);
            updatePoint(&points[i], &forces[i]);
        }
        
        if (mouseDown) {
            points[POINT_COUNT] = newPoint(newRandomColor(), (Vec2){mouseX, mouseY}, (Vec2){mouseX, mouseY}, 1.0f, 10.0f);
            forces[FORCE_COUNT] = newForce(-25, 25, 50, 50);
            POINT_COUNT++;
            FORCE_COUNT++;
        }

        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);

        SDL_RenderClear(renderer);
        
        renderPoints(renderer, points, POINT_COUNT);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}   

void applyCollision(Point* pArr, Point* p, int pArrCount) {
    for (int i = 0; i < pArrCount; i++) {
        if (pArr[i].currPos.x == p->currPos.x && pArr[i].currPos.y == p->currPos.y) continue;

    }
}

SDL_Color newRandomColor() {
    Uint8 randR = rand() % 255;
    Uint8 randG = rand() % 255;
    Uint8 randB = rand() % 255;
    return (SDL_Color){randR, randG, randB, 255};
}

Vec2 newForce(int minXRange, int maxXRange, int minYRange, int maxYRange) {
    float randX = (rand() % maxXRange) + minXRange;
    float randY = (rand() % maxYRange) + minYRange;

    return (Vec2){.x = randX, .y = randY};
}

Point newPoint(SDL_Color color, Vec2 prevPos, Vec2 currPos, float mass, float radius) {
    return (Point){.color = color, .prevPos = prevPos, .currPos = currPos, .mass = mass, .radius = radius};
}

void renderPoints(SDL_Renderer* renderer, Point* pArr, int pArrCount) {
    for (int i = 0; i < pArrCount; i++) {
        SDL_SetRenderDrawColor(renderer, pArr[i].color.r, pArr[i].color.g, pArr[i].color.b, pArr[i].color.a);
        renderPoint(renderer, &pArr[i]);
    }
}

void constrainPoint(Point* p) {
    float xVelocity = p->currPos.x - p->prevPos.x;
    float yVelocity = p->currPos.y - p->prevPos.y;

    if (p->currPos.x - p->radius < 0) {
        p->currPos.x = 0 + p->radius;
        p->prevPos.x = p->currPos.x + xVelocity;
    } else if (p->currPos.x + p->radius > WINDOW_WIDTH) {
        p->currPos.x = WINDOW_WIDTH - p->radius;
        p->prevPos.x = p->currPos.x + xVelocity;
    } else if (p->currPos.y - p->radius < 0) {
        p->currPos.y = 0 + p->radius;
        p->prevPos.y = p->currPos.y + yVelocity;
    } else if (p->currPos.y + p->radius > WINDOW_HEIGHT) {
        p->currPos.y = WINDOW_HEIGHT - p->radius;
        p->prevPos.y = p->currPos.y + yVelocity;
    }
}   

void updatePoint(Point* p, Vec2* force) {

    // Calculate acceleration using Newton's Second Law:
    float yAcceleration = force->y / p->mass;
    float xAcceleration = force->x / p->mass;

    // Calculate velocity:
    float xVelocity = p->currPos.x - p->prevPos.x;
    float yVelocity = p->currPos.y - p->prevPos.y;

    // The current position becomes the old one:
    p->prevPos.x = p->currPos.x;
    p->prevPos.y = p->currPos.y;

    // Estimate the new position using Verlet integration:
    p->currPos.x += xVelocity + xAcceleration * DELTA_TIME * DELTA_TIME;
    p->currPos.y += yVelocity + yAcceleration * DELTA_TIME * DELTA_TIME;

}

void renderPoint(SDL_Renderer* renderer, Point* p) {
    int x = 0;
    int y = -p->radius;

    while (x < -y) {
        float yMid = y + 0.5;
        if (x*x + yMid*yMid > p->radius * p->radius) {
            y += 1;
        }

        SDL_RenderDrawPoint(renderer, p->currPos.x + x, p->currPos.y + y);
        SDL_RenderDrawPoint(renderer, p->currPos.x - x, p->currPos.y + y);
        SDL_RenderDrawPoint(renderer, p->currPos.x + x, p->currPos.y - y);
        SDL_RenderDrawPoint(renderer, p->currPos.x - x, p->currPos.y - y);
        SDL_RenderDrawPoint(renderer, p->currPos.x + y, p->currPos.y + x);
        SDL_RenderDrawPoint(renderer, p->currPos.x + y, p->currPos.y - x);
        SDL_RenderDrawPoint(renderer, p->currPos.x - y, p->currPos.y + x);
        SDL_RenderDrawPoint(renderer, p->currPos.x - y, p->currPos.y - x);

        SDL_RenderDrawLine(renderer, p->currPos.x + x, p->currPos.y + y, p->currPos.x - x, p->currPos.y + y);
        SDL_RenderDrawLine(renderer, p->currPos.x + x, p->currPos.y - y, p->currPos.x - x, p->currPos.y - y);
        SDL_RenderDrawLine(renderer, p->currPos.x + y, p->currPos.y + x, p->currPos.x - y, p->currPos.y + x);
        SDL_RenderDrawLine(renderer, p->currPos.x + y, p->currPos.y - x, p->currPos.x - y, p->currPos.y - x);

        x += 1;
    }
}

void pollInput(SDL_Event* event, bool* running, bool* mouseDown) {
    while (SDL_PollEvent(event)) {
        switch ((*event).type) {
            case SDL_QUIT: {
                *running = false;
                break;
            }
            case SDL_KEYDOWN: {
                switch ((*event).key.keysym.sym) {
                    case SDLK_q: {
                        *running = false;
                        break;
                    }
                    default: {
                        break;
                    }
                }
                break;
            }
            case SDL_KEYUP: {
                break;
            }
            case SDL_MOUSEBUTTONDOWN: {
                *mouseDown = true;
                break;
            }
            case SDL_MOUSEBUTTONUP: {
                *mouseDown = false;
                break;
            }
            default: {
                break;
            }
        }
    }
}
