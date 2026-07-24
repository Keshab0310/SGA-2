#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

typedef struct {
    int id;
    char name[50];
    char department[50];
} Employee;

int main() {
    int fd;
    Employee employee1 = {101, "Keshab Kumar Pathak", "IT"};
    Employee employee2 = {102, "Robert Regmi", "MARKETING"};
    Employee updated_emp = {102, "Prince Basnet", "HR"};
    Employee read_emp;

    // 1. Opening the file
    fd = open("employees.dat", O_RDWR | O_CREAT | O_TRUNC, 0644);
    printf("File created successfully.\n");

    // 2. Writing initial records
    write(fd, &employee1, sizeof(Employee));
    write(fd, &employee2, sizeof(Employee));
    printf("Employee records written successfully.\n");

    // Move pointer to the start of the second record and overwrite it
    lseek(fd, sizeof(Employee), SEEK_SET);
    write(fd, &updated_emp, sizeof(Employee));
    printf("Specific record updated without rewriting entire file.\n");

    // Move pointer back to the second record to verify the update
    lseek(fd, sizeof(Employee), SEEK_SET);
    read(fd, &read_emp, sizeof(Employee));
    
    printf("\n--- Reading Updated Data ---\n");
    printf("Employee ID: %d\n", read_emp.id);
    printf("Name: %s\n", read_emp.name);
    printf("Department: %s\n", read_emp.department);

    // 5. Closing the file
    close(fd);

    return 0;
}