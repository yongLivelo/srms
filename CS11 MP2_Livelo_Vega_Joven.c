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

Student *studentList = NULL;
int recordCount = 0;
FILE *filePtr = NULL;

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

int saveChanges() {
  filePtr = fopen("students.csv", "w");
  if (filePtr == NULL) {
    perror("'students.csv' could not be opened for writing");
    return 1;
  }
  for (int i = 0; i < recordCount; i++) {
    fprintf(filePtr, "%s,%s,%s,%c,%d,%s,%.2f\n", studentList[i].studentID,
            studentList[i].lastName, studentList[i].firstName,
            studentList[i].sex, studentList[i].age, studentList[i].course,
            studentList[i].GWA);
  }
  fclose(filePtr);
  return 0;
}

void loadRecords() {
  filePtr = fopen("students.csv", "r");
  if (filePtr == NULL) {
    perror("'students.csv' not found");
    exit(1);
  }

  recordCount = 0;
  char str[256];
  while (fgets(str, sizeof(str), filePtr) != NULL) {
    if (strlen(str) > 1) {
      recordCount++;
    }
  }

  if (recordCount == 0) {
    studentList = NULL;
    fclose(filePtr);
    printf("No records found in 'students.csv'\n");
    return;
  }

  studentList = calloc(recordCount, sizeof(Student));
  if (studentList == NULL) {
    perror("Memory allocation failed");
    fclose(filePtr);
    exit(1);
  }

  rewind(filePtr);
  char *endPtr;
  int x = 0;
  while (fgets(str, sizeof(str), filePtr) != NULL && x < recordCount) {
    char *token = strtok(str, ",");
    if (!token)
      continue;
    strncpy(studentList[x].studentID, token,
            sizeof(studentList[x].studentID) - 1);

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(studentList[x].lastName, token,
            sizeof(studentList[x].lastName) - 1);

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(studentList[x].firstName, token,
            sizeof(studentList[x].firstName) - 1);

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    studentList[x].sex = *token;

    token = strtok(NULL, ",");
    if (!token)
      continue;
    studentList[x].age = (int)strtol(token, &endPtr, 10);

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(studentList[x].course, token, sizeof(studentList[x].course) - 1);

    token = strtok(NULL, "\n");
    if (!token)
      continue;
    studentList[x].GWA = strtof(token, &endPtr);

    x++;
  }
  recordCount = x;
  printf("Students loaded successfully (%d records).\n", recordCount);
  fclose(filePtr);
}

void printStudent(Student student) {
  printf("%s %s %s %c %d %s %.2f\n", student.studentID, student.lastName,
         student.firstName, student.sex, student.age, student.course,
         student.GWA);
}

void printAllStudents(Student *list) {
  if (recordCount == 0) {
    printf("No records to display.\n");
    return;
  }
  for (int i = 0; i < recordCount; i++) {
    printStudent(list[i]);
  }
}

void displayAllRecords() {
  printAllStudents(studentList);
  printf("\nPress any key to continue...");
  getch();
}

void sortRecords() {
  enum SortProperty { GWA, LASTNAME };
  enum SortStatus { ASCENDING, DESCENDING };
  enum SortProperty sortProperty = GWA;
  enum SortStatus sortStatus = ASCENDING;

  if (recordCount == 0) {
    printf("No records to sort. Press any key to continue...");
    getch();
    return;
  }

  Student *studentListCpy = malloc(recordCount * sizeof(Student));
  if (studentListCpy == NULL) {
    perror("Memory allocation failed");
    exit(1);
  }
  memcpy(studentListCpy, studentList, recordCount * sizeof(Student));

  while (true) {
    for (int i = 0; i < recordCount - 1; i++) {
      for (int j = 0; j < recordCount - 1 - i; j++) {
        bool shouldSwap = false;
        if (sortProperty == GWA) {
          shouldSwap =
              (sortStatus == ASCENDING)
                  ? (studentListCpy[j + 1].GWA < studentListCpy[j].GWA)
                  : (studentListCpy[j + 1].GWA > studentListCpy[j].GWA);
        } else {
          int cmp = strcmp(studentListCpy[j].lastName,
                           studentListCpy[j + 1].lastName);
          shouldSwap = (sortStatus == ASCENDING) ? (cmp > 0) : (cmp < 0);
        }
        if (shouldSwap) {
          Student temp = studentListCpy[j + 1];
          studentListCpy[j + 1] = studentListCpy[j];
          studentListCpy[j] = temp;
        }
      }
    }

    clear();
    printf("Sort Status: %s (%s)\n", sortProperty == GWA ? "GWA" : "LASTNAME",
           sortStatus == ASCENDING ? "ASCENDING" : "DESCENDING");
    printf("Press 1 to sort by GWA | Press 2 to sort by Last Name | Any other "
           "key to return\n\n");
    printAllStudents(studentListCpy);

    char input = getch();
    if (input == '1') {
      if (sortProperty == GWA) {
        sortStatus = (sortStatus == ASCENDING) ? DESCENDING : ASCENDING;
      } else {
        sortProperty = GWA;
        sortStatus = ASCENDING;
      }
    } else if (input == '2') {
      if (sortProperty == LASTNAME) {
        sortStatus = (sortStatus == ASCENDING) ? DESCENDING : ASCENDING;
      } else {
        sortProperty = LASTNAME;
        sortStatus = ASCENDING;
      }
    } else {
      break;
    }
  }

  free(studentListCpy);
}

int searchRecord(bool isEdit) {
  int recordIndex = -1;
  bool hasFound = false;
  char searchQuery[10];
  printf("Enter student ID: ");
  scanf("%9s", searchQuery);
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(studentList[i].studentID, searchQuery) == 0) {
      recordIndex = i;
      hasFound = true;
      printStudent(studentList[i]);
      break;
    }
  }
  if (!hasFound) {
    printf("No student has been found.\n");
  }
  if (!isEdit || !hasFound) {
    printf("Press 1 to search another student, press any other key to continue "
           "to menu...");
    char input = getch();
    if (input == '1') {
      clear();
      return searchRecord(isEdit);
    }
  }
  return recordIndex;
}

void formRecordString(char *toChange, size_t maxLen, const char *label) {
  char change[50];
  printf("Enter new %s: ", label);
  if (maxLen == 20) {
    scanf("%19s", change);
  } else {
    scanf("%49s", change);
  }
  while (getchar() != '\n')
    ;
  strncpy(toChange, change, maxLen - 1);
  toChange[maxLen - 1] = '\0';
}

int formStudentID(char *toChange) {
  printf("Enter new Student ID: ");
  char change[10];
  scanf("%9s", change);
  while (getchar() != '\n')
    ;
  for (int i = 0; i < recordCount; i++) {
    if (strcmp(change, studentList[i].studentID) == 0) {
      clear();
      printf("Student ID must be unique, press any key to continue...\n");
      getch();
      return 1;
    }
  }
  strncpy(toChange, change, 9);
  toChange[9] = '\0';
  return 0;
}

int formSex(char *toChange) {
  printf("Enter new sex (F/M): ");
  char sexInput;
  int formStatus = scanf(" %c", &sexInput);
  while (getchar() != '\n')
    ;
  if ((formStatus == 1) && (sexInput == 'F' || sexInput == 'M')) {
    *toChange = sexInput;
    return 0;
  }
  clear();
  printf("Wrong input, press any key to continue...");
  getch();
  return 1;
}

int formAge(int *toChange) {
  printf("Enter new age: ");
  int ageInput;
  int formStatus = scanf("%d", &ageInput);
  while (getchar() != '\n')
    ;
  if (formStatus == 1 && ageInput > 0) {
    *toChange = ageInput;
    return 0;
  }
  clear();
  printf("Wrong input, press any key to continue...");
  getch();
  return 1;
}

int formGWA(float *toChange) {
  printf("Enter new GWA: ");
  float gwaInput;
  int formStatus = scanf("%f", &gwaInput);
  while (getchar() != '\n')
    ;
  if ((formStatus == 1) && (gwaInput >= 1.00f) && (gwaInput <= 5.00f)) {
    *toChange = gwaInput;
    return 0;
  }
  clear();
  printf("Wrong input, press any key to continue...");
  getch();
  return 1;
}

void editRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    printf("Search failed. Press any key to continue...");
    getch();
    return;
  }
  bool running = true;
  while (running) {
    clear();
    printStudent(studentList[recordIndex]);
    printf("What are you going to edit?\n"
           "(1) Student ID\n(2) Lastname\n(3) Firstname\n"
           "(4) Sex\n(5) Age\n(6) Course\n(7) GWA\n"
           "(8) Edit another record\n(9) Return to menu\n");
    char input = getch();
    clear();
    printStudent(studentList[recordIndex]);
    switch (input) {
    case '1':
      formStudentID(studentList[recordIndex].studentID);
      break;
    case '2':
      formRecordString(studentList[recordIndex].lastName,
                       sizeof(studentList[recordIndex].lastName), "lastName");
      break;
    case '3':
      formRecordString(studentList[recordIndex].firstName,
                       sizeof(studentList[recordIndex].firstName), "firstName");
      break;
    case '4':
      formSex(&studentList[recordIndex].sex);
      break;
    case '5':
      formAge(&studentList[recordIndex].age);
      break;
    case '6':
      formRecordString(studentList[recordIndex].course,
                       sizeof(studentList[recordIndex].course), "course");
      break;
    case '7':
      formGWA(&studentList[recordIndex].GWA);
      break;
    case '8':
      editRecord();
      return;
    case '9':
      running = false;
      continue;
    default:
      printf("Wrong input, press any key to continue...");
      getch();
      continue;
    }
    if (saveChanges())
      return;
    printf("Student edited successfully, press any key to continue...\n");
    getch();
  }
}

void encodeStudent() {
  bool running = true;
  Student newStudent;
  do {
    clear();
    if (formStudentID(newStudent.studentID))
      continue;
    formRecordString(newStudent.lastName, sizeof(newStudent.lastName),
                     "Lastname");
    formRecordString(newStudent.firstName, sizeof(newStudent.firstName),
                     "Firstname");
    if (formSex(&newStudent.sex))
      continue;
    if (formAge(&newStudent.age))
      continue;
    formRecordString(newStudent.course, sizeof(newStudent.course), "Course");
    if (formGWA(&newStudent.GWA))
      continue;

    running = false;
  } while (running);

  Student *temp = realloc(studentList, (recordCount + 1) * sizeof(Student));
  if (temp == NULL) {
    perror("Memory allocation failed");
    exit(1);
  }
  studentList = temp;
  studentList[recordCount] = newStudent;
  recordCount++;

  if (saveChanges())
    return;
  printf("Student added successfully, press any key to continue to menu...\n");
  getch();
}

void importStudentsFromFile() {
  filePtr = fopen("additionalstudents.csv", "r");
  if (filePtr == NULL) {
    perror("'additionalstudents.csv' not found");
    printf("Press any key to continue...");
    getch();
    return;
  }
  char str[256];
  char *endPtr;
  int added = 0;
  while (fgets(str, sizeof(str), filePtr) != NULL) {
    if (strlen(str) <= 1)
      continue;

    Student newStudent;
    char *token = strtok(str, ",");
    if (!token)
      continue;
    strncpy(newStudent.studentID, token, sizeof(newStudent.studentID) - 1);
    newStudent.studentID[sizeof(newStudent.studentID) - 1] = '\0';

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(newStudent.lastName, token, sizeof(newStudent.lastName) - 1);
    newStudent.lastName[sizeof(newStudent.lastName) - 1] = '\0';

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(newStudent.firstName, token, sizeof(newStudent.firstName) - 1);
    newStudent.firstName[sizeof(newStudent.firstName) - 1] = '\0';

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    newStudent.sex = *token;

    token = strtok(NULL, ",");
    if (!token)
      continue;
    newStudent.age = (int)strtol(token, &endPtr, 10);

    token = strtok(NULL, ",");
    if (!token)
      continue;
    while (*token == ' ')
      token++;
    strncpy(newStudent.course, token, sizeof(newStudent.course) - 1);
    newStudent.course[sizeof(newStudent.course) - 1] = '\0';

    token = strtok(NULL, "\n");
    if (!token)
      continue;
    newStudent.GWA = strtof(token, &endPtr);

    Student *temp = realloc(studentList, (recordCount + 1) * sizeof(Student));
    if (temp == NULL) {
      perror("Memory allocation failed");
      fclose(filePtr);
      exit(1);
    }
    studentList = temp;
    studentList[recordCount] = newStudent;
    recordCount++;
    added++;
  }
  fclose(filePtr);
  if (saveChanges())
    return;
  printf("%d student(s) imported successfully, press any key to continue...\n",
         added);
  getch();
}

void addStudent() {
  printf("Add student, choose a method:\n"
         "(1) Input by encoding manually (one student at a time)\n"
         "(2) Import from 'additionalstudents.csv' (multiple students)\n"
         "Press any other key to return to menu\n");
  char input = getch();
  switch (input) {
  case '1':
    encodeStudent();
    break;
  case '2':
    importStudentsFromFile();
    break;
  default:
    return;
  }
}

void deleteRecord() {
  int recordIndex = searchRecord(true);
  if (recordIndex == -1) {
    printf("Search failed. Press any key to continue...");
    getch();
    return;
  }
  char studentID[10];
  strcpy(studentID, studentList[recordIndex].studentID);
  for (int ptr = recordIndex; ptr < recordCount - 1; ptr++) {
    studentList[ptr] = studentList[ptr + 1];
  }
  recordCount--;

  if (recordCount > 0) {
    Student *temp = realloc(studentList, recordCount * sizeof(Student));
    if (temp == NULL) {
      perror("Memory allocation failed");
      exit(1);
    }
    studentList = temp;
  } else {
    free(studentList);
    studentList = NULL;
  }

  if (saveChanges())
    return;
  printf("Student %s has been deleted, press any key to continue...\n",
         studentID);
  getch();
}

void writeSummary(FILE *out) {
  if (recordCount == 0) {
    fprintf(out, "No student records available for summary.\n");
    return;
  }

  int numMaleStudents = 0, numFemaleStudents = 0;
  int cumLaude = 0, magnaCumLaude = 0, summaCumLaude = 0;
  int ageSum = 0;

  for (int i = 0; i < recordCount; i++) {
    if (studentList[i].sex == 'F')
      numFemaleStudents++;
    else if (studentList[i].sex == 'M')
      numMaleStudents++;
    ageSum += studentList[i].age;
  }
  float meanAge = (float)ageSum / recordCount;

  Student *studentListCpy = malloc(recordCount * sizeof(Student));
  if (studentListCpy == NULL) {
    perror("Memory allocation failed");
    exit(1);
  }
  memcpy(studentListCpy, studentList, recordCount * sizeof(Student));

  // Sort by Age ascending
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1 - i; j++) {
      if (studentListCpy[j + 1].age < studentListCpy[j].age) {
        Student temp = studentListCpy[j + 1];
        studentListCpy[j + 1] = studentListCpy[j];
        studentListCpy[j] = temp;
      }
    }
  }

  float medianAge;
  if (recordCount % 2 == 0) {
    medianAge = (float)(studentListCpy[recordCount / 2 - 1].age +
                        studentListCpy[recordCount / 2].age) /
                2.0f;
  } else {
    medianAge = (float)studentListCpy[recordCount / 2].age;
  }

  int maxCount = 0;
  int modeAge = studentListCpy[0].age;
  for (int i = 0; i < recordCount; i++) {
    int cnt = 0;
    for (int j = 0; j < recordCount; j++) {
      if (studentListCpy[j].age == studentListCpy[i].age)
        cnt++;
    }
    if (cnt > maxCount) {
      maxCount = cnt;
      modeAge = studentListCpy[i].age;
    }
  }

  // Sort by GWA ascending (1.00 is highest in UP)
  for (int i = 0; i < recordCount - 1; i++) {
    for (int j = 0; j < recordCount - 1 - i; j++) {
      if (studentListCpy[j + 1].GWA < studentListCpy[j].GWA) {
        Student temp = studentListCpy[j + 1];
        studentListCpy[j + 1] = studentListCpy[j];
        studentListCpy[j] = temp;
      }
    }
  }
  Student valedictorian = studentListCpy[0];

  for (int i = 0; i < recordCount; i++) {
    if (studentListCpy[i].GWA <= 1.20f) {
      summaCumLaude++;
    } else if (studentListCpy[i].GWA <= 1.45f) {
      magnaCumLaude++;
    } else if (studentListCpy[i].GWA <= 1.75f) {
      cumLaude++;
    }
  }

  fprintf(out,
          "---------------------\n"
          "Statistical Overview of Student Records\n\n"
          "Total Number of Students: %d\n"
          "Number of Males: %d\n"
          "Number of Females: %d\n\n"
          "Age Statistics (in Years)\n"
          "Mean Age: %.2f\n"
          "Median Age: %.2f\n"
          "Mode Age: %d\n\n"
          "Top Academic Honor\n"
          "Valedictorian: %s %s\n"
          "GWA: %.2f\n\n"
          "Latin Honors Count\n"
          "Summa cum laude: %d\n"
          "Magna cum laude: %d\n"
          "Cum laude: %d\n"
          "---------------------\n",
          recordCount, numMaleStudents, numFemaleStudents, meanAge, medianAge,
          modeAge, valedictorian.firstName, valedictorian.lastName,
          valedictorian.GWA, summaCumLaude, magnaCumLaude, cumLaude);

  free(studentListCpy);
}

void summarizeRecords() {
  clear();
  writeSummary(stdout);
  printf("\nPress any key to continue to menu...");
  getch();
}

void saveRecords() {
  char fileName[100];
  char input;
  while (true) {
    printf("(1) Write to a new file\n(2) Append to existing file\n");
    input = getch();
    if (input == '1' || input == '2')
      break;
    clear();
    printf("Invalid choice. Please press 1 or 2.\n");
  }

  printf("Input the exact filename (e.g., report.txt): ");
  scanf("%99s", fileName);
  while (getchar() != '\n')
    ;

  filePtr = fopen(fileName, (input == '1') ? "w" : "a");
  if (filePtr == NULL) {
    perror(fileName);
    free(studentList);
    exit(1);
  }

  fprintf(filePtr, "=== UPDATED STUDENT RECORDS ===\n");
  for (int i = 0; i < recordCount; i++) {
    fprintf(filePtr, "%s, %s, %s, %c, %d, %s, %.2f\n", studentList[i].studentID,
            studentList[i].lastName, studentList[i].firstName,
            studentList[i].sex, studentList[i].age, studentList[i].course,
            studentList[i].GWA);
  }

  fprintf(filePtr, "\n=== SORTED RECORDS (by GWA) ===\n");
  if (recordCount > 0) {
    Student *studentListCpy = malloc(recordCount * sizeof(Student));
    if (studentListCpy == NULL) {
      perror("Memory allocation failed");
      fclose(filePtr);
      free(studentList);
      exit(1);
    }
    memcpy(studentListCpy, studentList, recordCount * sizeof(Student));
    for (int i = 0; i < recordCount - 1; i++) {
      for (int j = 0; j < recordCount - 1 - i; j++) {
        if (studentListCpy[j + 1].GWA < studentListCpy[j].GWA) {
          Student temp = studentListCpy[j + 1];
          studentListCpy[j + 1] = studentListCpy[j];
          studentListCpy[j] = temp;
        }
      }
    }
    for (int i = 0; i < recordCount; i++) {
      fprintf(filePtr, "%s, %s, %s, %c, %d, %s, %.2f\n",
              studentListCpy[i].studentID, studentListCpy[i].lastName,
              studentListCpy[i].firstName, studentListCpy[i].sex,
              studentListCpy[i].age, studentListCpy[i].course,
              studentListCpy[i].GWA);
    }
    free(studentListCpy);
  }

  fprintf(filePtr, "\n=== STATISTICAL OVERVIEW ===\n");
  writeSummary(filePtr);

  fclose(filePtr);
  free(studentList);
  printf("Records saved successfully to '%s'. Exiting...\n", fileName);
}

int main() {
  clear();
  loadRecords();
  bool running = true;
  while (running) {
    printf("Welcome to the Student Records Management System\n"
           "(1) Display all records\n"
           "(2) Sort Records\n"
           "(3) Search record\n"
           "(4) Edit record\n"
           "(5) Add student\n"
           "(6) Delete record\n"
           "(7) Summarize records\n"
           "(8) Save and exit\n");
    char input = getch();
    clear();
    switch (input) {
    case '1':
      displayAllRecords();
      break;
    case '2':
      sortRecords();
      break;
    case '3':
      searchRecord(false);
      break;
    case '4':
      editRecord();
      break;
    case '5':
      addStudent();
      break;
    case '6':
      deleteRecord();
      break;
    case '7':
      summarizeRecords();
      break;
    case '8':
      saveRecords();
      running = false;
      break;
    default:
      printf("Wrong input, press any key to continue...");
      getch();
      break;
    }
    clear();
  }
  return 0;
}
