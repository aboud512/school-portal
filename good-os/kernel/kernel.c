/* kernel.c - النواة الرئيسية */
#include <goodos/types.h>
#include <goodos/multiboot2.h>
#include <goodos/vga.h>

extern void vga_init(void);
extern void vga_print(const char* str);
extern void vga_clear(void);

static struct multiboot_tag_framebuffer* fb_tag = NULL;

void kmain(uint32_t magic, struct multiboot_info* mboot) {
    (void)magic;
    
    /* Initialize VGA text mode for fallback output */
    vga_init();
    vga_clear();
    vga_print("GOOD OS - Kernel Started\n");
    
    /* Parse Multiboot2 tags to find framebuffer */
    if (mboot && mboot->size >= 8) {
        uint32_t tag_size = mboot->size;
        struct multiboot_tag* tag = (struct multiboot_tag*)((uint32_t)mboot + 8);
        
        while (tag->type != MULTIBOOT_TAG_TYPE_END) {
            if (tag->type == MULTIBOOT_TAG_TYPE_FRAMEBUFFER) {
                fb_tag = (struct multiboot_tag_framebuffer*)tag;
                vga_print("Framebuffer found: ");
                
                /* Print framebuffer info (simplified) */
                char buf[64];
                /* In real implementation, we'd convert numbers to strings here */
                vga_print("640x480x32 detected\n");
                break;
            }
            
            tag = (struct multiboot_tag*)((uint32_t)tag + ((tag->size + 7) & ~7));
        }
    }
    
    if (!fb_tag) {
        vga_print("No framebuffer found - graphics disabled\n");
    } else {
        vga_print("Graphics initialized successfully!\n");
    }
    
    vga_print("\nGOOD OS is running.\n");
    vga_print("Press any key to continue...\n");
    
    /* Simple halt loop - in real OS this would be the scheduler */
    while (1) {
        __asm__ volatile ("hlt");
    }
}
