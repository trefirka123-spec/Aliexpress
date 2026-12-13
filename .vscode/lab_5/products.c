#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "products.h"

int append_product(ProductList *list, const Product *product) {
    if (list->count == INT_MAX) {
        return 0;
    }
    Product *node = malloc(sizeof(Product));
    if (node == NULL) {
        return 0;
    }

    *node = *product;
    node->next = NULL;
    if (list->last == NULL) {
        list->first = node;
    } else {
        list->last->next = node;
    }
    list->last = node;
    list->count++;
    return 1;
}

void free_products(ProductList *list) {
    Product *product = list->first;
    while (product != NULL) {
        Product *next = product->next;
        free(product);
        product = next;
    }
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

Product *get_product(ProductList *list, int number) {
    if (number < 1 || number > list->count) {
        return NULL;
    }

    Product *product = list->first;
    for (int i = 1; i < number; i++) {
        product = product->next;
    }
    return product;
}

int delete_product(ProductList *list, int number) {
    if (number < 1 || number > list->count) {
        return 0;
    }
    Product *node;
    Product *previous = get_product(list, number - 1);
    if (previous == NULL) {
        node = list->first;
        list->first = node->next;
    } else {
        node = previous->next;
        previous->next = node->next;
    }
    if (node == list->last) {
        list->last = previous;
    }
    free(node);
    list->count--;
    return 1;
}

int edit_product(ProductList *list, int number) {
    Product *product = get_product(list, number);
    Product updated = {0};
    if (product == NULL || !read_product(&updated)) {
        return 0;
    }
    updated.next = product->next;
    *product = updated;
    return 1;
}

void print_product(const Product *product, int number) {
    printf("%3d | %7d | %10d | %s (%s)\n",
           number, product->quantity, product->price, product->name, product->category);
}

void print_products(const ProductList *list) {
    if (list->first == NULL) {
        printf("В базе пока нет товаров.\n");
        return;
    }
    printf("  № | Остаток | Цена, руб. | Товар (категория)\n");
    int number = 0;
    for (const Product *product = list->first; product != NULL; product = product->next) {
        number++;
        print_product(product, number);
    }
}

void search_products(const ProductList *list) {
    char category[60];
    int max_price;
    printf("Категория (Enter для пропуска): ");
    if (read_line(stdin, category, sizeof(category)) != 1) {
        printf("Некорректное название категории.\n");
        return;
    }
    printf("Максимальная цена (0 для пропуска): ");
    if (!read_number(stdin, &max_price)) {
        printf("Некорректная цена.\n");
        return;
    }

    int found = 0;
    int number = 0;
    for (const Product *product = list->first; product != NULL; product = product->next) {
        number++;
        if (category[0] != '\0' && strcmp(product->category, category) != 0) {
            continue;
        }
        if (max_price > 0 && product->price > max_price) {
            continue;
        }
        if (!found) {
            printf("  № | Остаток | Цена, руб. | Товар (категория)\n");
        }
        print_product(product, number);
        found = 1;
    }
    if (!found) {
        printf("Товары не найдены.\n");
    }
}

int read_line(FILE *file, char *text, int size) {
    int ch = fgetc(file);
    if (ch == EOF) {
        return 0;
    }

    int i = 0;
    int result = 1;
    while (ch != '\n' && ch != EOF) {
        if (ch == '\r') {
            ch = fgetc(file);
            continue;
        }
        if (i == size - 1 || ch == '\0') {
            result = -1;
        } else {
            text[i] = (char)ch;
            i++;
        }
        ch = fgetc(file);
    }
    text[i] = '\0';
    return result;
}

int has_text(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return 1;
        }
    }
    return 0;
}

int parse_number(const char *text, int *number) {
    if (text[0] == '\0') {
        return 0;
    }

    int value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        int digit = text[i] - '0';
        if (value > (INT_MAX - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *number = value;
    return 1;
}

int read_number(FILE *file, int *number) {
    char text[11];
    if (read_line(file, text, sizeof(text)) != 1) {
        return 0;
    }
    return parse_number(text, number);
}

int read_product(Product *product) {
    printf("Название товара: ");
    if (read_line(stdin, product->name, sizeof(product->name)) != 1 ||
        !has_text(product->name) || strchr(product->name, '#') != NULL) {
        return 0;
    }
    printf("Категория: ");
    if (read_line(stdin, product->category, sizeof(product->category)) != 1 ||
        !has_text(product->category) || strchr(product->category, '#') != NULL) {
        return 0;
    }
    printf("Остаток на складе: ");
    if (!read_number(stdin, &product->quantity)) {
        return 0;
    }
    printf("Цена в рублях: ");
    if (!read_number(stdin, &product->price) || product->price == 0) {
        return 0;
    }
    return 1;
}

int choose_product(const ProductList *list) {
    print_products(list);
    if (list->count == 0) {
        return 0;
    }

    int number;
    printf("Номер товара (0 для отмены): ");
    if (!read_number(stdin, &number) || number > list->count) {
        printf("Такого номера товара нет.\n");
        return 0;
    }
    return number;
}

int parse_product(char *line, Product *product) {
    char *category = strchr(line, '#');
    if (category == NULL) {
        return 0;
    }
    *category = '\0';
    category++;

    char *quantity = strchr(category, '#');
    if (quantity == NULL) {
        return 0;
    }
    *quantity = '\0';
    quantity++;

    char *price = strchr(quantity, '#');
    if (price == NULL) {
        return 0;
    }
    *price = '\0';
    price++;

    if (strlen(line) >= sizeof(product->name) || !has_text(line)) {
        return 0;
    }
    if (strlen(category) >= sizeof(product->category) || !has_text(category)) {
        return 0;
    }
    if (!parse_number(quantity, &product->quantity)) {
        return 0;
    }
    if (!parse_number(price, &product->price) || product->price == 0) {
        return 0;
    }

    strcpy(product->name, line);
    strcpy(product->category, category);
    return 1;
}

int load_products(ProductList *list) {
    FILE *file = fopen("products.txt", "a+");
    if (file == NULL) {
        return 0;
    }
    rewind(file);

    Product product = {0};
    // Два текстовых поля, два целых числа и три разделителя.
    char line[sizeof(product.name) + sizeof(product.category) + 2 * 11 + 3];
    int ok = 0;
    while (1) {
        int result = read_line(file, line, sizeof(line));
        if (result == 0) {
            ok = !ferror(file);
            break;
        }
        if (result != 1) {
            break;
        }
        if (strchr(line, '#') != NULL) {
            if (!parse_product(line, &product)) {
                break;
            }
        } else {
            // Старый формат хранит каждое поле на отдельной строке.
            if (strlen(line) >= sizeof(product.name) || !has_text(line)) {
                break;
            }
            strcpy(product.name, line);
            if (read_line(file, product.category, sizeof(product.category)) != 1 ||
                !has_text(product.category) || strchr(product.category, '#') != NULL) {
                break;
            }
            if (!read_number(file, &product.quantity)) {
                break;
            }
            if (!read_number(file, &product.price) || product.price == 0) {
                break;
            }
        }
        if (!append_product(list, &product)) {
            break;
        }
    }
    fclose(file);
    return ok;
}

int save_products(const ProductList *list) {
    const char *temp = "products.txt.tmp";
    FILE *file = fopen(temp, "wx");
    if (file == NULL) {
        return 0;
    }

    for (const Product *product = list->first; product != NULL; product = product->next) {
        if (fprintf(file, "%s#%s#%d#%d\n", product->name, product->category,
                    product->quantity, product->price) < 0) {
            fclose(file);
            remove(temp);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        remove(temp);
        return 0;
    }
    if (rename(temp, "products.txt") != 0) {
        remove(temp);
        return 0;
    }
    return 1;
}

int add_product(ProductList *list) {
    Product product = {0};
    if (!read_product(&product)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    if (!append_product(list, &product)) {
        printf("Не удалось добавить товар.\n");
        return 0;
    }
    printf("Товар добавлен.\n");
    return 1;
}

int change_product(ProductList *list, int choice) {
    int number = choose_product(list);
    if (number == 0) {
        return 0;
    }

    if (choice == 4) {
        if (delete_product(list, number)) {
            printf("Товар удалён.\n");
            return 1;
        }
        return 0;
    }

    if (!edit_product(list, number)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    printf("Товар изменён.\n");
    return 1;
}
