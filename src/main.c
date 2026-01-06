#include "../vendor/minifb/include/MiniFB.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define WWIDTH 800
#define WHEIGHT 600
#define WBACKGROUND ((u32)0xff << 24) | ((u32)25 << 16) | ((u32)25 << 8) | ((u32)40)
#define FONT_SIZE 382
#define FONT_PATH "vendor/X16FONTS_COMPUTER_FONT.BIN"

typedef float f32;
typedef double f64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uintptr_t usize;
typedef intptr_t isize;

typedef struct Font {
    u64 runes[FONT_SIZE];
} Font;

bool font_build(Font *font, char *path) {
    FILE *file;
    fopen_s(&file, path, "rb");
    if (!file) {
        return false;
    }
    usize rune_index = 0;
    u64 reader;
    while (fread_s(&reader, sizeof(u64), sizeof(u64), 1, file)) {
        font->runes[rune_index] = reader;
        rune_index++;
    }

    return true;
}

typedef struct Buffer {
    usize height, width;
    u32 *items;
} Buffer;

Buffer *buffer_new(usize height, usize width) {
    Buffer *buffer = malloc(sizeof(Buffer));
    buffer->items = malloc(sizeof(u64) * height * width);
    buffer->width = width;
    buffer->height = height;
    return buffer;
}

void buffer_fill(Buffer *buffer, u64 fill) {
    for (int i = 0; i < buffer->height; i++) {
        for (int j = 0; j < buffer->width; j++) {
            buffer->items[buffer->width * i + j] = fill;
        }
    }
}

void key_callback(struct mfb_window *window, mfb_key key, mfb_key_mod mod, bool pressed) {
    if (pressed && key == KB_KEY_ESCAPE) {
        mfb_close(window);
    }
}

int main() {
    struct mfb_window *window = mfb_open("Text64 Rendering", WWIDTH, WHEIGHT);
    if (!window) {
        printf("Error opening window");
        return 0;
    }
    mfb_set_keyboard_callback(window, key_callback);
    mfb_set_target_fps(999);

    Font font = {};
    if (!font_build(&font, FONT_PATH)) {
        printf("Error parsing font");
        return 0;
    }
    printf("%llu, %llu, %llu", font.runes[0], font.runes[11], font.runes[12]);

    Buffer *buffer = buffer_new(WHEIGHT, WWIDTH);
    buffer_fill(buffer, WBACKGROUND);

    for (;;) {
        mfb_update_events(window);
        mfb_update_ex(window, buffer->items, buffer->width, buffer->height);
        if (!mfb_wait_sync(window)) {
            break;
        }
    }

    return 0;
}
