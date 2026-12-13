#include <stdio.h>
#include <stdlib.h>
#include "products.h"

int main(void) {
    
    ProductList list = {NULL, NULL, 0};
    
    if (!load_products(&list)) {
        printf("Не удалось загрузить %s.\n", PRODUCTS_FILE);
        free_list(&list);  
        return 1;
    }
    
    int changed = 0;
    
    while (1) {
        printf("\n--- Алиэкспресс (товаров: %d) ---\n", list.count);
        printf("1. Показать все товары\n");
        printf("2. Поиск товаров\n");
        printf("3. Добавить товар\n");
        printf("4. Удалить товар\n");
        printf("5. Редактировать товар\n");
        printf("0. Выход\n");
        printf("Введите номер: ");
        
        int choice;
        if (!read_number(stdin, &choice)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Введите номер от 0 до 5.\n");
            continue;
        }
        
        if (choice == 0) {
            break;
        }
        
        switch (choice) {
            case 1: print_products(&list); break;
            case 2: search_products(&list); break;
            case 3: if (add_product(&list)) changed = 1; break;
            case 4: if (delete_product(&list)) changed = 1; break;
            case 5: if (edit_product(&list)) changed = 1; break;
            default: printf("Введите номер от 0 до 5.\n");
        }
    }
    
    if (changed == 1) {
        if (save_products(&list) == 0) {
            printf("Не удалось сохранить %s.\n", PRODUCTS_FILE);
            free_list(&list);  
            return 1;
        }
    }
    
    free_list(&list);  
    printf("Программа завершила работу.\n");
    return 0;
}