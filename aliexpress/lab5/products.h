#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <stdio.h>

#define NAME_SIZE 100
#define CATEGORY_SIZE 60
#define PRODUCTS_FILE "products.txt"


typedef struct {
    char name[NAME_SIZE];
    char category[CATEGORY_SIZE];
    int quantity;
    int price;
} Product;


typedef struct Node {
    Product product;        
    struct Node *next;      
} Node;


typedef struct {
    Node *head;   
    Node *tail;   
    int count;    
} ProductList;


int read_line(FILE *file, char *text, int size);
int has_text(const char *text);
int read_number(FILE *file, int *number);


int load_products(ProductList *list);
int save_products(const ProductList *list);


int append_product(ProductList *list, const Product *product);
void print_product(const Product *product, int number);
void print_products(const ProductList *list);
void search_products(const ProductList *list);
int read_product(Product *product);
int choose_product(const ProductList *list);
int add_product(ProductList *list);
int delete_product(ProductList *list);
int edit_product(ProductList *list);


void free_list(ProductList *list);

#endif