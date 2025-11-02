
#include"auth.h"
#include<string.h>
#include<stdio.h>
int check();
int check()
{
    struct pass s;
   struct pass t;
    int x, n, ct = 0;

FILE *x1;
    start:
  x1=fopen("authet.txt","r");
  if(x1==NULL)
  {
    printf("Error! Can't open file");
  }
   while(ct<3)
     {   printf("username : ");
        fgets(s.username, 20, stdin);
        s.username[strcspn(s.username, "\n")] = '\0';
        printf("password : ");
        fgets(s.password, 20, stdin);
        s.password[strcspn(s.password, "\n")] = '\0';
         while(fscanf(x1,"%s  %s",t.username,t.password)==2)
            {
            if(strcmp(s.username,t.username)==0 && strcmp(s.password,t.password)==0)
{
    printf("login successful!\n");
    fclose(x1);
    return 0;
}}
rewind(x1);
fclose(x1);
printf("Login unsuccessful  !  Try again.\n");
         ct++;
            if (ct == 3)
            {
                printf("Account temporarly banned due to many unsuccessful logins.");
                
                return 1;
            }
   
    printf("Input 1 to continue \n2 to exit permanently\n");
    int x;
   scanf("%d",&x);
   getchar();
       if(x!=1)
{
        printf("exiting...!");
        return 1;

     }
     else{
      goto start;
     }
    }
 
 
  
return 0;

}

