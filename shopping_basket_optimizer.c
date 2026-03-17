/*
 ============================================================
   SMART SHOPPING BASKET OPTIMIZER
   Using 0/1 Knapsack Dynamic Programming
   Tech: C Programming
   Real-World Application: Supermarket Budget Optimizer
 ============================================================
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ─────────────────────────────────────────
//  CONSTANTS & LIMITS
// ─────────────────────────────────────────
#define MAX_PRODUCTS     100
#define MAX_BUDGET       10000
#define MAX_NAME_LEN     50
#define MAX_CATEGORY_LEN 30

// ─────────────────────────────────────────
//  DATA STRUCTURE - Product
// ─────────────────────────────────────────
typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_CATEGORY_LEN];
    int  price;         // in rupees
    int  nutrition;     // nutrition score (1-100)
    int  quantity;      // available quantity
} Product;

// ─────────────────────────────────────────
//  GLOBAL VARIABLES
// ─────────────────────────────────────────
Product products[MAX_PRODUCTS];
int     dp[MAX_PRODUCTS + 1][MAX_BUDGET + 1];
int     n;         // number of products
int     budget;    // user budget

// ─────────────────────────────────────────
//  UTILITY FUNCTIONS
// ─────────────────────────────────────────
int max(int a, int b) {
    return (a > b) ? a : b;
}

void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) printf("%c", ch);
    printf("\n");
}

void printHeader() {
    printf("\n");
    printLine('=', 60);
    printf("       SMART SHOPPING BASKET OPTIMIZER\n");
    printf("       Maximize Value Within Your Budget\n");
    printLine('=', 60);
    printf("\n");
}

void printSectionTitle(const char *title) {
    printf("\n");
    printLine('-', 60);
    printf("  %s\n", title);
    printLine('-', 60);
}

// ─────────────────────────────────────────
//  MODULE 1: LOAD DEFAULT PRODUCT CATALOG
// ─────────────────────────────────────────
void loadDefaultProducts() {
    // Fruits
    strcpy(products[0].name,     "Apple");
    strcpy(products[0].category, "Fruits");
    products[0].price     = 80;
    products[0].nutrition = 85;
    products[0].quantity  = 5;

    strcpy(products[1].name,     "Banana");
    strcpy(products[1].category, "Fruits");
    products[1].price     = 40;
    products[1].nutrition = 75;
    products[1].quantity  = 10;

    strcpy(products[2].name,     "Orange");
    strcpy(products[2].category, "Fruits");
    products[2].price     = 60;
    products[2].nutrition = 80;
    products[2].quantity  = 6;

    // Vegetables
    strcpy(products[3].name,     "Spinach");
    strcpy(products[3].category, "Vegetables");
    products[3].price     = 30;
    products[3].nutrition = 90;
    products[3].quantity  = 3;

    strcpy(products[4].name,     "Carrot");
    strcpy(products[4].category, "Vegetables");
    products[4].price     = 25;
    products[4].nutrition = 88;
    products[4].quantity  = 4;

    strcpy(products[5].name,     "Broccoli");
    strcpy(products[5].category, "Vegetables");
    products[5].price     = 55;
    products[5].nutrition = 95;
    products[5].quantity  = 2;

    // Dairy
    strcpy(products[6].name,     "Milk (1L)");
    strcpy(products[6].category, "Dairy");
    products[6].price     = 60;
    products[6].nutrition = 78;
    products[6].quantity  = 3;

    strcpy(products[7].name,     "Curd");
    strcpy(products[7].category, "Dairy");
    products[7].price     = 45;
    products[7].nutrition = 72;
    products[7].quantity  = 2;

    strcpy(products[8].name,     "Paneer (200g)");
    strcpy(products[8].category, "Dairy");
    products[8].price     = 90;
    products[8].nutrition = 82;
    products[8].quantity  = 2;

    // Grains
    strcpy(products[9].name,     "Brown Rice (1kg)");
    strcpy(products[9].category, "Grains");
    products[9].price     = 75;
    products[9].nutrition = 70;
    products[9].quantity  = 2;

    strcpy(products[10].name,     "Oats (500g)");
    strcpy(products[10].category, "Grains");
    products[10].price     = 110;
    products[10].nutrition = 88;
    products[10].quantity  = 1;

    strcpy(products[11].name,     "Whole Wheat Bread");
    strcpy(products[11].category, "Grains");
    products[11].price     = 50;
    products[11].nutrition = 65;
    products[11].quantity  = 2;

    // Protein
    strcpy(products[12].name,     "Eggs (6 pack)");
    strcpy(products[12].category, "Protein");
    products[12].price     = 70;
    products[12].nutrition = 91;
    products[12].quantity  = 2;

    strcpy(products[13].name,     "Lentils (500g)");
    strcpy(products[13].category, "Protein");
    products[13].price     = 65;
    products[13].nutrition = 87;
    products[13].quantity  = 2;

    strcpy(products[14].name,     "Chickpeas (500g)");
    strcpy(products[14].category, "Protein");
    products[14].price     = 60;
    products[14].nutrition = 85;
    products[14].quantity  = 2;

    n = 15;
}

// ─────────────────────────────────────────
//  MODULE 2: DISPLAY PRODUCT CATALOG
// ─────────────────────────────────────────
void displayCatalog() {
    printSectionTitle("PRODUCT CATALOG");
    printf("%-5s %-20s %-15s %-10s %-12s %-8s\n",
           "No.", "Product", "Category", "Price(Rs)", "Nutrition", "Qty");
    printLine('-', 75);

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-15s %-10d %-12d %-8d\n",
               i + 1,
               products[i].name,
               products[i].category,
               products[i].price,
               products[i].nutrition,
               products[i].quantity);
    }
    printLine('-', 75);
    printf("  Total Products Available: %d\n", n);
}

// ─────────────────────────────────────────
//  MODULE 3: ADD CUSTOM PRODUCT
// ─────────────────────────────────────────
void addProduct() {
    if (n >= MAX_PRODUCTS) {
        printf("  [!] Product catalog is full!\n");
        return;
    }

    printSectionTitle("ADD NEW PRODUCT");
    printf("  Product Name     : ");
    scanf("%s", products[n].name);

    printf("  Category         : ");
    scanf("%s", products[n].category);

    printf("  Price (Rs)       : ");
    scanf("%d", &products[n].price);

    printf("  Nutrition Score  : ");
    scanf("%d", &products[n].nutrition);

    printf("  Available Qty    : ");
    scanf("%d", &products[n].quantity);

    n++;
    printf("\n  [✓] Product added successfully!\n");
}

// ─────────────────────────────────────────
//  MODULE 4: KNAPSACK DP ALGORITHM
// ─────────────────────────────────────────
int runKnapsack() {
    // Initialize DP table
    for (int i = 0; i <= n; i++)
        for (int w = 0; w <= budget; w++)
            dp[i][w] = 0;

    // Fill DP table
    for (int i = 1; i <= n; i++) {
        int price     = products[i-1].price;
        int nutrition = products[i-1].nutrition;

        for (int w = 0; w <= budget; w++) {
            // Option 1: Skip this product
            dp[i][w] = dp[i-1][w];

            // Option 2: Include this product (if affordable)
            if (price <= w) {
                int includeVal = nutrition + dp[i-1][w - price];
                if (includeVal > dp[i][w])
                    dp[i][w] = includeVal;
            }
        }
    }

    return dp[n][budget];
}

// ─────────────────────────────────────────
//  MODULE 5: DISPLAY OPTIMIZED BASKET
// ─────────────────────────────────────────
void displayOptimizedBasket() {
    printSectionTitle("YOUR OPTIMIZED SHOPPING BASKET");

    printf("%-5s %-20s %-15s %-10s %-12s\n",
           "No.", "Product", "Category", "Price(Rs)", "Nutrition");
    printLine('-', 65);

    int totalPrice     = 0;
    int totalNutrition = 0;
    int itemCount      = 0;
    int w              = budget;

    // Traceback to find selected items
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            // This item was selected
            itemCount++;
            totalPrice     += products[i-1].price;
            totalNutrition += products[i-1].nutrition;

            printf("%-5d %-20s %-15s %-10d %-12d\n",
                   itemCount,
                   products[i-1].name,
                   products[i-1].category,
                   products[i-1].price,
                   products[i-1].nutrition);

            w -= products[i-1].price;
        }
    }

    printLine('-', 65);
    printf("  Total Items      : %d\n",   itemCount);
    printf("  Total Spent      : Rs. %d\n", totalPrice);
    printf("  Budget Remaining : Rs. %d\n", budget - totalPrice);
    printf("  Total Nutrition  : %d pts\n", totalNutrition);
    printLine('=', 65);
}

// ─────────────────────────────────────────
//  MODULE 6: SAVINGS CALCULATOR
// ─────────────────────────────────────────
void savingsCalculator() {
    printSectionTitle("SAVINGS CALCULATOR");

    // Calculate total if all items bought
    int totalAll = 0;
    for (int i = 0; i < n; i++)
        totalAll += products[i].price;

    int w = budget;
    int totalSpent = 0;
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            totalSpent += products[i-1].price;
            w -= products[i-1].price;
        }
    }

    int savings = budget - totalSpent;
    float efficiency = (totalSpent > 0)
                       ? ((float)dp[n][budget] / totalSpent) * 100
                       : 0;

    printf("  Your Budget          : Rs. %d\n",   budget);
    printf("  Amount Spent         : Rs. %d\n",   totalSpent);
    printf("  Amount Saved         : Rs. %d\n",   savings);
    printf("  Total Catalog Value  : Rs. %d\n",   totalAll);
    printf("  Nutrition Efficiency : %.2f pts/Rs\n", efficiency / 100);
    printf("  Max Nutrition Score  : %d pts\n",   dp[n][budget]);
}

// ─────────────────────────────────────────
//  MODULE 7: CATEGORY-WISE SUMMARY
// ─────────────────────────────────────────
void categorySummary() {
    printSectionTitle("CATEGORY-WISE BASKET SUMMARY");

    char categories[10][MAX_CATEGORY_LEN];
    int  catCount    = 0;
    int  catSpend[10]  = {0};
    int  catNutr[10]   = {0};
    int  catItems[10]  = {0};

    int w = budget;

    // Collect selected items
    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            char *cat = products[i-1].category;

            // Find or create category
            int found = -1;
            for (int c = 0; c < catCount; c++) {
                if (strcmp(categories[c], cat) == 0) {
                    found = c;
                    break;
                }
            }
            if (found == -1) {
                strcpy(categories[catCount], cat);
                found = catCount++;
            }

            catSpend[found] += products[i-1].price;
            catNutr[found]  += products[i-1].nutrition;
            catItems[found]++;

            w -= products[i-1].price;
        }
    }

    printf("%-15s %-10s %-12s %-12s\n",
           "Category", "Items", "Spent(Rs)", "Nutrition");
    printLine('-', 55);

    for (int c = 0; c < catCount; c++) {
        printf("%-15s %-10d %-12d %-12d\n",
               categories[c],
               catItems[c],
               catSpend[c],
               catNutr[c]);
    }
    printLine('-', 55);
}

// ─────────────────────────────────────────
//  MODULE 8: COMPARE BUDGETS
// ─────────────────────────────────────────
void compareBudgets() {
    printSectionTitle("BUDGET COMPARISON ANALYSIS");

    int testBudgets[] = {100, 200, 300, 400, 500};
    int levels        = 5;

    printf("%-15s %-15s %-15s\n", "Budget (Rs)", "Max Nutrition", "Efficiency");
    printLine('-', 50);

    int savedBudget = budget;

    for (int b = 0; b < levels; b++) {
        if (testBudgets[b] > savedBudget) break;

        budget = testBudgets[b];
        int score = runKnapsack();
        float eff = (budget > 0) ? (float)score / budget : 0;

        printf("%-15d %-15d %.4f pts/Rs\n", budget, score, eff);
    }

    // Restore original budget & rerun
    budget = savedBudget;
    runKnapsack();

    printLine('-', 50);
    printf("  Higher budget = more nutrition, but efficiency may vary\n");
}

// ─────────────────────────────────────────
//  MODULE 9: SEARCH PRODUCT
// ─────────────────────────────────────────
void searchProduct() {
    printSectionTitle("SEARCH PRODUCT");

    char keyword[MAX_NAME_LEN];
    printf("  Enter product name to search: ");
    scanf("%s", keyword);

    int found = 0;
    printf("\n%-5s %-20s %-15s %-10s %-12s\n",
           "No.", "Product", "Category", "Price(Rs)", "Nutrition");
    printLine('-', 65);

    for (int i = 0; i < n; i++) {
        // Simple substring search (case-sensitive)
        if (strstr(products[i].name, keyword) != NULL) {
            printf("%-5d %-20s %-15s %-10d %-12d\n",
                   i + 1,
                   products[i].name,
                   products[i].category,
                   products[i].price,
                   products[i].nutrition);
            found++;
        }
    }

    if (found == 0)
        printf("  [!] No product found with keyword: %s\n", keyword);
    else
        printf("\n  Found %d result(s).\n", found);
}

// ─────────────────────────────────────────
//  MODULE 10: DISPLAY RECEIPT
// ─────────────────────────────────────────
void printReceipt() {
    printLine('*', 50);
    printf("*%*s*\n", 48, "");
    printf("*       SUPERMART SHOPPING RECEIPT          *\n");
    printf("*%*s*\n", 48, "");
    printLine('*', 50);

    int totalPrice     = 0;
    int totalNutrition = 0;
    int itemCount      = 0;
    int w              = budget;

    printf("\n%-25s %10s %10s\n", "Item", "Price(Rs)", "Nutrition");
    printLine('-', 50);

    for (int i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            printf("%-25s %10d %10d\n",
                   products[i-1].name,
                   products[i-1].price,
                   products[i-1].nutrition);
            totalPrice     += products[i-1].price;
            totalNutrition += products[i-1].nutrition;
            itemCount++;
            w -= products[i-1].price;
        }
    }

    printLine('-', 50);
    printf("%-25s %10d\n", "TOTAL AMOUNT", totalPrice);
    printf("%-25s %10d\n", "BUDGET", budget);
    printf("%-25s %10d\n", "BALANCE", budget - totalPrice);
    printf("%-25s %10d\n", "TOTAL NUTRITION", totalNutrition);
    printLine('*', 50);
    printf("*    Thank you for shopping with us!        *\n");
    printf("*    Your health is our priority!           *\n");
    printLine('*', 50);
}

// ─────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────
void displayMenu() {
    printSectionTitle("MAIN MENU");
    printf("  1. View Product Catalog\n");
    printf("  2. Add New Product\n");
    printf("  3. Search Product\n");
    printf("  4. Optimize My Basket (Run Knapsack)\n");
    printf("  5. View Optimized Basket\n");
    printf("  6. Category-wise Summary\n");
    printf("  7. Savings Calculator\n");
    printf("  8. Budget Comparison Analysis\n");
    printf("  9. Print Receipt\n");
    printf("  0. Exit\n");
    printLine('-', 60);
    printf("  Enter your choice: ");
}

// ─────────────────────────────────────────
//  MAIN FUNCTION
// ─────────────────────────────────────────
int main() {
    int choice;
    int optimized = 0;  // flag to check if knapsack has been run

    printHeader();

    // Load default product catalog
    loadDefaultProducts();

    // Get user budget
    printf("  Enter your shopping budget (Rs): ");
    scanf("%d", &budget);

    if (budget <= 0 || budget > MAX_BUDGET) {
        printf("  [!] Invalid budget. Please enter between 1 and %d.\n", MAX_BUDGET);
        return 1;
    }

    printf("\n  [✓] Budget set to Rs. %d\n", budget);
    printf("  [✓] %d products loaded into catalog.\n", n);

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayCatalog();
                break;

            case 2:
                addProduct();
                optimized = 0;  // Reset optimization after adding product
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                printf("\n  [*] Running Knapsack DP Algorithm...\n");
                int maxNutrition = runKnapsack();
                optimized = 1;
                printf("  [✓] Optimization complete!\n");
                printf("  [✓] Maximum Nutrition Score: %d pts\n", maxNutrition);
                break;

            case 5:
                if (!optimized) {
                    printf("\n  [!] Please run optimization first (Option 4).\n");
                } else {
                    displayOptimizedBasket();
                }
                break;

            case 6:
                if (!optimized) {
                    printf("\n  [!] Please run optimization first (Option 4).\n");
                } else {
                    categorySummary();
                }
                break;

            case 7:
                if (!optimized) {
                    printf("\n  [!] Please run optimization first (Option 4).\n");
                } else {
                    savingsCalculator();
                }
                break;

            case 8:
                compareBudgets();
                optimized = 1;
                break;

            case 9:
                if (!optimized) {
                    printf("\n  [!] Please run optimization first (Option 4).\n");
                } else {
                    printReceipt();
                }
                break;

            case 0:
                printf("\n");
                printLine('=', 60);
                printf("  Thank you for using Smart Shopping Basket Optimizer!\n");
                printf("  Stay healthy, shop smart!\n");
                printLine('=', 60);
                printf("\n");
                break;

            default:
                printf("\n  [!] Invalid choice. Please enter 0-9.\n");
        }

    } while (choice != 0);

    return 0;
}
