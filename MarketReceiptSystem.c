#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 30


double calculate_subtotal(const int quantities[], const double prices[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += quantities[i] * prices[i];
    }
    return total;
}

void draw_line(int width) {
    for (int i = 0; i < width; i++) putchar('-');
    putchar('\n');
}

void print_receipt (
    char names[][MAX_NAME_LEN + 1],
    const int quantities[],
    const double prices[],
    int n,
    double tax_rate
) {
    time_t t = time(NULL);
    struct tm*lt = localtime(&t);

    printf("\n");
    draw_line(60);
    printf("               SUPERMARKET RECEIPT\n");
    printf("  Date: %02d-%02d-%04d  Time: %02d:%02d:%02d\n",
    lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900,
lt->tm_hour, lt->tm_min, lt->tm_sec);
draw_line(60);

for (int i = 0; i < n; i++) {
    double total_line = quantities[i] * prices[i];
    printf("%-30.30s %8d %10.2f %10.2f\n",
    names[i],quantities[i], prices[i], total_line);
}
draw_line(60);

double subtotal = calculate_subtotal(quantities, prices, n);
double tax_amount = subtotal * tax_rate;
double grand_total = subtotal + tax_amount;

printf("%-40s %10s %10.2f\n","","Subtotal:", subtotal);
printf("%-40s %10s %10.2f\n","","Tax (%):", tax_rate * 100.0);
printf("%-40s %10s %10.2f\n","","Tax Amount:", tax_amount);
draw_line(60);
printf("%-40s %10s %10.2f\n","","GRAND TOTAL:", grand_total);
draw_line(60);
printf("Thank you for shopping with us!\n");
draw_line(60);
}

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main(void) {
    char names[MAX_ITEMS][MAX_NAME_LEN + 1];
    int quantities[MAX_ITEMS];
    double prices[MAX_ITEMS];

    int n;
    double tax_rate = 0.20;

    printf("How many products will you enter? (1-%d): ",MAX_ITEMS);
    if(scanf("%d",&n) != 1 || n < 1 || n > MAX_ITEMS) {
        fprintf(stderr, "Invalid number of products!\n");
        return 1;
    }
    clear_input();

    char choice;
    printf("Default tax rate is %.0f%%. Change it? (Y/y = yes): ", tax_rate * 100);
    if (scanf(" %c", &choice)== 1 && (choice == 'Y' || choice == 'y')) {
        double percent;
        printf("Enter new tax percentage (e.g., 10, 20, 1.5): ");
        if(scanf("%lf", &percent) == 1 && percent >= 0.0) {
            tax_rate = percent / 100.0;
        } else {
            printf("Invalid input, default tax rate will be used.\n");
        }

    }
    clear_input();

    for(int i = 0; i < n; i++) {
        printf("\n[%d/%d] Product name (max %d chars): ", i + 1, n, MAX_NAME_LEN);
        if (fgets(names[i], sizeof(names[i]),stdin) == NULL) {
            fprintf(stderr, "Error reading product name!\n");
            return 1;
        }
        size_t len = strlen(names[i]);
        if(len > 0 && names[i][len - 1] == '\n') names[i][len - 1] = '\0';
        if (names[i][0] == '\0') {
            printf("Product name cannot be empty! Try again.\n");
            i--;
            continue;
        }
        printf("Quantity: ");
        if(scanf("%d", &quantities[i]) != 1 || quantities[i] < 0) {
            printf("Invalid quantity! Try again.\n");
            clear_input();
            i--;
            continue;
        }

        printf("Unit price ($): ");
        if(scanf("%lf", &prices[i]) != 1 || prices[i] < 0.0) {
            printf("Invalid price! Try again. \n");
            clear_input();
            i--;
            continue;
        }
        clear_input();  
    }
    print_receipt(names, quantities, prices, n, tax_rate);
    return 0;
}