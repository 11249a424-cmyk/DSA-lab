#include <stdio.h>

// Function to display array
void display(int arr[], int n) {
    printf("Array elements: ");
    for(int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Function to insert element
int insert(int arr[], int n, int pos, int val) {
    for(int i = n; i > pos; i--) {
        arr[i] = arr[i - 1];
    }
    arr[pos] = val;
    return n + 1;
}

// Function to delete element
int delete(int arr[], int n, int pos) {
    for(int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    return n - 1;
}

// Function to search element
int search(int arr[], int n, int key) {
    for(int i = 0; i < n; i++) {
        if(arr[i] == key)
            return i;
    }
    return -1;
}

// Function to sort array (Bubble Sort)
void sort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[100], n, choice, pos, val, key;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);
    for(int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    while(1) {
        printf("\n----- Array Operations Menu -----\n");
        printf("1. Display\n");
        printf("2. Insert\n");
        printf("3. Delete\n");
        printf("4. Search\n");
        printf("5. Update\n");
        printf("6. Sort\n");
        printf("7. Sum & Average\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                display(arr, n);
                break;
            case 2:
                printf("Enter position (0-%d): ", n);
                scanf("%d", &pos);
                printf("Enter value: ");
                scanf("%d", &val);
                n = insert(arr, n, pos, val);
                display(arr, n);
                break;
            case 3:
                printf("Enter position (0-%d): ", n - 1);
                scanf("%d", &pos);
                n = delete(arr, n, pos);
                display(arr, n);
                break;
            case 4:
                printf("Enter value to search: ");
                scanf("%d", &key);
                pos = search(arr, n, key);
                if(pos != -1)
                    printf("Element found at index %d\n", pos);
                else
                    printf("Element not found.\n");
                break;
            case 5:
                printf("Enter position (0-%d): ", n - 1);
                scanf("%d", &pos);
                printf("Enter new value: ");
                scanf("%d", &val);
                arr[pos] = val;
                display(arr, n);
                break;
            case 6:
                sort(arr, n);
                printf("Array sorted successfully.\n");
                display(arr, n);
                break;
            case 7: {
                int sum = 0;
                for(int i = 0; i < n; i++)
                    sum += arr[i];
                float avg = (float)sum / n;
                printf("Sum = %d, Average = %.2f\n", sum, avg);
                break;
            }
            case 8:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
