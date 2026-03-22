#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_events.h >
#include <stdio.h>

using namespace std;

struct SDLState {
	SDL_Window *window;
	SDL_Renderer *renderer;
	int width, height, logW, logH;
};

struct MouseState {
	float xPos;
	float yPos;
};

struct ItemPosition {
	float width;
	float height;
	float xPos;
	float yPos;
};

bool initSDL(SDLState &state);
void cleanup(SDLState &state);

int main(int argc, char *argv[]) {

	const int targetFPS = 0;

	SDLState state{};
	state.width = 1600;
	state.height = 900;
	state.logW = 640;
	state.logH = 320;

	if (!initSDL(state)) return 1;
	
	// load game assets
	SDL_Texture* idleTex = IMG_LoadTexture(state.renderer, "C:\\Users\\rimic\\Desktop\\Homework\\Stream Games\\MetalUP\\data\\wrench.png");
	if (!idleTex) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", SDL_GetError(), state.window);
		cleanup(state);
		return 1;
	}
	SDL_SetTextureScaleMode(idleTex, SDL_SCALEMODE_NEAREST);

	// Setup game data
	MouseState mouse{};
	// Initialize wrench with default values, then set positions after
	ItemPosition wrench{};
	wrench.width = 100;
	wrench.height = 100;
	wrench.xPos = (state.logW - wrench.width) / 2;
	wrench.yPos = (state.logH - wrench.height) / 2;

	int score = 0;

	uint64_t prevFrameTime = SDL_GetTicks();

	// Start Game Loop
	bool gameRunning = true;
	while (gameRunning) {
		
		uint64_t frameStart = SDL_GetTicks();
		uint64_t frameDelay = (targetFPS > 0) ? (1000u / targetFPS) : 0;
		uint64_t timeElapsed = (frameStart - prevFrameTime);	// Delta time in ms

		if (frameDelay > 0 && timeElapsed < frameDelay) {
			SDL_Delay(frameDelay - timeElapsed);
			continue; // Skip the rest of the loop and start the next iteration
		}
		float deltaTime = timeElapsed / 1000.0f; // Convert ms to seconds

		SDL_Event event{ 0 };
		while (SDL_PollEvent(&event)){
			switch (event.type) {
				case SDL_EVENT_QUIT: {
					gameRunning = false;
					break;
				}
				case SDL_EVENT_WINDOW_RESIZED: {
					state.width = event.window.data1;
					state.height = event.window.data2;
					break;
				}
				// Check for mouse button click
				case SDL_EVENT_MOUSE_BUTTON_DOWN: {
					SDL_GetMouseState(&mouse.xPos, &mouse.yPos);
					if (event.button.button == SDL_BUTTON_LEFT) {
						score++;
						// SDL_Log("Left clicked with score %d", score);
					}
				}
			}
		}

		// perform drawing commands
		SDL_SetRenderDrawColor(state.renderer, 20, 10, 30, 255);
		SDL_RenderClear(state.renderer);

		SDL_FRect src{
			.x = 1,
			.y = 1,
			.w = 31,
			.h = 31
		};

		SDL_FRect dst{
			.x = wrench.xPos,
			.y = wrench.yPos,
			.w = wrench.width,
			.h = wrench.height
		};
		
		SDL_RenderTexture(state.renderer, idleTex, &src, &dst);

		// swap buggers and present
		SDL_RenderPresent(state.renderer);
		prevFrameTime = frameStart;
	}
	
	// Finish Execution
	SDL_DestroyTexture(idleTex);
	cleanup(state);
	return 0;
}

bool initSDL(SDLState &state) {
	// init SDL
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error initialising SLD3", nullptr);
		return false;
	}

	// Create Game Window
	state.window = SDL_CreateWindow("Metal Up", state.width, state.height, SDL_WINDOW_RESIZABLE);
	if (!state.window) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error creating window", nullptr);
		cleanup(state);
		return false;
	}

	// Create Renderer
	state.renderer = SDL_CreateRenderer(state.window, nullptr);
	if (!state.renderer) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error creating renderer", state.window);
		cleanup(state);
		return false;
	}

	// configure presentation
	SDL_SetRenderLogicalPresentation(state.renderer, state.logW, state.logH, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	return true;
}

void cleanup(SDLState &state) {
	SDL_DestroyRenderer(state.renderer);
	SDL_DestroyWindow(state.window);
	SDL_Quit();
}