// STUDENT MANAGEMENT SYSTEM

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student
{int rollNo, age; char name[30]; float marks;};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void removeStudent();

int main()
{
enum menu { ADD=1, DISPLAY, SEARCH, UPDATE, DELETE, EXIT };
int choice = 0;

while(choice!=6)
{   system("cls");
    printf("-----MENU-----\n\n1. Add Student\n2. Display All Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Exit\n");
    if((scanf("%d",&choice)!=1) || choice > 6 || choice < 1 ) 
    {   printf("INVALID INPUT\n");
        return 0;   }
    system("cls");
    if(choice == ADD) addStudent();
    if(choice == DISPLAY) displayStudents();
    if(choice == SEARCH) searchStudent();
    if(choice == UPDATE) updateStudent();
    if(choice == DELETE) removeStudent();   }
return 0;
}

void addStudent()
{
FILE *fp;
fp=fopen("SMS.txt", "ab");
if(fp == NULL)
{   printf("File could not be opened.\n");
    return; }
int n;
printf("Enter Number of Student Records to be Added : ");
scanf("%d", &n);
struct student s[n];
for(int i=0; i<n; i++)
{   printf("Enter Student %d Details : ", i+1);
    scanf("%d %s %d %f", &s[i].rollNo, s[i].name, &s[i].age, &s[i].marks);  }
fwrite(s, sizeof(struct student), n, fp);
fclose(fp);
}

void displayStudents()
{
FILE *fp;
fp=fopen("SMS.txt", "rb");
if(fp == NULL)
{   printf("File could not be opened.\n");
    return; }
struct student temp;
while(fread(&temp, sizeof(struct student), 1, fp) == 1)
printf("%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);
fclose(fp);
while(getchar()!='\n');
getchar();
}

void searchStudent()
{
FILE *fp; 
fp=fopen("SMS.txt", "rb");
if(fp == NULL)
{   printf("File could not be opened.\n");
    return; }
int n,flag=0; struct student temp;
enum menu { NAME=1, ROLLNO };
printf("1. Search by NAME\n2. Search by ROLL NUMBER\n");
scanf("%d",&n);
system("cls");
if(n==ROLLNO)
{   int key;
    printf("Enter Student Roll Number : ");
    scanf("%d", &key);
    while(fread(&temp, sizeof(struct student), 1, fp) == 1)
    {   if(temp.rollNo == key)
        {   flag = 1;
            printf("%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);
            break;  }   }   }
else
{   char key[30];
    printf("Enter Student Name : ");
    scanf("%s", key);
    while(fread(&temp, sizeof(struct student), 1, fp) == 1)
    {   if(strcmp(temp.name,key)==0)
        {   flag = 1;
            printf("%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);
            break;  }   }   }
if(flag != 1) printf("NO RECORD FOUND");
fclose(fp);
while(getchar()!='\n');
getchar();
}

void updateStudent()
{
int key, flag=0,n;
struct student temp;
FILE *fp; 
fp=fopen("SMS.txt", "rb+");
if(fp == NULL)
{   printf("File could not be opened.\n");
    return; }

enum menu { MARKS=1, ENTIRE };
printf("1. Update MARKS\n2. Update ENTIRE RECORD\n");
scanf("%d",&n);
printf("Enter Student Roll Number : ");
scanf("%d", &key);
system("cls");
if(n==MARKS)
{   float newmarks;
    printf("Enter Updated Marks : ");
    scanf("%f", &newmarks);
    while(fread(&temp, sizeof(struct student), 1, fp) == 1)
    {   if(temp.rollNo == key)
        {   flag=1;
            printf("OLD RECORD:\n%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);
            temp.marks=newmarks;
            fseek(fp, -(long)sizeof(struct student), SEEK_CUR);
            fwrite(&temp, sizeof(struct student), 1, fp);
            printf("NEW RECORD:\n%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);  }
        if(flag == 1) break;    }   }
else
{   struct student temp1;
    printf("Enter Updated Details : ");
    scanf("%d %s %d %f", &temp1.rollNo, temp1.name, &temp1.age, &temp1.marks);
    while(fread(&temp, sizeof(struct student), 1, fp) == 1)
    {   if(temp.rollNo == key)
        {   flag=1;
            printf("OLD RECORD:\n%04d %-20s %03d %8.1f\n", temp.rollNo, temp.name, temp.age, temp.marks);
            fseek(fp, -(long)sizeof(struct student), SEEK_CUR);
            fwrite(&temp1, sizeof(struct student), 1, fp);
            printf("NEW RECORD:\n%04d %-20s %03d %8.1f\n", temp1.rollNo, temp1.name, temp1.age, temp1.marks);  }
        if(flag == 1) break;    }   }
if(flag != 1) printf("NO RECORD FOUND");
fclose(fp);
while(getchar()!='\n');
getchar();
}

void removeStudent()
{
int key, flag=0;
printf("Enter Student Roll Number : ");
scanf("%d", &key);
FILE *fp1,*fp2; 
fp1=fopen("SMS.txt", "rb");
if(fp1 == NULL)
{   printf("File could not be opened.\n");
    return; }
fp2=fopen("SMS_copy.txt", "wb");
if(fp2 == NULL)
{   fclose(fp1);
    printf("File could not be opened.\n");
    return; }
struct student temp;
while(fread(&temp, sizeof(struct student), 1, fp1) == 1)
{   if(temp.rollNo==key) 
    {   flag = 1;
        continue;   }
    fwrite(&temp, sizeof(struct student), 1, fp2);  }
if(flag != 1) printf("NO RECORD FOUND");
fclose(fp1);
fclose(fp2);
if(remove("SMS.txt") != 0)
    printf("Delete failed\n");
if(rename("SMS_copy.txt","SMS.txt") != 0)
    printf("Rename failed\n");
}