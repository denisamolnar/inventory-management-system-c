
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <errno.h>

#define MAX_PRODUCTS 100
#define MAX_NAME 50
#define DATA_FILE "products.txt"

struct Product {
    int id;
    char name[MAX_NAME];
    double price;
    int stock;
};

// Reads a complete line
int readLine(FILE *stream, char *buffer, int size) {
    if (fgets(buffer, size, stream) == NULL) {
        return feof(stream) ? 0 : -1;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != NULL) {
        *newline = '\0';
    } else if (!feof(stream)) {
        int c;

        while ((c = fgetc(stream)) != '\n' && c != EOF) {
        }

        return -1;
    }

    return 1;
}

// Converts text to an integer
int parseInt(const char *text, int *value) {
    char *end;
    errno = 0;

    long number = strtol(text, &end, 10);

    if (end == text || *end != '\0' ||
        errno == ERANGE ||
        number < INT_MIN || number > INT_MAX) {
        return 0;
    }

    *value = (int)number;
    return 1;
}

// Converts text to a double
int parseDouble(const char *text, double *value) {
    char *end;
    errno = 0;

    double number = strtod(text, &end);

    if (end == text || *end != '\0' ||
        errno == ERANGE || !isfinite(number)) {
        return 0;
    }

    *value = number;
    return 1;
}

// Reads an integer from the user
int readInt(const char *message, int *value) {
    char buffer[256];

    printf("%s", message);

    return readLine(stdin, buffer, sizeof(buffer)) == 1 &&
           parseInt(buffer, value);
}

// Reads a decimal number from the user
int readDouble(const char *message, double *value) {
    char buffer[256];

    printf("%s", message);

    return readLine(stdin, buffer, sizeof(buffer)) == 1 &&
           parseDouble(buffer, value);
}

// Searches for a product by ID
int findProduct(struct Product *products, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (products[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Displays product information
void displayProduct(struct Product product) {
    printf("ID: %d\n", product.id);
    printf("Name: %s\n", product.name);
    printf("Price: %.2f CHF\n", product.price);
    printf("Stock: %d\n", product.stock);
}

// Adds a new product
void addProduct(struct Product *products, int *count) {
    struct Product newProduct;
    char name[256];

    if (*count >= MAX_PRODUCTS) {
        printf("Maximum product capacity reached!\n");
        return;
    }

    if (!readInt("Enter product ID: ", &newProduct.id) ||
        newProduct.id <= 0) {
        printf("Invalid ID!\n");
        return;
    }

    // Check for duplicate IDs
    if (findProduct(products, *count, newProduct.id) != -1) {
        printf("A product with this ID already exists!\n");
        return;
    }

    printf("Enter product name: ");

    if (readLine(stdin, name, sizeof(name)) != 1 ||
        strlen(name) == 0 ||
        strlen(name) >= MAX_NAME) {
        printf("Invalid product name!\n");
        return;
    }

    strcpy(newProduct.name, name);

    if (!readDouble("Enter product price: ", &newProduct.price) ||
        newProduct.price <= 0) {
        printf("Price must be positive!\n");
        return;
    }

    if (!readInt("Enter product stock: ", &newProduct.stock) ||
        newProduct.stock < 0) {
        printf("Stock cannot be negative!\n");
        return;
    }

    products[*count] = newProduct;
    (*count)++;

    printf("\nProduct added successfully!\n");
    displayProduct(newProduct);
}

// Displays all available products
void displayProducts(struct Product *products, int count) {
    if (count == 0) {
        printf("No products available!\n");
        return;
    }

    printf("\n========== PRODUCT LIST ==========\n");

    for (int i = 0; i < count; i++) {
        displayProduct(products[i]);
        printf("----------------------------------\n");
    }
}

// Restocks an existing product
void restockProduct(struct Product *products, int count,
                    int id, int quantity) {

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    if (quantity > INT_MAX - products[index].stock) {
        printf("Stock limit exceeded!\n");
        return;
    }

    products[index].stock += quantity;

    printf("Product restocked successfully!\n");
    printf("New stock: %d\n", products[index].stock);
}

// Calculates the value of the inventory
void displayInventory(struct Product *products, int count) {
    double totalValue = 0;

    if (count == 0) {
        printf("Inventory is empty!\n");
        return;
    }

    printf("\n========== INVENTORY VALUE ==========\n");

    for (int i = 0; i < count; i++) {
        double value = products[i].price * products[i].stock;

        printf("%s | Value: %.2f CHF\n",
               products[i].name, value);

        totalValue += value;
    }

    printf("-------------------------------------\n");
    printf("Total inventory value: %.2f CHF\n", totalValue);
}

// Updates a product price by its position
void updatePriceByIndex(struct Product *products, int count,
                        int index, double newPrice) {

    if (index < 0 || index >= count) {
        printf("Invalid product position!\n");
        return;
    }

    if (!isfinite(newPrice) || newPrice <= 0) {
        printf("Invalid price!\n");
        return;
    }

    products[index].price = newPrice;

    printf("Price updated successfully!\n");
    printf("New price: %.2f CHF\n", newPrice);
}

// Updates a product price by ID
void updatePrice(struct Product *products, int count,
                 int id, double newPrice) {

    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    updatePriceByIndex(products, count, index, newPrice);
}

// Applies a percentage discount
void applyDiscount(struct Product *products, int count,
                   int id, double percentage) {

    if (!isfinite(percentage) ||
        percentage < 0 || percentage >= 100) {
        printf("Invalid discount percentage!\n");
        return;
    }

    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    double newPrice = products[index].price *
                      (1.0 - percentage / 100.0);

    updatePriceByIndex(products, count, index, newPrice);
}

// Sells a product
int sellProduct(struct Product *products, int count,
                int id, int quantity) {

    int index = findProduct(products, count, id);

    if (index == -1) {
        printf("Product not found!\n");
        return 0;
    }

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
        return 0;
    }

    if (products[index].stock < quantity) {
        printf("Insufficient stock!\n");
        return 0;
    }

    double total = products[index].price * quantity;

    products[index].stock -= quantity;

    printf("Sale completed successfully!\n");
    printf("Total: %.2f CHF\n", total);
    printf("Remaining stock: %d\n", products[index].stock);

    return 1;
}

// Processes an order containing multiple products
int processOrder(struct Product *products, int count,
                 int *ids, int *quantities, int orderCount) {

    if (orderCount <= 0 || orderCount > MAX_PRODUCTS ||
        count <= 0 || count > MAX_PRODUCTS) {
        printf("Invalid order!\n");
        return 0;
    }

    int requiredQuantities[MAX_PRODUCTS] = {0};
    double total = 0;

    // STEP 1: Validate the entire order
    for (int i = 0; i < orderCount; i++) {

        int index = findProduct(products, count, ids[i]);

        if (index == -1) {
            printf("Product ID %d not found!\n", ids[i]);
            return 0;
        }

        if (quantities[i] <= 0) {
            printf("Invalid quantity!\n");
            return 0;
        }

        if (quantities[i] >
            products[index].stock - requiredQuantities[index]) {

            printf("Insufficient stock for %s!\n",
                   products[index].name);

            return 0;
        }

        requiredQuantities[index] += quantities[i];
    }

    // STEP 2: Calculate the total order price
    for (int i = 0; i < count; i++) {
        total += products[i].price * requiredQuantities[i];
    }

    // STEP 3: Update stock after successful validation
    for (int i = 0; i < count; i++) {
        products[i].stock -= requiredQuantities[i];
    }

    printf("\nOrder processed successfully!\n");
    printf("Total order value: %.2f CHF\n", total);

    return 1;
}

// Deletes a product by ID
void deleteProduct(struct Product *products, int *count, int id) {
    int index = findProduct(products, *count, id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        products[i] = products[i + 1];
    }

    (*count)--;

    printf("Product deleted successfully!\n");
}

// Saves products to a text file
int saveProducts(struct Product *products, int count) {
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL) {
        printf("Error opening data file!\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {

        if (fprintf(file, "%d\n%s\n%.17g\n%d\n",
                    products[i].id,
                    products[i].name,
                    products[i].price,
                    products[i].stock) < 0) {

            fclose(file);
            printf("Error saving products!\n");
            return 0;
        }
    }

    if (fclose(file) == EOF) {
        printf("Error saving products!\n");
        return 0;
    }

    printf("Products saved successfully!\n");

    return 1;
}

// Loads saved products from a text file
int loadProducts(struct Product *products) {
    FILE *file = fopen(DATA_FILE, "r");

    if (file == NULL) {
        if (errno == ENOENT) {
            printf("Starting with an empty inventory.\n");
            return 0;
        }

        printf("Unable to open the data file!\n");
        return -1;
    }

    int count = 0;
    int result;
    char buffer[256];
    struct Product product;

    while ((result = readLine(file, buffer, sizeof(buffer))) == 1) {

        if (count >= MAX_PRODUCTS ||
            !parseInt(buffer, &product.id) ||
            product.id <= 0 ||
            findProduct(products, count, product.id) != -1) {

            fclose(file);
            return -1;
        }

        if (readLine(file, buffer, sizeof(buffer)) != 1 ||
            strlen(buffer) == 0 ||
            strlen(buffer) >= MAX_NAME) {

            fclose(file);
            return -1;
        }

        strcpy(product.name, buffer);

        if (readLine(file, buffer, sizeof(buffer)) != 1 ||
            !parseDouble(buffer, &product.price) ||
            product.price <= 0) {

            fclose(file);
            return -1;
        }

        if (readLine(file, buffer, sizeof(buffer)) != 1 ||
            !parseInt(buffer, &product.stock) ||
            product.stock < 0) {

            fclose(file);
            return -1;
        }

        products[count++] = product;
    }

    fclose(file);

    if (result == -1) {
        return -1;
    }

    printf("%d products loaded successfully!\n", count);

    return count;
}

// Displays the main application menu
void displayMenu(void) {
    printf("\n======================================\n");
    printf("     INVENTORY MANAGEMENT SYSTEM\n");
    printf("======================================\n");

    printf("1. Display all products\n");
    printf("2. Search product by ID\n");
    printf("3. Add a new product\n");
    printf("4. Update product price\n");
    printf("5. Apply a discount\n");
    printf("6. Sell a product\n");
    printf("7. Display inventory value\n");
    printf("8. Process a multi-product order\n");
    printf("9. Restock a product\n");
    printf("10. Delete a product\n");
    printf("11. Save products\n");
    printf("0. Exit\n");

    printf("======================================\n");
}

// Main application
int main(void) {
    struct Product products[MAX_PRODUCTS];

    int count = loadProducts(products);

    if (count == -1) {
        printf("Invalid or corrupted data file!\n");
        return 1;
    }

    int choice;
    int id;
    int quantity;

    double newPrice;
    double percentage;

    do {
        displayMenu();

        if (!readInt("Select an option: ", &choice)) {

            if (feof(stdin) || ferror(stdin)) {
                break;
            }

            printf("Invalid option!\n");
            choice = -1;
            continue;
        }

        switch (choice) {

            case 1:
                displayProducts(products, count);
                break;

            case 2: {
                if (!readInt("Enter product ID: ", &id)) {
                    printf("Invalid ID!\n");
                    break;
                }

                int index = findProduct(products, count, id);

                if (index != -1) {
                    printf("\nProduct found!\n");
                    displayProduct(products[index]);
                } else {
                    printf("Product not found!\n");
                }

                break;
            }

            case 3:
                addProduct(products, &count);
                break;

            case 4:
                if (readInt("Enter product ID: ", &id) &&
                    readDouble("Enter new price: ", &newPrice)) {

                    updatePrice(products, count, id, newPrice);

                } else {
                    printf("Invalid input!\n");
                }

                break;

            case 5:
                if (readInt("Enter product ID: ", &id) &&
                    readDouble("Enter discount percentage: ",
                               &percentage)) {

                    applyDiscount(products, count, id, percentage);

                } else {
                    printf("Invalid input!\n");
                }

                break;

            case 6:
                if (readInt("Enter product ID: ", &id) &&
                    readInt("Enter quantity: ", &quantity)) {

                    sellProduct(products, count, id, quantity);

                } else {
                    printf("Invalid input!\n");
                }

                break;

            case 7:
                displayInventory(products, count);
                break;

            case 8: {
                int orderCount;
                int orderIds[MAX_PRODUCTS];
                int orderQuantities[MAX_PRODUCTS];
                int valid = 1;

                if (!readInt("Number of products: ", &orderCount) ||
                    orderCount <= 0 ||
                    orderCount > MAX_PRODUCTS) {

                    printf("Invalid number of products!\n");
                    break;
                }

                for (int i = 0; i < orderCount; i++) {

                    printf("\nProduct %d\n", i + 1);

                    if (!readInt("Product ID: ", &orderIds[i]) ||
                        !readInt("Quantity: ", &orderQuantities[i]) ||
                        orderQuantities[i] <= 0) {

                        printf("Invalid input!\n");
                        valid = 0;
                        break;
                    }
                }

                if (valid) {
                    processOrder(
                        products,
                        count,
                        orderIds,
                        orderQuantities,
                        orderCount
                    );
                }

                break;
            }

            case 9:
                if (readInt("Enter product ID: ", &id) &&
                    readInt("Enter restock quantity: ", &quantity)) {

                    restockProduct(products, count, id, quantity);

                } else {
                    printf("Invalid input!\n");
                }

                break;

            case 10:
                if (readInt("Enter product ID: ", &id)) {
                    deleteProduct(products, &count, id);
                } else {
                    printf("Invalid ID!\n");
                }

                break;

            case 11:
                saveProducts(products, count);
                break;

            case 0:
                break;

            default:
                printf("Invalid option! Please try again.\n");
        }

    } while (choice != 0);

    // Automatically save products before exiting
    if (!saveProducts(products, count)) {
        return 1;
    }

    printf("Thank you for using Inventory Management System!\n");

    return 0;
}
