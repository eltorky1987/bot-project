#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main() {
    char chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    srand(time(NULL));

    // تشغيل لا نهائي
    while (1) {
        // طباعة سطر من الحروف
        for (int i = 0; i < 80; i++) {
            // لون أخضر
            printf("\033[0;32m");
            
            // اختيار حرف عشوائي
            printf("%c", chars[rand() % (sizeof(chars) - 1)]);
        }

        printf("\n");

        // تأخير بسيط
        usleep(30000);
    }

    return 0;
}
