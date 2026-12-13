#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "products.h"


int append_product(ProductList *list, const Product *product) {
    if (list->count == INT_MAX) {
        return 0;
    }
    
    
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return 0;  
    }
    
    
    new_node->product = *product;
    new_node->next = NULL;  
    
    
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        
        list->tail->next = new_node;
        list->tail = new_node;  
    }
    
    list->count++;
    return 1;
}


void free_list(ProductList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;  
        free(current);               
        current = next;              
    }
    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
}


void print_product(const Product *product, int number) {
    printf("%d. %s | %s | %d шт. | %d руб.\n", number, product->name,
           product->category, product->quantity, product->price);
}


void print_products(const ProductList *list) {
    if (list->count == 0) {
        printf("В каталоге пока нет товаров.\n");
        return;
    }
    
    int number = 1;
    Node *current = list->head;  
    while (current != NULL) {
        print_product(&current->product, number);
        current = current->next;  
        number++;
    }
}


void search_products(const ProductList *list) {
    char category[CATEGORY_SIZE];
    int max_price;
    printf("Категория (Enter для пропуска): ");
    if (read_line(stdin, category, sizeof(category)) != 1) {
        printf("Проверьте название категории.\n");
        return;
    }
    printf("Максимальная цена в рублях (0 для пропуска): ");
    if (!read_number(stdin, &max_price)) {
        printf("Введите целую цену в рублях.\n");
        return;
    }
    
    int found = 0;
    int number = 1;
    Node *current = list->head;
    while (current != NULL) {
        const Product *product = &current->product;
        
        if (category[0] != '\0' && strcmp(product->category, category) != 0) {
            current = current->next;
            number++;
            continue;
        }
        if (max_price > 0 && product->price > max_price) {
            current = current->next;
            number++;
            continue;
        }
        
        print_product(product, number);
        found = 1;
        current = current->next;
        number++;
    }
    
    if (!found) {
        printf("Товары не найдены.\n");
    }
}


int read_product(Product *product) {
    printf("Название товара: ");
    if (read_line(stdin, product->name, sizeof(product->name)) != 1 ||
        has_text(product->name) == 0) {
        return 0;
    }
    printf("Категория: ");
    if (read_line(stdin, product->category, sizeof(product->category)) != 1 ||
        has_text(product->category) == 0) {
        return 0;
    }
    printf("Остаток на складе: ");
    if (!read_number(stdin, &product->quantity)) {
        return 0;
    }
    printf("Цена в рублях: ");
    if (read_number(stdin, &product->price) == 0 || product->price == 0) {
        return 0;
    }
    return 1;
}


int choose_product(const ProductList *list) {
    print_products(list);
    if (list->count == 0) {
        return -1;
    }
    printf("Введите номер товара (0 для отмены): ");
    int number;
    if (!read_number(stdin, &number) || number > list->count || number < 1) {
        printf("Такого номера товара нет.\n");
        return -1;
    }
    return number - 1;  
}


static Node* get_node_at(const ProductList *list, int index) {
    Node *current = list->head;
    for (int i = 0; i < index && current != NULL; i++) {
        current = current->next;
    }
    return current;
}


int add_product(ProductList *list) {
    Product product = {0};
    if (!read_product(&product)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    if (!append_product(list, &product)) {
        printf("Недостаточно памяти.\n");
        return 0;
    }
    printf("Товар добавлен.\n");
    return 1;
}


int delete_product(ProductList *list) {
    int index = choose_product(list);
    if (index < 0) {
        return 0;
    }
    
    Node *to_delete;
    
    
    if (index == 0) {
        to_delete = list->head;
        list->head = list->head->next;  
        
        
        if (list->head == NULL) {
            list->tail = NULL;
        }
    } else {
        
        Node *prev = get_node_at(list, index - 1);
        to_delete = prev->next;
        
        
        prev->next = to_delete->next;
        
        
        if (to_delete == list->tail) {
            list->tail = prev;
        }
    }
    
    
    free(to_delete);
    list->count--;
    
    printf("Товар удалён.\n");
    return 1;
}


int edit_product(ProductList *list) {
    int index = choose_product(list);
    if (index < 0) {
        return 0;
    }
    
    
    Node *target = get_node_at(list, index);
    if (target == NULL) {
        return 0;
    }
    
    Product product = {0};
    if (!read_product(&product)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    
     
    target->product = product;
    printf("Товар изменён.\n");
    return 1;
}