#include <stdio.h>
#include <stdlib.h>

struct Employee {
    int key;
    char name[50];
    int flag;
};

int main() {
    int m, n, key, idx, orig, i, choice;
    char name[50];

    printf("Enter hash table size (m): ");
    scanf("%d", &m);

    struct Employee ht[m];
    for (i = 0; i < m; i++) {
        ht[i].flag = 0;
    }

    while (1) {
        printf("\n1. Insert\n2. Search\n3. Display\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of records (N): ");
                scanf("%d", &n);
                for (i = 0; i < n; i++) {
                    printf("Enter 4-digit key and name: ");
                    scanf("%d %s", &key, name);
                    idx = key % m;
                    orig = idx;
                    int step = 0;
                    while (ht[idx].flag == 1) {
                        step++;
                        idx = (orig + step) % m;
                        if (idx == orig) {
                            printf("Hash table full\n");
                            break;
                        }
                    }
                    if (ht[idx].flag == 0) {
                        ht[idx].key = key;
                        snprintf(ht[idx].name, sizeof(ht[idx].name), "%s", name);
                        ht[idx].flag = 1;
                    }
                }
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                idx = key % m;
                orig = idx;
                int step = 0, found = 0;
                while (ht[idx].flag != 0) {
                    if (ht[idx].key == key) {
                        printf("Found at address %02d: %d %s\n", idx, ht[idx].key, ht[idx].name);
                        found = 1;
                        break;
                    }
                    step++;
                    idx = (orig + step) % m;
                    if (idx == orig) break;
                }
                if (!found) printf("Key not found\n");
                break;

            case 3:
                printf("\nAddress\tKey\tName\n");
                for (i = 0; i < m; i++) {
                    if (ht[i].flag == 1)
                        printf("%02d\t%04d\t%s\n", i, ht[i].key, ht[i].name);
                    else
                        printf("%02d\t--\tEmpty\n", i);
                }
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}