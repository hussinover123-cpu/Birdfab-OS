#include <stdint.h>
#include "limine_min.h"

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
static volatile uint64_t base_revision[] = LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = {
        LIMINE_COMMON_MAGIC_0, LIMINE_COMMON_MAGIC_1,
        LIMINE_FRAMEBUFFER_ID_0, LIMINE_FRAMEBUFFER_ID_1
    },
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t requests_end[] = LIMINE_REQUESTS_END_MARKER;

static void pixel(struct limine_framebuffer *fb, uint64_t x, uint64_t y,
                  uint32_t colour) {
    if (x >= fb->width || y >= fb->height) return;
    volatile uint32_t *row =
        (volatile uint32_t *)((uint8_t *)fb->address + y * fb->pitch);
    row[x] = colour;
}

static void rect(struct limine_framebuffer *fb, uint64_t x, uint64_t y,
                 uint64_t w, uint64_t h, uint32_t colour) {
    for (uint64_t yy = y; yy < y + h && yy < fb->height; ++yy)
        for (uint64_t xx = x; xx < x + w && xx < fb->width; ++xx)
            pixel(fb, xx, yy, colour);
}

static void draw_screen(struct limine_framebuffer *fb) {
    if (fb == 0 || fb->address == 0 || fb->bpp != 32 ||
        fb->memory_model != LIMINE_FRAMEBUFFER_RGB) return;

    /* Deep navy background. */
    rect(fb, 0, 0, fb->width, fb->height, 0x00101D31);

    /* Soft blue header band and lower status panel. */
    rect(fb, 0, 0, fb->width, fb->height / 9, 0x00172D49);
    rect(fb, 0, (fb->height * 7) / 8, fb->width, fb->height / 8, 0x000A1728);

    /* Centered BIRDFAB emblem: abstract bird / rising wing. */
    uint64_t cx = fb->width / 2;
    uint64_t cy = fb->height / 2;
    uint64_t unit = fb->width < fb->height ? fb->width / 90 : fb->height / 90;
    if (unit < 2) unit = 2;

    rect(fb, cx - 18*unit, cy - 2*unit, 12*unit, 5*unit, 0x003B91C9);
    rect(fb, cx - 8*unit,  cy - 7*unit, 12*unit, 5*unit, 0x0056BCEB);
    rect(fb, cx + 2*unit,  cy - 12*unit, 12*unit, 5*unit, 0x0076D7FF);
    rect(fb, cx + 9*unit,  cy - 7*unit, 8*unit, 4*unit, 0x00B7E8FF);
    rect(fb, cx - 3*unit,  cy + 7*unit, 23*unit, 2*unit, 0x003B91C9);

    /* Progress/status line: kernel is alive and framebuffer is available. */
    rect(fb, cx - 20*unit, cy + 17*unit, 40*unit, 2*unit, 0x00263E59);
    rect(fb, cx - 20*unit, cy + 17*unit, 24*unit, 2*unit, 0x006DD5FF);
}

void kmain(void) {
    if (framebuffer_request.response != 0 &&
        framebuffer_request.response->framebuffer_count > 0 &&
        framebuffer_request.response->framebuffers != 0) {
        draw_screen(framebuffer_request.response->framebuffers[0]);
    }

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
