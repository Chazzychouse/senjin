#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct SenjinRawEvents {
    uint32_t keys;
    int32_t mouse_x;
    int32_t mouse_y;
    int32_t mouse_wheel;
    uint8_t mouse_buttons;
    uint8_t quit;
    uint16_t pad0;
} SenjinRawEvents;

typedef struct SenjinSdlWindow {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    int32_t fb_w;
    int32_t fb_h;
    uint8_t quit;
} SenjinSdlWindow;

uint64_t senjin_sdl_open(const char *title, int32_t win_w, int32_t win_h, int32_t fb_w, int32_t fb_h) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 0;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!SDL_CreateWindowAndRenderer(title, win_w, win_h, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Quit();
        return 0;
    }

    SDL_SetRenderVSync(renderer, 1);
    SDL_SetRenderLogicalPresentation(renderer, fb_w, fb_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        fb_w,
        fb_h
    );
    if (!texture) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    SenjinSdlWindow *ctx = (SenjinSdlWindow *)calloc(1, sizeof(SenjinSdlWindow));
    if (!ctx) {
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }
    ctx->window = window;
    ctx->renderer = renderer;
    ctx->texture = texture;
    ctx->fb_w = fb_w;
    ctx->fb_h = fb_h;
    ctx->quit = 0;
    return (uint64_t)(uintptr_t)ctx;
}

void senjin_sdl_close(uint64_t handle) {
    if (handle == 0) {
        return;
    }
    SenjinSdlWindow *ctx = (SenjinSdlWindow *)(uintptr_t)handle;
    if (ctx->texture) {
        SDL_DestroyTexture(ctx->texture);
    }
    if (ctx->renderer) {
        SDL_DestroyRenderer(ctx->renderer);
    }
    if (ctx->window) {
        SDL_DestroyWindow(ctx->window);
    }
    free(ctx);
    SDL_Quit();
}

void senjin_sdl_poll(uint64_t handle, SenjinRawEvents *out) {
    memset(out, 0, sizeof(SenjinRawEvents));
    if (handle == 0) {
        out->quit = 1;
        return;
    }
    SenjinSdlWindow *ctx = (SenjinSdlWindow *)(uintptr_t)handle;

    uint8_t latched_buttons = 0;
    float wheel_accum = 0.0f;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_EVENT_QUIT || ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            ctx->quit = 1;
        } else if (ev.type == SDL_EVENT_MOUSE_WHEEL) {
            float dy = ev.wheel.y;
            if (ev.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) {
                dy = -dy;
            }
            wheel_accum += dy;
        } else if (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (ev.button.button == SDL_BUTTON_LEFT) latched_buttons |= (1u << 0);
            if (ev.button.button == SDL_BUTTON_RIGHT) latched_buttons |= (1u << 1);
            if (ev.button.button == SDL_BUTTON_MIDDLE) latched_buttons |= (1u << 2);
            if (ev.button.button == SDL_BUTTON_X1) latched_buttons |= (1u << 3);
            if (ev.button.button == SDL_BUTTON_X2) latched_buttons |= (1u << 4);
        }
    }

    int num_keys = 0;
    const bool *ks = SDL_GetKeyboardState(&num_keys);
    uint32_t mask = 0;
    if (ks) {
        if (SDL_SCANCODE_W < num_keys && ks[SDL_SCANCODE_W]) mask |= (1u << 0);
        if (SDL_SCANCODE_A < num_keys && ks[SDL_SCANCODE_A]) mask |= (1u << 1);
        if (SDL_SCANCODE_S < num_keys && ks[SDL_SCANCODE_S]) mask |= (1u << 2);
        if (SDL_SCANCODE_D < num_keys && ks[SDL_SCANCODE_D]) mask |= (1u << 3);
        if (SDL_SCANCODE_UP < num_keys && ks[SDL_SCANCODE_UP]) mask |= (1u << 4);
        if (SDL_SCANCODE_DOWN < num_keys && ks[SDL_SCANCODE_DOWN]) mask |= (1u << 5);
        if (SDL_SCANCODE_LEFT < num_keys && ks[SDL_SCANCODE_LEFT]) mask |= (1u << 6);
        if (SDL_SCANCODE_RIGHT < num_keys && ks[SDL_SCANCODE_RIGHT]) mask |= (1u << 7);
        if (SDL_SCANCODE_SPACE < num_keys && ks[SDL_SCANCODE_SPACE]) mask |= (1u << 8);
        if (SDL_SCANCODE_TAB < num_keys && ks[SDL_SCANCODE_TAB]) mask |= (1u << 9);
        if (SDL_SCANCODE_ESCAPE < num_keys && ks[SDL_SCANCODE_ESCAPE]) mask |= (1u << 10);
        if (SDL_SCANCODE_1 < num_keys && ks[SDL_SCANCODE_1]) mask |= (1u << 11);
        if (SDL_SCANCODE_2 < num_keys && ks[SDL_SCANCODE_2]) mask |= (1u << 12);
        if (SDL_SCANCODE_3 < num_keys && ks[SDL_SCANCODE_3]) mask |= (1u << 13);
        if (SDL_SCANCODE_R < num_keys && ks[SDL_SCANCODE_R]) mask |= (1u << 14);
        if ((SDL_SCANCODE_LSHIFT < num_keys && ks[SDL_SCANCODE_LSHIFT]) ||
            (SDL_SCANCODE_RSHIFT < num_keys && ks[SDL_SCANCODE_RSHIFT])) {
            mask |= (1u << 15);
        }
        if (SDL_SCANCODE_RETURN < num_keys && ks[SDL_SCANCODE_RETURN]) mask |= (1u << 16);
        if (SDL_SCANCODE_F < num_keys && ks[SDL_SCANCODE_F]) mask |= (1u << 17);
        if (SDL_SCANCODE_Q < num_keys && ks[SDL_SCANCODE_Q]) mask |= (1u << 18);
        if (SDL_SCANCODE_E < num_keys && ks[SDL_SCANCODE_E]) mask |= (1u << 19);
        if (SDL_SCANCODE_4 < num_keys && ks[SDL_SCANCODE_4]) mask |= (1u << 20);
    }

    float wx = 0.0f;
    float wy = 0.0f;
    SDL_MouseButtonFlags mb = SDL_GetMouseState(&wx, &wy);
    uint8_t buttons = latched_buttons;
    if (mb & SDL_BUTTON_LMASK) buttons |= (1u << 0);
    if (mb & SDL_BUTTON_RMASK) buttons |= (1u << 1);
    if (mb & SDL_BUTTON_MMASK) buttons |= (1u << 2);
    if (mb & SDL_BUTTON_X1MASK) buttons |= (1u << 3);
    if (mb & SDL_BUTTON_X2MASK) buttons |= (1u << 4);

    float lx = wx;
    float ly = wy;
    SDL_RenderCoordinatesFromWindow(ctx->renderer, wx, wy, &lx, &ly);

    int32_t wheel_i = 0;
    if (wheel_accum > 0.0f) {
        wheel_i = (int32_t)(wheel_accum + 0.5f);
        if (wheel_i == 0) wheel_i = 1;
    } else if (wheel_accum < 0.0f) {
        wheel_i = (int32_t)(wheel_accum - 0.5f);
        if (wheel_i == 0) wheel_i = -1;
    }

    out->keys = mask;
    out->mouse_x = (int32_t)lx;
    out->mouse_y = (int32_t)ly;
    out->mouse_wheel = wheel_i;
    out->mouse_buttons = buttons;
    out->quit = ctx->quit;
}

int32_t senjin_sdl_present(uint64_t handle, const uint32_t *pixels, int32_t fb_w, int32_t fb_h) {
    if (handle == 0 || !pixels || fb_w <= 0 || fb_h <= 0) {
        return -1;
    }
    SenjinSdlWindow *ctx = (SenjinSdlWindow *)(uintptr_t)handle;
    if (!SDL_UpdateTexture(ctx->texture, NULL, pixels, fb_w * 4)) {
        return -2;
    }
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(ctx->renderer);
    if (!SDL_RenderTexture(ctx->renderer, ctx->texture, NULL, NULL)) {
        return -3;
    }
    SDL_RenderPresent(ctx->renderer);
    return 0;
}

uint64_t senjin_sdl_now_ns(void) {
    return SDL_GetTicksNS();
}

void senjin_sdl_delay_ms(uint32_t ms) {
    SDL_Delay(ms);
}

void senjin_sdl_set_cursor_visible(uint8_t visible) {
    if (visible) {
        SDL_ShowCursor();
    } else {
        SDL_HideCursor();
    }
}
