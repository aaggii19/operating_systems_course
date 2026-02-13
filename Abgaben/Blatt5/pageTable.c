#include <stdio.h>
#include <stdint.h>

#define PAGE_WIDTH 6        //number of bits to index pages
#define FRAME_WIDTH 4       //number of bits to index page frames
#define OFFSET_WIDTH 10     //number of bits within a page (frame)
#define OFFSET_MASK 0x3FF   //offset bits (lowest OFFSET_WIDTH bits) set

#define PA_BIT 0x80000000   //P/A bit, highest bit, 32-bit page table
#define PAGE_FAULT 0xFFFF   //special value indicates page fault

void binary_to_string(unsigned long int b, unsigned char k, char* s){
    int j = (int)k - 1;
    for(int i = 0; i < (int)k; i++){
        if(b >> i & 1)
            s[j--] = '1';   //write in reverse
        else
            s[j--] = '0';   //write in reverse
    }
    s[(int)k] = '\0';
}

uint_least16_t translate_address(uint_least16_t virtual, uint_least32_t const* page_table){
    if(page_table[virtual >> OFFSET_WIDTH] & PA_BIT){   //if page loaded
        uint_least16_t pfNr = page_table[virtual >> OFFSET_WIDTH] & ~PA_BIT;
        return (pfNr << OFFSET_WIDTH) | (OFFSET_MASK & virtual);
    }
    else
        return PAGE_FAULT;
}

int main(void){
    const uint_least32_t page_table[] = 
    {
        /*0*/ PA_BIT | 4,
        /*1*/ PA_BIT | 7,
        /*2*/ PA_BIT | 3,
        /*3*/ PA_BIT | 2,
        /*4*/ ~PA_BIT,
        /*5*/ PA_BIT | 0
    };

    const uint_least16_t pages[] = {5555, 4100, 2048, 2047};

    char sp[PAGE_WIDTH + OFFSET_WIDTH + 1];
    char sf[FRAME_WIDTH + OFFSET_WIDTH + 1];
    
    for(size_t i = 0; i < sizeof(pages)/sizeof(pages[0]); ++i){
        const uint_least16_t frame = translate_address(pages[i], page_table);
        binary_to_string(pages[i], PAGE_WIDTH + OFFSET_WIDTH, sp);
        binary_to_string(frame, FRAME_WIDTH + OFFSET_WIDTH, sf);
        printf("%u = %s -> %u = %s\n", pages[i] & (~PA_BIT), sp, frame, sf);
    }

    return 0;
}