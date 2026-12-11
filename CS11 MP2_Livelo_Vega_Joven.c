#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#define clear() printf("\033[H\033[J")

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
int recordCount = 0;
Student *studentList;
FILE *filePtr;
bool ascending = true;

static struct termios old, current;

char getch() {
  char ch;
  tcgetattr(0, &old);
  current = old;
  current.c_lflag &= ~ICANON;
  current.c_lflag &= ~ECHO;
  tcsetattr(0, TCSANOW, &current);
  ch = getchar();
  tcsetattr(0, TCSANOW, &old);
  return ch;
}

void loadRecords() {
  filePtr = fopen("students.csv", "r");
  if (filePtr == NULL) {
    printf("'students.csv' not found \n");
  } else {
    printf("Students loaded successfully \n");
  }
  char str[455];
  char *endPtr;
  int x = 0;
  while (fgets(str, 455, filePtr) != NULL) {
    recordCount++;
    studentList = realloc(studentList, recordCount * sizeof(Student));
    if (studentList == NULL) {
      perror("Memory not allocated");
    }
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

void sortRecords();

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
  printf("Press 1 to sort in %s, press any other key to "
         "continue in menu\n",
         ascending ? "ascending" : "descending");
  char input = getch();
  switch (input) {
  case '1':
    clear();
    sortRecords();
    ascending = !ascending;
    displayAllRecords();
    break;
  }
}

void sortRecords() {
  // Bubble sort
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1; j++) {
      if (ascending) {
        if (studentList[j + 1].GWA < studentList[j].GWA) {
          Student temp = studentList[j + 1];
          studentList[j + 1] = studentList[j];
          studentList[j] = temp;
        }
      } else {
        if (studentList[j + 1].GWA > studentList[j].GWA) {
          Student temp = studentList[j + 1];
          studentList[j + 1] = studentList[j];
          studentList[j] = temp;
        }
      }
    }
  }
}

void printRecordAtIndex(int i) {
  printf("%s ", studentList[i].studentID);
  printf("%s ", studentList[i].lastName);
  printf("%s ", studentList[i].firstName);
  printf("%c ", studentList[i].sex);
  printf("%d ", studentList[i].age);
  printf("%s ", studentList[i].course);
  printf("%f ", studentList[i].GWA);
  printf("\n");
}

int searchRecord(bool isEdit) {
  int recordIndex = -1;
  char searchQuery[100];
  printf("Enter student ID: ");
  scanf("%s", searchQuery);
  bool hasFound = false;
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(studentList[i].studentID, searchQuery) == 0) {
      recordIndex = i;
      hasFound = true;
      printRecordAtIndex(i);
    }
  }
  if (!hasFound) {
    printf("No student has been found\n");
  }
  if (!isEdit || !hasFound) {
    printf("Press 1 to search another student, press any other key to continue "
           "to menu");
    char input = getch();
    switch (input) {
    case '1':
      clear();
      if (isEdit) {
        return searchRecord(true);
      } else {
        return searchRecord(false);
      }
      break;
    }
  }

  return recordIndex;
}

void formChangeRecordString(char *toChange, char *label) {
  char change[100];
  printf("Enter new %s: ", label);
  scanf("%s", change);
  strcpy(toChange, change);
}

void saveRecords();

void editRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    return;
  }
  bool running = true;
  while (running) {
    clear();
    printRecordAtIndex(recordIndex);
    printf("What are you going to "
           "edit\n(1) Student ID\n(2) Lastname\n(3) Firstname\n(4) Sex\n(5) "
           "Age\n(6) Course\n(7) "
           "GWA\n(8) Save changes\n(9) Edit another record\n(0) Menu\n");
    char input = getch();
    clear();
    printRecordAtIndex(recordIndex);
    switch (input) {
    case '1':
      printf("Enter new %s: ", "Student ID");
      char change[100];
      scanf("%s", change);
      for (int i = 0; i < recordIndex; i++) {
        if (strcmp(change, studentList[i].studentID) == 0) {
          clear();
          printf("Student ID must be unique, press any other key to continue");
          input = getch();
          break;
        }
      }
      strcpy(studentList[recordIndex].studentID, change);
      break;
    case '2':
      formChangeRecordString(studentList[recordIndex].lastName, "lastName");
      break;
    case '3':
      formChangeRecordString(studentList[recordIndex].firstName, "firstName");
      break;
    case '4':
      printf("Enter new sex (F/M): ");
      char formSex;
      if ((scanf("%c", &formSex) == 1) && (formSex == 'F' || formSex == 'M')) {
        studentList[recordIndex].sex = formSex;
      } else {
        clear();
        printf("Wrong input, press any other key to continue");
        input = getch();
      }
      while (getchar() != '\n')
        ;
      break;
    case '5':
      printf("Enter new age: ");
      int formAge;
      if (scanf("%d", &formAge) == 1 && (formAge > 0)) {
        studentList[recordIndex].age = formAge;
      } else {
        clear();
        printf("Wrong input, press any other key to continue");
        input = getch();
      }
      while (getchar() != '\n')
        ;
      break;
    case '6':
      printf("Enter new course: ");
      formChangeRecordString(studentList[recordIndex].course, "course");
      break;
    case '7':
      printf("Enter new GWA: ");
      float formGWA;
      if (scanf("%f", &formGWA) == 1 && (formGWA >= 1) && (formGWA <= 5)) {
        studentList[recordIndex].GWA = formGWA;
      } else {
        clear();
        printf("Wrong input, press any other key to continue");
        input = getch();
      }
      while (getchar() != '\n')
        ;
      break;
    case '8':
      saveRecords();
      break;
    case '9':
      running = false;
      editRecord();
      break;
    case '0':
      running = false;
      break;
    default:
      printf("Wrong input, press any other key to continue");
      input = getch();
      break;
    }
  }
}

void addStudent() { saveRecords(); }

void deleteRecord() { saveRecords(); }

void summarizeRecords() {
  // int totalStudents, numMales, numFemales, numSummaCum, numMagnaCum, numCum;
  // float meanAge, medianAge, modeAge;
  // totalStudents = recordCount;
  // numMales = 0;
  // int sumAge = 0;
  // for (int i = 0; i < recordCount; i++) {
  //   sumAge += studentList[i].age;
  //   if (studentList[i].sex == 'M') {
  //     numMales++;
  //   }
  // }
  // numFemales = recordCount - numMales;
  // meanAge = (float)sumAge / recordCount;
  // int centerPointer = recordCount / 2;
  // Student *studentListByAge;
  // memcpy(studentListByAge, studentList, recordCount * sizeof(Student));
  // for (int i = 0; i < recordCount - 1; i++) {
  //   for (int j = 0; j < recordCount - 1; j++) {
  //     if (studentListByAge[j + 1].age < studentListByAge[j].age) {
  //       Student temp = studentListByAge[j + 1];
  //       studentListByAge[j + 1] = studentListByAge[j];
  //       studentListByAge[j] = temp;
  //     }
  //   }
  // }
  // if (recordCount % 2 == 0) {
  //   medianAge = (float)(studentListByAge[centerPointer].age +
  //                       studentListByAge[centerPointer + 1].age) /
  //               2;
  // } else {
  //   medianAge = studentListByAge[centerPointer + 1].age;
  // }
  // Student valedictorian;
  // printf(
  //     "---------------------\n  Statistical Overview of Student "
  //     "Records\n\nTotal Number of Students: %d\nNumber of Males: %d\nNumber
  //     of " "Females: %d\n\nAge Statistics (in Years)\nMean Age: %f\nMedian
  //     Age: "
  //     "%f\nMode Age:  %f\nTop Academic Honor\nValedictorian:\%s\nGWA: "
  //     "%f\n\nLatin Honors Count\nSumma cum laude: %d\nMagna cum laude:
  //     %d\nCum " "laude: %d\n---------------------", totalStudents, numMales,
  //     numFemales, meanAge, medianAge, modeAge,
  //     strcat(valedictorian.firstName, valedictorian.lastName),
  //     valedictorian.GWA, numSummaCum, numMagnaCum, numCum);
}

void saveRecords() {
  clear();
  filePtr = fopen("students.csv", "w");
  if (filePtr == NULL) {
    printf("'students.csv' not found\n");
  } else {
    printf("Saved changes\n");
  }
  for (int i = 0; i < recordCount; i++) {
    fprintf(filePtr, "%s,", studentList[i].studentID);
    fprintf(filePtr, "%s,", studentList[i].lastName);
    fprintf(filePtr, "%s,", studentList[i].firstName);
    fprintf(filePtr, "%c,", studentList[i].sex);
    fprintf(filePtr, "%d,", studentList[i].age);
    fprintf(filePtr, "%s,", studentList[i].course);
    fprintf(filePtr, "%f\n", studentList[i].GWA);
  }
  fclose(filePtr);
  printf("Press 1 to try to save again, Press any other key to continue "
         "to menu");
  char input = getch();
  switch (input) {
  case '1':
    saveRecords();
    break;
  }
}

int main() {
  clear();
  loadRecords();
  bool running = true;
  while (running) {
    printf("Welcome to the Studet Records Management System\n(1) Display all "
           "records\n(2) Search "
           "record\n(3) Edit"
           " record\n(4) Add student\n(5) Delete record\n(6) Summarize "
           "records\n(8) Exit\n");
    char input = getch();
    clear();
    switch (input) {
    case '1':
      displayAllRecords();
      break;
    case '2':
      searchRecord(false);
      break;
    case '3':
      editRecord();
      break;
    case '4':
      addStudent();
      break;
    case '5':
      deleteRecord();
      break;
    case '6':
      summarizeRecords();
      break;
    case '7':
      running = false;
      break;
    default:
      printf("Wrong input");
    }
    clear();
  }
  free(studentList);
}
