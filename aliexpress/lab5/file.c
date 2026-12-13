#include "products.h"
#include <stdio.h>
#include <stdlib.h> 

int load_products(ProductList *list) {
    FILE *file = fopen(PRODUCTS_FILE, "r");
    if (file == NULL) {
        return 1; 
    }
    
    Product product = {0};
    
    while (1) {
        int result = read_line(file, product.name, sizeof(product.name));
        if (result == 0) {
            break; 
        }
        if (result == -1 || product.name[0] == '\0') {
            fclose(file);
            return 0;
        }
        if (read_line(file, product.category, sizeof(product.category)) != 1 ||
            product.category[0] == '\0') {
            fclose(file);
            return 0;
        }
        if (read_number(file, &product.quantity) == 0) {
            fclose(file);
            return 0;
        }
        if (read_number(file, &product.price) == 0 || product.price == 0) {
            fclose(file);
            return 0;
        }
        
        if (append_product(list, &product) == 0) {
            fclose(file);
            return 0;
        }
    }

    if (ferror(file)) {
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int save_products(const ProductList *list) {
    const char *temp = PRODUCTS_FILE ".tmp";
    FILE *file = fopen(temp, "wx");
    if (file == NULL) {
        return 0;
    }

    
    Node *current = list->head;
    while (current != NULL) {
        const Product *product = &current->product;
        
        if (fprintf(file, "%s\n%s\n%d\n%d\n", product->name, product->category,
                    product->quantity, product->price) < 0) {
            fclose(file);
            remove(temp);
            return 0;
        }
        
        current = current->next;
    }
    
    if (fclose(file) != 0) {
        remove(temp);
        return 0;
    }
    
    if (rename(temp, PRODUCTS_FILE) != 0) {
        remove(temp);
        return 0;
    }
    
    return 1;
}