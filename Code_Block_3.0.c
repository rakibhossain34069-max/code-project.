#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct Employee {
    int id;
    char name[50];
    char post[30];
    char department[30];
    float basicSalary;
    int attendance;
};


//<----------------- Function Prototypes----------------->

void addEmployee();
void deleteEmployee();
void searchEmployee();
void countTotal();
void calculateBonus();
void updateEmployee();
void viewAll();
void markAttendance();
void viewByDepartment();
void generateSalaryReport();
int loginSystem();

const char *DB_FILE = "emp_system.dat";            //file create in hard disk



int main() {

    // <----------------------------- Login System------------------>

    if (loginSystem()) {
        int choice;
        while (1) {
            printf("\n--- EMPLOYEE MANAGEMENT SYSTEM V2.0 ---");
            printf("\n1. Add New Employee      2. Delete Record");
            printf("\n3. Search Employee       4. Count Total");
            printf("\n5. Mark Attendance       6. View by Department");
            printf("\n7. Salary Report         8. Calculate Bonus");
            printf("\n9. Update Information    10. View All Employees");
            printf("\n11. Exit");
            printf("\n---------------------------------------");
            printf("\nYour Choice: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: deleteEmployee(); break;
                case 3: searchEmployee(); break;
                case 4: countTotal(); break;
                case 5: markAttendance(); break;
                case 6: viewByDepartment(); break;
                case 7: generateSalaryReport(); break;
                case 8: calculateBonus(); break;
                case 9: updateEmployee(); break;
                case 10: viewAll(); break;
                case 11: printf("Exiting...\n"); exit(0);

                default: printf("\nInvalid Choice!\n");
            }
        }
    }

	else {
        printf("\nAccess Denied.\n");
    }
    return 0;
}

// <------------------------- Login System condition---------------->

int loginSystem() {
    char user[20], pass[20];
    printf("--------------Admin Login Page:----------------\nUsername: ");
    scanf("%s", user);

    printf("Password: "); scanf("%s", pass);
    return (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0);    //if compaire is true that tiem show all featur,and return 1

}


// <---------------------------- Add New Employee ---------------->


void addEmployee() {
    FILE *fp = fopen(DB_FILE, "ab");
    struct Employee emp;                                             //create a obj emp.
    printf("\nEnter ID: "); scanf("%d", &emp.id);
    printf("Name: "); scanf("%s", emp.name);
    printf("Post: "); scanf("%s", emp.post);
    printf("Department: "); scanf("%s", emp.department);
    printf("Basic Salary: "); scanf("%f", &emp.basicSalary);
    emp.attendance = 0;                                              // Initial attendance is zero

    fwrite(&emp, sizeof(struct Employee), 1, fp);			//file open and insert data and close this file,
    fclose(fp);
    printf("Employee added successfully!\n");
}

// <-----------------------Delete Record-------------------------->

void deleteEmployee() {
    FILE *fp = fopen(DB_FILE, "rb"), *temp = fopen("temp.dat", "wb");       //read file  and binary write,
    struct Employee emp;
    int id, found = 0;
    printf("Enter ID to delete: "); scanf("%d", &id);
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {		//emp id same that time delete file
        if (emp.id == id) found = 1;
        else fwrite(&emp, sizeof(struct Employee), 1, temp);
    }
    fclose(fp); fclose(temp);
    remove(DB_FILE); rename("temp.dat", DB_FILE);
    printf(found ? "Deleted!\n" : "Record not found.\n");
}

//<---------------------------- Search Employee-------------------------->

void searchEmployee() {
    FILE *fp = fopen(DB_FILE, "rb");
    struct Employee emp;
    int id, found = 0;
    printf("Enter ID: "); scanf("%d", &id);
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {				// binary read,fread
        if (emp.id == id) {
            printf("\nFound: %s | Dept: %s | Post: %s\n", emp.name, emp.department, emp.post);
            found = 1; break;
        }
    }
    if (!found) printf("Not Found.\n");
    fclose(fp);
}

//<---------------------------- Attendance Tracking ----------------------->

void markAttendance() {
    FILE *fp = fopen(DB_FILE, "rb+");
    struct Employee emp;
    int id, found = 0;
    printf("Enter ID to Mark Present: "); scanf("%d", &id);
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {
        if (emp.id == id) {
            emp.attendance++;
            fseek(fp, -sizeof(struct Employee), SEEK_CUR);
            fwrite(&emp, sizeof(struct Employee), 1, fp);
            found = 1; break;
        }
    }
    fclose(fp);
    printf(found ? "Attendance Updated!\n" : "ID not found.\n");
}

// <----------------------------Dept_View------------------------------->

void viewByDepartment() {
    FILE *fp = fopen(DB_FILE, "rb");
    struct Employee emp;
    char dept[30];
    printf("Enter Department Name: "); scanf("%s", dept);
    printf("\nEmployees in %s:\n", dept);
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {
        if (strcmp(emp.department, dept) == 0)
            printf("ID: %d | Name: %s | Post: %s\n", emp.id, emp.name, emp.post);
    }
    fclose(fp);
}

// <-------------------------- Salary Report---------------------------->

void generateSalaryReport() {
    FILE *fp = fopen(DB_FILE, "rb");
    struct Employee emp;
    printf("\n--- MONTHLY SALARY REPORT ---\n");
    printf("ID\tName\tDays\tPayable\n");
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {
        float payable = (emp.basicSalary / 30) * emp.attendance;
        printf("%d\t%s\t%d\t%.2f\n", emp.id, emp.name, emp.attendance, payable);
    }
    fclose(fp);
}

// <--------------------------Count Total Employees------------------->

void countTotal() {
    FILE *fp = fopen(DB_FILE, "rb");					//file open in binary mode
    if (!fp) { printf("Total: 0\n"); return; }					//move and check file
    fseek(fp, 0, SEEK_END);
    printf("Total Records: %ld\n", ftell(fp) / sizeof(struct Employee));
    fclose(fp);
}

// <--------------------------------Calculate Bonus------------------>

void calculateBonus() {
    FILE *fp = fopen(DB_FILE, "rb");
    struct Employee emp;
    printf("\nID\tName\tBonus (15%%)\n");
    while (fread(&emp, sizeof(struct Employee), 1, fp))
        printf("%d\t%s\t%.2f\n", emp.id, emp.name, emp.basicSalary * 0.15);
    fclose(fp);
}

// <-------------------------- Update Information-------------------->

void updateEmployee() {
    FILE *fp = fopen(DB_FILE, "rb+");
    struct Employee emp;
    int id, found = 0;
    printf("Enter ID to Update: "); scanf("%d", &id);
    while (fread(&emp, sizeof(struct Employee), 1, fp)) {
        if (emp.id == id) {
            printf("New Post: "); scanf("%s", emp.post);
            printf("New Basic Salary: "); scanf("%f", &emp.basicSalary);
            fseek(fp, -sizeof(struct Employee), SEEK_CUR);
            fwrite(&emp, sizeof(struct Employee), 1, fp);
            found = 1; break;
        }
    }
    fclose(fp);
    printf(found ? "Record Updated!\n" : "ID not found.\n");
}

// <----------------------- View All Employee----------------->

void viewAll() {
    FILE *fp = fopen(DB_FILE, "rb");
    struct Employee emp;
    printf("\nID\tName\tDept\tPost\tSalary\n--------------------------------------\n");
    while (fread(&emp, sizeof(struct Employee), 1, fp))
        printf("%d\t%s\t%s\t%s\t%.2f\n", emp.id, emp.name, emp.department, emp.post, emp.basicSalary);
    fclose(fp);
}

