#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  char studentID[10];
  char lastName[50];
  char firstName[50];
  char sex;
  int age;
  char course[20];
  float GWA;
} Student;

int capacity = 0;
Student *studentList;
int recordCount = 0;
FILE *filePtr;

void loadRecords() {
  filePtr = fopen("students.csv", "r");
  char str[100];
  char *endPtr;
  int x = 0;
  while (fgets(str, 100, filePtr) != NULL) {
    recordCount++;
    studentList = realloc(studentList, recordCount * sizeof(Student));
    char *token = strtok(str, ",");
    strcpy(studentList[x].studentID, token);
    token = strtok(NULL, ",");
    strcpy(studentList[x].lastName, token);
    token = strtok(NULL, ",");
    strcpy(studentList[x].firstName, token);
    token = strtok(NULL, ",");
    studentList[x].sex = *token;
    token = strtok(NULL, ",");
    studentList[x].age = (int)strtol(token, &endPtr, 10);
    token = strtok(NULL, ",");
    strcpy(studentList[x].course, token);
    token = strtok(NULL, "\n");
    studentList[x].GWA = (float)strtol(token, &endPtr, 10);
    token = NULL;
    x++;
  }
  fclose(filePtr);
}

void sortRecords() {
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (studentList[j + 1].GWA < studentList[j].GWA) {
        Student temp = studentList[j + 1];
        studentList[j + 1] = studentList[j];
        studentList[j] = temp;
      }
    }
  }
}

void displayAllRecords() {
  for (int i = 0; i < recordCount; i++) {
    printf("%s ", studentList[i].studentID);
    printf("%s ", studentList[i].lastName);
    printf("%s ", studentList[i].firstName);
    printf("%c ", studentList[i].sex);
    printf("%d ", studentList[i].age);
    printf("%s ", studentList[i].course);
    printf("%f ", studentList[i].GWA);
    printf("\n");
  }
}

void searchRecord() {}

void editRecord() {}

void addStudent() {}

void deleteRecord() {}

void summarizeRecords() {}

void saveRecords() {}

int main() {
  loadRecords();
  bool running = true;
  while (running) {
    int input;
    printf("Welcome to the Studet Records Management System\n(1) Display all "
           "records\n(2) Sort records\n(3) Search record\n(4) Edit"
           " record\n(5) Add student\n(6) Delete record\n(7) Summarize "
           "records\n(8) Save records\n(9) Exit\n");
    scanf("%d", &input);
    switch (input) {
    case 1:
      displayAllRecords();
      break;
    case 2:
      sortRecords();
      break;
    case 3:
      searchRecord();
      break;
    case 4:
      editRecord();
      break;
    case 5:
      addStudent();
      break;
    case 6:
      deleteRecord();
      break;
    case 7:
      summarizeRecords();
      break;
    case 8:
      saveRecords();
      break;
    case 9:
      running = false;
      break;
    default:
      printf("Wrong input");
    }
  }
  free(studentList);
}
