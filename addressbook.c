#include "addressbook.h"
#include<string.h>

//-------------Load contacts to the file------------//

void load_contact(struct AddressBook* addressBook)
{
    int i = 0;
    FILE* load;
    load = fopen("contact.txt","r");
    if(load == NULL)
    {
        return;
    }
    while(fscanf(load ,"%[^,] , %[^,] , %[^\n]\n",
        addressBook->contacts[i].name ,addressBook->contacts[i].phone,addressBook->contacts[i].email )==3)
    {
        i++;
        addressBook->contactCount++;
    }
    fclose(load);

}

//-------------------------Number Validation-------------------------//

int number_validation(char* num , struct AddressBook* addressBook)
{
    int i , len , limit;
    limit=addressBook->contactCount;

    for(i=0 ; i<limit ; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,num)==0)
        {
            return 1;
        }
    }

    //--checking the length=10--//

    len=strlen(num);

    if(len!=10)
    {
        return 1;
    }

    //--checking string contain digits only--//

    for(i=0 ; num[i]!='\0' ; i++)
    {
        if(num[i]>='0' && num[i]<='9')
        {
            continue;
        }
        else 
        {
            return 1;
        }
    }
    
    //--Checking the first digit is between 6 & 9--//
    
    if(num[0]>='6' && num[0]<='9')
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

//-------------------------Number Validation-------------------------//

int email_validate(char* email, struct AddressBook* addressBook)
{
    int i, count=0,flag=0,len,limit;
    char com[5]=".com";
    limit=addressBook->contactCount;
    

    for(i=0 ; i<limit ; i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 1;
        }
    }

  //--Checking the @ character--//
    
    if(email[0]=='@')
    {
        return 1;
    } 
    for (i=0; email[i]!='\0' ; i++)
    {
        if(email[i]=='@')
        {
            count++;
            if(email[i+1]>='a' && email[i+1]<='z')
            {
                continue;
            }
            else
            {
                return 1;
            }
        }
    }
    if(count==0)
    {
        return 1;
    }

    // --check.com present in last--//

    len=strlen(email);
    len=len-1;
    for(i=3 ; i>=0 ; i--)
    {
        if(email[len]==com[i])
        {
            flag++;
        }
        len--;
    }
    if(flag==4)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

void add_contact(struct AddressBook *addressBook)
{
    int i,out=1;
    i=addressBook->contactCount;

    printf("Enter the name : ");
    scanf("%s",addressBook->contacts[i].name);

    do
    {
        printf("Enter the Number : ");
        scanf("%s",addressBook->contacts[i].phone);
    }while (number_validation(addressBook->contacts[i].phone,addressBook)==1);

    do
    {
        printf("Enter the Email : ");
        scanf("%s",addressBook->contacts[i].email);
    } while(email_validate(addressBook->contacts[i].email,addressBook)==1);


   addressBook->contactCount++;
   
}

//--------------- Search the contact is present or not ----------------//

int Search(char* check , int select, struct AddressBook *addressBook )
{

    int limit , index=0;
    int i ,ret;
    limit = addressBook->contactCount;
    index = addressBook->ir_size;


    if(select==1)
    {
        for(i=0 ; i<limit ; i++)
        {
            if(strcasestr(addressBook->contacts[i].name,check)!=NULL)
            {
                
                addressBook->index_record[index] = i;
                index++;
            }   
        } 
        if(index==0)
        {
            
            printf("Contact not found. Please check the name entered\n ");
            return index;
        }  
        else
        {
            return index;
        }
    }
    if(select==2)
    {
        for(i=0 ; i<limit ; i++)
        {
            if(strstr(addressBook->contacts[i].phone,check)!=NULL)
            {
                
                addressBook->index_record[index] = i;
                index++;
            }   
        } 
        if(index==0)
        {
            

            printf("Contact not found. Please check the phone entered \n");
           return index;
        }
        else
        {
            return index;
        }    
    }
    if(select==3)
    {
        for(i=0 ; i<limit ; i++)
        {
            if(strcasestr(addressBook->contacts[i].email,check)!=NULL)
            {
                
                addressBook->index_record[index] = i;
                index++;
            }   
        } 
        if(index==0)
        {
            
            printf("Contact not found. Please check the email entered\n ");
            return index;
        }    
        else
        {
            return index;
        }
    }
}

//-------------------- Search Contacts -------------------//

void search_contact(struct AddressBook *addressBook)
{

    int choice , i , limit=0 ;
    char check[15];

    if(addressBook->contactCount == 0 )
    {
	    printf("Contact not found. Add contact\n");
    }
    else
    {
        printf("\n");
        printf("Enter the details to Search contacts\n");
        printf("1. Enter the name\n");
        printf("2. Enter the Phone number\n");
        printf("3. Enter the Email id\n");

        printf("Enter your choice :");
	    scanf("%d",&choice);

        switch(choice)
        {
            case 1: 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
               limit = Search(check,choice,addressBook);
            }

            printf("\n");

            printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");

            for(i=0 ; i<limit ; i++)
            {
                printf("%-5d %-20s %-15s %-25s\n",i+1,
                    addressBook->contacts[addressBook->index_record[i]].name , 
                    addressBook->contacts[addressBook->index_record[i]].phone , 
                    addressBook->contacts[addressBook->index_record[i]].email);
            }

            break;

            case 2:
            while(limit==0)
            {
                printf("Enter the Number : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }

            printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");

            for(i=0 ; i<limit ; i++)
            {
                printf("%-5d %-20s %-15s %-25s\n", i+1,
                    addressBook->contacts[addressBook->index_record[i]].name , 
                    addressBook->contacts[addressBook->index_record[i]].phone , 
                    addressBook->contacts[addressBook->index_record[i]].email);
            }
            break;

            case 3:
            while(limit==0)
            {
                printf("Enter the email : ");
                scanf("%s",check);
               limit = Search(check,choice,addressBook);
            }

            printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");

            for(i=0 ; i<limit ; i++)
            {
                printf("%-5d %-20s %-15s %-25s\n", i+1 ,
                    addressBook->contacts[addressBook->index_record[i]].name ,
                    addressBook->contacts[addressBook->index_record[i]].phone , 
                    addressBook->contacts[addressBook->index_record[i]].email);
            }
            break;

            default:
            printf("Invalid Choice. Please try again\n");
        }
    
    }
}

//--------------------Edit the Contact-------------------//

void edit(int limit , struct AddressBook *addressBook )
{
    int i , slno , select;

        printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");

        for(i=0  ; i<limit ; i++)
            {
                printf("%-5d %-20s %-15s %-25s\n",  i+1,
                    addressBook->contacts[addressBook->index_record[i]].name , 
                    addressBook->contacts[addressBook->index_record[i]].phone , 
                    addressBook->contacts[addressBook->index_record[i]].email);
            }

            printf("Select Which contact to be edit : ");

            scanf("%d", &slno);

            slno=slno-1;

            printf("%-5s %-20s %-15s %-25s" ,"SL No" , "Name" , "Phone No" , "Email\n");
            printf("\n %-5d %-20s %-15s %-25s\n", 1,
                    addressBook->contacts[addressBook->index_record[slno]].name , 
                    addressBook->contacts[addressBook->index_record[slno]].phone , 
                    addressBook->contacts[addressBook->index_record[slno]].email);

            //---------selecting parameter to edit--------//

            printf("1. Edit the name\n");
            printf("2. Edit the Number\n");
            printf("3. Edit the Email id\n");
            printf("Select the option to edit : ");

            scanf("%d" , &select);

            if(select==1)
            {
                printf("Enter the name : ");
                scanf("%s",addressBook->contacts[slno].name);
            }
            else if(select==2)
            {
                do
                {
                    printf("Enter the Number : ");
                    scanf("%s",addressBook->contacts[slno].phone);
                }   while (number_validation(addressBook->contacts[slno].phone,addressBook)==1);

            }   
                
            else if(select==3)
            {
                do
                {
                    printf("Enter the Email : ");
                    scanf("%s",addressBook->contacts[slno].email);
                }   while(email_validate(addressBook->contacts[slno].email,addressBook)==1);
            }
            else
            {
                printf("Enter  a valid option");
            }
}

void edit_contact(struct AddressBook *addressBook)
{
    int choice , limit=0 , i ;
    char check[20];
    

    if(addressBook->contactCount == 0 )
    {
	    printf("Contact not found\n");
    }
    else
    {
     //----------entering to search -----------//

        printf("\nEnter the details to Edit\n");
        printf("1. Enter the name\n");
        printf("2. Enter the Phone number\n");
        printf("3. Enter the Email id\n");

        printf("Enter your choice :");
	    scanf("%d",&choice);


        if(choice==1)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            edit(limit ,addressBook);
        }

        else if(choice==2)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            edit(limit ,addressBook);
        }

        else if(choice==3)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            edit(limit ,addressBook);
        }
    }
}

//-----------------Delete the contact-------------------//

void delete(int limit , struct AddressBook* addressBook)
{
    int i, slno , select, shift;

    printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");
    for(i=0  ; i<limit ; i++)
    {
        printf("%-5d %-20s %-15s %-25s\n",  i+1,
            addressBook->contacts[addressBook->index_record[i]].name , 
            addressBook->contacts[addressBook->index_record[i]].phone , 
            addressBook->contacts[addressBook->index_record[i]].email);
    }

        printf("Select Which contact to be delete : ");
        scanf("%d", &slno);

        slno=slno-1;

        printf("%-5s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");
        printf("\n %-5d %-20s %-15s %-25s\n", 1,
                    addressBook->contacts[addressBook->index_record[slno]].name , 
                    addressBook->contacts[addressBook->index_record[slno]].phone , 
                    addressBook->contacts[addressBook->index_record[slno]].email);
        
        printf("Are you sure you want to delete the Contact\n");
        printf("1. yes\n");
        printf("2. No\n");
        
        scanf("%d",&select);
        
        shift = addressBook->index_record[slno];
        printf("%d" , shift);
        switch(select)
        {
            case 1: 
            for(i= shift ; i<addressBook->contactCount-1 ; i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
            break;
            case 2:
            printf("Not deleting the contact\n");
            break;

        }

}
void delete_contact(struct AddressBook *addressBook)
{
    int choice , limit=0 , i ;
    char check[20];
    if(addressBook->contactCount == 0 )
    {
	    printf("Contact not found\n");
    }
    else
    {
     //----------Entering to search -----------//

        printf("\nEnter the details to Delete\n");
        printf("1. Enter the name\n");
        printf("2. Enter the Phone number\n");
        printf("3. Enter the Email id\n");

        printf("Enter your choice :");
	    scanf("%d",&choice);


        if(choice==1)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            delete(limit ,addressBook);
        }

        else if(choice==2)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            delete(limit ,addressBook);
        }

        else if(choice==3)
        { 
            while(limit==0)
            {
                printf("Enter the Name : ");
                scanf("%s",check);
                limit = Search(check,choice,addressBook);
            }
            delete(limit ,addressBook);
        }
    }
}

//---------------------List the contacts----------------//

void list_contacts(struct AddressBook *addressBook)
{
    int i;
    if(addressBook->contactCount == 0 )
    {
	    printf("Contact not found\n");
    }

    printf("----------------------------------------------------------------------\n");

    printf("%-8s %-20s %-15s %-25s\n" ,"SL No" , "Name" , "Phone No" , "Email");

    printf("------------------------------------------------------------------------\n");
    for(i=0 ; i<addressBook->contactCount ; i++)
    {
        printf("%-8d %-20s %-15s %-25s\n",i+1,
            addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("---------------------------------------------------------------------\n");

}

//--------------------Save the Contacts-----------------//

void save_contact(struct AddressBook *addressBook)
{
    int i , count=0 ;
    FILE* save;
    save = fopen("Contact.txt","w");
    count = addressBook->contactCount;
    for(i=0 ; i<count ; i++)
    {
        fprintf(save,"%s, %s, %s\n",
            addressBook->contacts[i].name , addressBook->contacts[i].phone , addressBook->contacts[i].email);
    }
    fclose(save);
}

