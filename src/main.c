#include "../vendor/minifb/include/MiniFB.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WWIDTH 800
#define WHEIGHT 600
#define WBACKGROUND ((u32)0xff << 24) | ((u32)25 << 16) | ((u32)25 << 8) | ((u32)40)
#define FONT_COLOR ((u32)0xff << 24) | ((u32)180 << 16) | ((u32)175 << 8) | ((u32)175)
#define FONT_SIZE 382
#define FONT_PATH "vendor/IBM_VGA_8x8.bin"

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
    buffer->items = malloc(sizeof(u32) * height * width);
    if (!buffer || !buffer->items) {
        printf("Error allocating buffer");
        exit(3);
    }

    buffer->width = width;
    buffer->height = height;

    return buffer;
}

void buffer_fill(Buffer *buffer, u32 fill) {
    for (int row = 0; row < buffer->height; row++) {
        for (int col = 0; col < buffer->width; col++) {
            buffer->items[buffer->width * row + col] = fill;
        }
    }
}

void buffer_set(Buffer *buffer, usize x, usize y, u32 value) {
    buffer->items[buffer->width * y + x] = value;
}

typedef struct Writer {
    usize startx;
    usize starty;
    usize headx;
    usize heady;
    usize stridex;
    usize stridey;
} Writer;

Writer writer_new() {
    Writer writer = {};
    writer.startx = 8;
    writer.starty = 8;
    writer.headx = 8;
    writer.heady = 8;
    writer.stridex = 8;
    writer.stridey = 10;
    return writer;
}

void writer_reset(Writer *writer) {
    writer->headx = writer->startx;
    writer->heady = writer->starty;
}

void writer_newline(Writer *writer) {
    writer->headx = writer->startx;
    writer->heady += writer->stridey;
}

void writer_write_chr(Writer *writer, Buffer *buffer, Font *font, char chr) {
    if (writer->headx + writer->stridex >= buffer->width) {
        writer_newline(writer);
    }
    if (writer->heady + writer->stridey >= buffer->height) {
        writer_reset(writer);
    }
    if (chr == '\n') {
        writer_newline(writer);
        return;
    }

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            usize shift = 8 * row + (7 - col);
            u64 rune = font->runes[(usize)chr];
            if (rune & ((usize)1 << shift)) {
                buffer_set(buffer, writer->headx + col, writer->heady + row, FONT_COLOR);
            }
        }
    }

    writer->headx += writer->stridex;
}

void write_text(Buffer *buffer, Writer *writer, char *text, Font *font) {
    usize len = strlen(text);
    for (int i = 0; i < len; i++) {
        char chr = text[i];
        writer_write_chr(writer, buffer, font, chr);
    }
}

void key_callback(struct mfb_window *window, mfb_key key, mfb_key_mod mod, bool pressed) {
    if (pressed && key == KB_KEY_ESCAPE) {
        mfb_close(window);
    }
}

int main(int argc, char *argv[]) {
    struct mfb_window *window = mfb_open_ex("Text64 Rendering", WWIDTH, WHEIGHT, WF_RESIZABLE);
    if (!window) {
        printf("Error opening window");
        return 3;
    }
    mfb_set_keyboard_callback(window, key_callback);
    mfb_set_target_fps(999);

    Font font = {};
    if (!font_build(&font, FONT_PATH)) {
        printf("Error parsing font");
        return 3;
    }

    Buffer *buffer = buffer_new(WHEIGHT, WWIDTH);
    Writer writer = writer_new();

    for (;;) {
        if (!mfb_wait_sync(window)) {
            break;
        }

        buffer_fill(buffer, WBACKGROUND);
        writer_reset(&writer);
        write_text(buffer, &writer, argv[1], &font);
        mfb_update_ex(window, buffer->items, buffer->width, buffer->height);
    }

    return 0;
}
