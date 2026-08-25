/* multiboot2.h - Multiboot2 header definitions */
#ifndef GOODOS_MULTIBOOT2_H
#define GOODOS_MULTIBOOT2_H

#include <goodos/types.h>

#define MULTIBOOT2_MAGIC 0x36d76289
#define MULTIBOOT2_ARCH_X86_32 0

#define MULTIBOOT_TAG_TYPE_END 0
#define MULTIBOOT_TAG_TYPE_MMAP 6
#define MULTIBOOT_TAG_TYPE_FRAMEBUFFER 5

struct multiboot_info {
    uint32_t size;
    uint32_t reserved;
};

struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

struct multiboot_tag_mmap {
    uint32_t type;
    uint32_t size;
    uint32_t entry_size;
    uint32_t entry_version;
    struct {
        uint64_t addr;
        uint64_t len;
        uint32_t type;
        uint32_t zero;
    } entries[];
};

struct multiboot_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint16_t framebuffer_bpp;
    uint8_t framebuffer_type;
    uint8_t reserved;
    union {
        struct {
            uint16_t red_mask_position;
            uint16_t red_mask_size;
            uint16_t green_mask_position;
            uint16_t green_mask_size;
            uint16_t blue_mask_position;
            uint16_t blue_mask_size;
        } color;
    };
};

#endif
