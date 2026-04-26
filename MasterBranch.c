#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Medicine {
    int id;
    char name[50];
    int quantity;
    char expiry[15];
    float price;
};

//FILE HANDLING
void addMedicine() {
    FILE *fp = fopen("medicine.txt", "a");
    struct Medicine m;

    printf("Enter ID: ");
    scanf("%d", &m.id);
    printf("Enter Name: ");
    scanf("%s", m.name);
    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);
    printf("Enter Expiry Date (DD/MM/YYYY): ");
    scanf("%s", m.expiry);
    printf("Enter Price: ");
    scanf("%f", &m.price);

    fprintf(fp, "%d %s %d %s %.2f\n", m.id, m.name, m.quantity, m.expiry, m.price);
    fclose(fp);

    printf("Medicine added successfully!\n");
}

void displayMedicines() {
    FILE *fp = fopen("medicine.txt", "r");
    struct Medicine m;

    printf("\n--- Medicine List ---\n");

    while (fscanf(fp, "%d %s %d %s %f", &m.id, m.name, &m.quantity, m.expiry, &m.price) != EOF) {
        printf("ID: %d | Name: %s | Qty: %d | Expiry: %s | Price: %.2f\n",
               m.id, m.name, m.quantity, m.expiry, m.price);
    }

    fclose(fp);
}

//UPDATE
void updateMedicine() {
    FILE *fp = fopen("medicine.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Medicine m;
    int id, found = 0;

    printf("Enter ID to update: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s %f", &m.id, m.name, &m.quantity, m.expiry, &m.price) != EOF) {
        if (m.id == id) {
            printf("Enter new quantity: ");
            scanf("%d", &m.quantity);
            printf("Enter new price: ");
            scanf("%f", &m.price);
            found = 1;
        }
        fprintf(temp, "%d %s %d %s %.2f\n", m.id, m.name, m.quantity, m.expiry, m.price);
    }

    fclose(fp);
    fclose(temp);

    remove("medicine.txt");
    rename("temp.txt", "medicine.txt");

    if (found)
        printf("Updated successfully!\n");
    else
        printf("Medicine not found!\n");
}

//DELETE
void deleteMedicine() {
    FILE *fp = fopen("medicine.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Medicine m;
    int id, found = 0;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %s %f", &m.id, m.name, &m.quantity, m.expiry, &m.price) != EOF) {
        if (m.id != id) {
            fprintf(temp, "%d %s %d %s %.2f\n", m.id, m.name, m.quantity, m.expiry, m.price);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("medicine.txt");
    rename("temp.txt", "medicine.txt");

    if (found)
        printf("Deleted successfully!\n");
    else
        printf("Medicine not found!\n");
}

//SEARCH
void searchMedicine() {
    FILE *fp = fopen("medicine.txt", "r");
    struct Medicine m;
    char name[50];
    int found = 0;

    printf("Enter name to search: ");
    scanf("%s", name);

    while (fscanf(fp, "%d %s %d %s %f", &m.id, m.name, &m.quantity, m.expiry, &m.price) != EOF) {
        char cmp[50];
        strcpy(cmp, m.name);
        if (strcmp(strlwr(cmp), strlwr(name)) == 0) {
            printf("Found: ID:%d Qty:%d Expiry:%s Price:%.2f\n",
                   m.id, m.quantity, m.expiry, m.price);
            found = 1;
        }
    }

    if (!found)
        printf("Medicine not found!\n");

    fclose(fp);
}
int main() {
    int choice;

    while (1) {
        printf("\n==== Pharmacy Management System ====\n");
        printf("1. Add Medicine\n");
        printf("2. Display Medicines\n");
        printf("3. Update Medicine\n");
        printf("4. Delete Medicine\n");
        printf("5. Search Medicine\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMedicine(); break;
            case 2: displayMedicines(); break;
            case 3: updateMedicine(); break;
            case 4: deleteMedicine(); break;
            case 5: searchMedicine(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}