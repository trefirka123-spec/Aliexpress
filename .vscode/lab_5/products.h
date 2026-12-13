#ifndef PRODUCTS_H
#define PRODUCTS_H
#include <stdio.h>

typedef struct Product {
    char name[100];
    char category[60];
    int quantity;
    int price;
    struct Product *next;
} Product;

typedef struct ProductList{
    Product *first;
    Product *last;
    int count;
} ProductList;

int read_line(FILE *file, char *text, int size);
int parse_number(const char *text, int *number);
int read_number(FILE *file, int *number);
int has_text(const char *text);
int read_product(Product *product);
int choose_product(const ProductList *list);

Product *get_product(ProductList *list, int number);
int append_product(ProductList *list, const Product *product);
int delete_product(ProductList *list, int number);
int edit_product(ProductList *list, int number);
int add_product(ProductList *list);
int change_product(ProductList *list, int choice);
void free_products(ProductList *list);

void print_product(const Product *product, int number);
void print_products(const ProductList *list);
void search_products(const ProductList *list);

int parse_product(char *line, Product *product);
int load_products(ProductList *list);
int save_products(const ProductList *list);

#endif
