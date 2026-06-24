// 定義 Memory-mapped I/O 位址
#define LED_ADDR    (*(volatile unsigned int*)0x10000000)
#define BTN_ADDR    (*(volatile unsigned int*)0x10000004)
#define SEG_ADDR    (*(volatile unsigned int*)0x10000008)

// 簡單延遲函數
void delay(int count) {
    for (int i = 0; i < count; i++) {
        __asm__("nop");
    }
}

// 簡單線性反饋移位暫存器當隨機數
unsigned int rand_seed = 12345;
unsigned int my_rand() {
    rand_seed ^= rand_seed << 13;
    rand_seed ^= rand_seed >> 17;
    rand_seed ^= rand_seed << 5;
    return rand_seed;
}

// 七段顯示器編碼（共陽，0-9）
const unsigned char seg_table[] = {
    0x40, 0x79, 0x24, 0x30, 0x19,
    0x12, 0x02, 0x78, 0x00, 0x10
};

void show_score(int score) {
    if (score > 9) score = 9;
    SEG_ADDR = seg_table[score];
}

void main() {
    int score = 0;

    for (int round = 0; round < 5; round++) {
        LED_ADDR = 0;

        int wait = (my_rand() % 4 + 1) * 500000;
        delay(wait);

        LED_ADDR = 1;

        int reaction_time = 0;
        int max_wait = 3000000;
        int pressed = 0;

        for (int t = 0; t < max_wait; t++) {
            if (BTN_ADDR & 0x1) {
                reaction_time = t;
                pressed = 1;
                break;
            }
        }

        LED_ADDR = 0;

        if (!pressed) {
            // 沒按，不加分
        } else if (reaction_time < 500000) {
            score += 3;
        } else if (reaction_time < 1500000) {
            score += 2;
        } else {
            score += 1;
        }

        show_score(score);
        delay(1000000);
    }

    show_score(score);
    while (1) {}
}
