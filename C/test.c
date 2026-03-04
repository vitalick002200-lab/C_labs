#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    system("chcp 65001 > nul");
    
    size_t block_size = 100 * 1024 * 1024; // Блок 100 Мегабайтів
    long long total_allocated = 0;

    printf("Починаю виділення пам'яті...\n");

    while (1) {
        // Виділяємо блок
        void *ptr = malloc(block_size);

        if (ptr == NULL) {
            printf("\nПам'ять закінчилася або ОС відмовила у виділенні!\n");
            break;
        }

        // ВАЖЛИВО: Заповнюємо пам'ять даними. 
        // Сучасні ОС не виділяють фізичну RAM, доки ви до неї не звернетеся.
        memset(ptr, 0, block_size);

        total_allocated += block_size;
        printf("\rЗайнято: %lld МБ", total_allocated / (1024 * 1024));
        
        // Можна додати невелику затримку, щоб встигнути подивитися в Диспетчер завдань
        // Sleep(100); 
    }

    printf("\nНатисніть Enter, щоб звільнити пам'ять і вийти...");
    getchar();

    return 0;
}