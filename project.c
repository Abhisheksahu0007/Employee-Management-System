
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Employee {
    int id;
    char name[50], dept[30], date[20];
    float salary;
};

struct Employee e[MAX];
int n = 0;

// Find Employee by ID
int findID(int id) {
    for (int i = 0; i < n; i++)
        if (e[i].id == id) return i;
    return -1;
}

// Display Employee
void display(int i) {
    printf("\nID: %d | Name: %s | Department: %s"
           " | Salary: %.2f | Joining Date: %s\n",
           e[i].id, e[i].name, e[i].dept,
           e[i].salary, e[i].date);
}

// MODULE 1: Add Employee
void addEmployee() {
    if (n == MAX) {
        printf("Employee Limit Full!\n");
        return;
    }

    int id;
    printf("Enter ID: ");
    scanf("%d", &id);

    if (findID(id) != -1) {
        printf("ID Already Exists!\n");
        return;
    }

    e[n].id = id;
    printf("Enter Name: ");
    scanf("%49s", e[n].name);
    printf("Enter Department: ");
    scanf("%29s", e[n].dept);
    printf("Enter Salary: ");
    scanf("%f", &e[n].salary);
    printf("Enter Joining Date (DD-MM-YYYY): ");
    scanf("%19s", e[n].date);

    n++;
    printf("Employee Added Successfully!\n");
}

// Update Employee
void updateEmployee() {
    int id;
    printf("Enter Employee ID: ");
    scanf("%d", &id);

    int i = findID(id);

    if (i == -1) {
        printf("Employee Not Found!\n");
        return;
    }

    printf("Enter New Name: ");
    scanf("%49s", e[i].name);
    printf("Enter New Department: ");
    scanf("%29s", e[i].dept);
    printf("Enter New Salary: ");
    scanf("%f", &e[i].salary);
    printf("Enter New Joining Date: ");
    scanf("%19s", e[i].date);

    printf("Employee Updated!\n");
}

// Delete Employee
void deleteEmployee() {
    int id;
    printf("Enter Employee ID: ");
    scanf("%d", &id);

    int i = findID(id);

    if (i == -1) {
        printf("Employee Not Found!\n");
        return;
    }

    for (int j = i; j < n - 1; j++)
        e[j] = e[j + 1];

    n--;
    printf("Employee Deleted Successfully!\n");
}

// MODULE 2: Display All Employees
void displayAll() {
    if (n == 0) {
        printf("No Employee Records!\n");
        return;
    }

    for (int i = 0; i < n; i++)
        display(i);
}

// Department-wise Listing
void departmentReport() {
    char dept[30];
    printf("Enter Department: ");
    scanf("%29s", dept);

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(e[i].dept, dept) == 0) {
            display(i);
            found = 1;
        }
    }

    if (!found) printf("No Employee Found!\n");
}

// Salary Report
void salaryReport() {
    float total = 0;

    for (int i = 0; i < n; i++)
        total += e[i].salary;

    printf("\nTotal Salary: %.2f", total);
    printf("\nAverage Salary: %.2f\n", n ? total / n : 0);
}

// MODULE 3: Linear Search
void linearSearch() {
    int choice, found = 0, comparisons = 0;
    char key[50];

    printf("1. Search by Name\n2. Search by Department\n");
    printf("Enter Choice: ");
    scanf("%d", &choice);

    printf("Enter Search Value: ");
    scanf("%49s", key);

    for (int i = 0; i < n; i++) {
        comparisons++;

        if ((choice == 1 && strcmp(e[i].name, key) == 0) ||
            (choice == 2 && strcmp(e[i].dept, key) == 0)) {
            display(i);
            found = 1;
        }
    }

    if (!found) printf("Employee Not Found!\n");

    printf("Comparisons: %d\n", comparisons);
}

// MODULE 4: Bubble Sort by ID
void sortEmployees() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (e[j].id > e[j + 1].id) {
                struct Employee temp = e[j];
                e[j] = e[j + 1];
                e[j + 1] = temp;
            }
        }
    }
}

// Binary Search
void binarySearch() {
    if (n == 0) {
        printf("No Employee Records!\n");
        return;
    }

    sortEmployees();

    int id, low = 0, high = n - 1, mid;
    int comparisons = 0, found = 0;

    printf("Enter Employee ID: ");
    scanf("%d", &id);

    while (low <= high) {
        mid = (low + high) / 2;
        comparisons++;

        if (e[mid].id == id) {
            display(mid);
            found = 1;
            break;
        }
        else if (e[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    if (!found) printf("Employee Not Found!\n");

    printf("Binary Search Comparisons: %d\n", comparisons);
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n===== EMPLOYEE MANAGEMENT SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Update Employee\n");
        printf("3. Delete Employee\n");
        printf("4. Display All Employees\n");
        printf("5. Department-wise Report\n");
        printf("6. Salary Report\n");
        printf("7. Linear Search\n");
        printf("8. Binary Search (Sort by ID)\n");
        printf("9. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: updateEmployee(); break;
            case 3: deleteEmployee(); break;
            case 4: displayAll(); break;
            case 5: departmentReport(); break;
            case 6: salaryReport(); break;
            case 7: linearSearch(); break;
            case 8: binarySearch(); break;
            case 9: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 9);

    return 0;
}
