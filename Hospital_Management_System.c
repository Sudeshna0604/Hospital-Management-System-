#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct ad
{
    char name[30];
    char disease[30];
    int cabin;
    int phone;
    int age;
};

struct ad x[100];

int num = 0;
int i,g;

void readFile();
void writeFile();
void add();
void view();
void search();
void edit();
void del();

int main()
{
    int c=0;

    readFile();

    printf("===== Simple Hospital Management System =====\n");

    while(c!=6)
    {
        printf("\n1. Add Information");
        printf("\n2. View Information");
        printf("\n3. Search");
        printf("\n4. Edit Information");
        printf("\n5. Delete Information");
        printf("\n6. Exit");

        printf("\n\nEnter option: ");
        scanf("%d",&c);

        switch(c)
        {
            case 1:
                add();
                break;

            case 2:
                view();
                break;

            case 3:
                search();
                break;

            case 4:
                edit();
                break;

            case 5:
                del();
                break;

            case 6:
                writeFile();
                printf("\nData Saved. Exiting...\n");
                break;

            default:
                printf("\nInvalid choice\n");
        }
    }

    return 0;
}

void add()
{
    int n;

    printf("\nHow many patients to add: ");
    scanf("%d",&n);

    for(i=num;i<num+n;i++)
    {
        printf("\nEnter name: ");
        scanf(" %[^\n]",x[i].name);

        printf("Enter disease: ");
        scanf(" %[^\n]",x[i].disease);

        printf("Enter age: ");
        scanf("%d",&x[i].age);

        printf("Enter cabin number: ");
        scanf("%d",&x[i].cabin);

        printf("Enter phone number: ");
        scanf("%d",&x[i].phone);
    }

    num += n;

    printf("\nPatient information added successfully.\n");
}

void view()
{
    if(num==0)
    {
        printf("\nNo records found.\n");
        return;
    }

    for(i=0;i<num;i++)
    {
        printf("\n--- Patient %d ---\n",i);
        printf("Name: %s\n",x[i].name);
        printf("Disease: %s\n",x[i].disease);
        printf("Age: %d\n",x[i].age);
        printf("Cabin: %d\n",x[i].cabin);
        printf("Phone: %d\n",x[i].phone);
    }
}

void search()
{
    char name[30];
    int found=0;

    printf("\nEnter patient name to search: ");
    scanf(" %[^\n]",name);

    for(i=0;i<num;i++)
    {
        if(strcmp(name,x[i].name)==0)
        {
            printf("\nRecord Found\n");
            printf("Name: %s\n",x[i].name);
            printf("Disease: %s\n",x[i].disease);
            printf("Age: %d\n",x[i].age);
            printf("Cabin: %d\n",x[i].cabin);
            printf("Phone: %d\n",x[i].phone);
            found=1;
        }
    }

    if(!found)
        printf("\nRecord not found\n");
}

void edit()
{
    int s;

    printf("\nEnter patient serial number (0-%d): ",num-1);
    scanf("%d",&s);

    if(s>=num)
    {
        printf("Invalid number\n");
        return;
    }

    printf("\nEnter new name: ");
    scanf(" %[^\n]",x[s].name);

    printf("Enter new disease: ");
    scanf(" %[^\n]",x[s].disease);

    printf("Enter new age: ");
    scanf("%d",&x[s].age);

    printf("Enter new cabin: ");
    scanf("%d",&x[s].cabin);

    printf("Enter new phone: ");
    scanf("%d",&x[s].phone);

    printf("\nRecord updated successfully.\n");
}

void del()
{
    int s;

    printf("\nEnter patient serial number to delete: ");
    scanf("%d",&s);

    if(s>=num)
    {
        printf("Invalid number\n");
        return;
    }

    for(i=s;i<num-1;i++)
    {
        x[i]=x[i+1];
    }

    num--;

    printf("\nRecord deleted successfully.\n");
}

void readFile()
{
    FILE *fp;

    fp=fopen("patient.dat","rb");

    if(fp==NULL)
        return;

    num=fread(x,sizeof(struct ad),100,fp);

    fclose(fp);
}

void writeFile()
{
    FILE *fp;

    fp=fopen("patient.dat","wb");

    if(fp==NULL)
    {
        printf("File error\n");
        exit(1);
    }

    fwrite(x,sizeof(struct ad),num,fp);

    fclose(fp);
}