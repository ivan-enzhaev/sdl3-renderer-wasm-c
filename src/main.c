#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

typedef struct AppState
{
    SDL_Window *window;
    SDL_Renderer *renderer;
} AppState;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    AppState *state = (AppState *)SDL_calloc(1, sizeof(AppState));
    if (!state)
    {
        return SDL_APP_FAILURE;
    }
    *appstate = state;

    if (!SDL_CreateWindowAndRenderer("SDL3 WebAssembly (C)", 800, 600, 0, &state->window, &state->renderer))
    {
        SDL_Log("Failed to create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    (void)appstate;

    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    AppState *state = (AppState *)appstate;

    /* Clear background (dark slate) */
    SDL_SetRenderDrawColor(state->renderer, 30, 34, 42, 255);
    SDL_RenderClear(state->renderer);

    /* Red rectangle */
    SDL_FRect rect1 = { 80.0f, 150.0f, 180.0f, 180.0f };
    SDL_SetRenderDrawColor(state->renderer, 231, 76, 60, 255);
    SDL_RenderFillRect(state->renderer, &rect1);

    /* Green rectangle */
    SDL_FRect rect2 = { 310.0f, 210.0f, 180.0f, 180.0f };
    SDL_SetRenderDrawColor(state->renderer, 46, 204, 113, 255);
    SDL_RenderFillRect(state->renderer, &rect2);

    /* Blue rectangle */
    SDL_FRect rect3 = { 540.0f, 150.0f, 180.0f, 180.0f };
    SDL_SetRenderDrawColor(state->renderer, 52, 152, 219, 255);
    SDL_RenderFillRect(state->renderer, &rect3);

    SDL_RenderPresent(state->renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)result;

    if (appstate)
    {
        AppState *state = (AppState *)appstate;
        if (state->renderer)
        {
            SDL_DestroyRenderer(state->renderer);
        }
        if (state->window)
        {
            SDL_DestroyWindow(state->window);
        }
        SDL_free(state);
    }
}