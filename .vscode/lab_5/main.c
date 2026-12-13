#include "products.h"

int main(void) {
    ProductList list = {0};
    
    if (!load_products(&list)) {
        printf("Не удалось загрузить %s.\n", "products.txt");
        free_products(&list);
        return 1;
    }

    int changed = 0;
    
    while (1) {
        printf("\n--- Главное меню ---\n");
        printf("Всего товаров в базе: %d\n", list.count);
        printf("1. Посмотреть каталог\n");
        printf("2. Поиск товара\n");
        printf("3. Добавить новый товар\n");
        printf("4. Удалить товар\n");
        printf("5. Редактировать товар\n");
        printf("6. Сохранить изменения\n");
        printf("0. Выйти из программы\n");
        printf("Выберите пункт: ");
        
        int choice;
        if (!read_number(stdin, &choice)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Нужно ввести число от 0 до 6.\n");
            continue;
        }
        
        if (choice == 0) {
            break;
        }
        
        if (choice == 1) {
            print_products(&list);
        } else if (choice == 2) {
            search_products(&list);
        } else if (choice == 3 && add_product(&list)) {
            changed = 1;
        } else if ((choice == 4 || choice == 5) && change_product(&list, choice)) {
            changed = 1;
        } else if (choice == 6) {
            if (save_products(&list)) {
                changed = 0;
                printf("База успешно сохранена.\n");
            } else {
                printf("Не удалось сохранить products.txt.\n");
            }
        } else if (choice > 6) {
            printf("Такого пункта нет. Введите число от 0 до 6.\n");
        }
    }

    if (changed && !save_products(&list)) {
        printf("Не удалось сохранить %s.\n", "products.txt");
        free_products(&list);
        return 1;
    }

    free_products(&list);
    return 0;
}
