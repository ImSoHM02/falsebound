// Sound driver, 0x800E2494-0x800E25F4: fill and copy loops (docs/sound-splits.md).
// In the original these are probably fill8, copy16 and copy8.
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
// Byte copy.
void sd_memcpy(u8* d, u8* s, int n)
{
    while (n--) {
        *d++ = *s++;
    }
}

// Halfword copy.
void sd_copy_halfwords(u16* d, u16* s, int n)
{
    while (n--) {
        *d++ = *s++;
    }
}

// Byte fill.
void sd_memset(u8* p, int v, int n)
{
    while (n--) {
        *p++ = v;
    }
}
}
