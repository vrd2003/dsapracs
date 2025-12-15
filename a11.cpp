#include<iostream>

using namespace std;

//Function to Count Length
void StringCount(char str[]){
 int i=0,count=0;
 for(i=0;str[i]!='\0';i++){
   count++;
 }
 cout<<count<<endl;
 cout<<"\n";
}


//Function to Reverse
void Reverse(char str[]){

   int i=0,count=0;
   string revstr;

   //String Count
    for(i=0;str[i]!='\0';i++){
    count++;
    }

    //String Reverse
    for(i=count-1;i>=0;i--){
        revstr+=str[i];
    }
    cout<<revstr<<endl;
    cout<<"\n";
}

//Function to check whether the following string is a Palindrome 
void Palindrome(char str[]){
  
   int count=0;
   string ogstr=str,revstr;

   //String Count
    for(int i=0;str[i]!='\0';i++){
      count++;
    }

    //String Reverse and check
    for(int i=count-1;i>=0;i--){
       revstr+=str[i];
    }

     if(revstr==ogstr){
        cout<<"It is a Palindrome"<<endl;
       }
       else{
        cout<<"It is a not Palindrome"<<endl;
       }
    cout<<"\n";
}

//Function to concatenate two strings
void StringConcat(char str1[],char str2[]){
  char str3[100]="";
  int i=0,j=0;

  for(i=0;str1[i]!='\0';i++){
      str3[i]=str1[i];
  }

  for(j=0;str2[j]!='\0';i++,j++){
      str3[i]=str2[j];
  }
  cout<<"Concatenated String is: "<<str3<<endl;
}

int main(){
    
    char str[100]="",str2[100]="";
    int choice;

    cout<<"Enter the String: "<<endl;
    cin>>str;
    cout<<"\n";

    do{

    cout<<"***MENU*** "<<endl;
    cout<<"1.LENGTH"<<endl;
    cout<<"2.REVERSE"<<endl;
    cout<<"3.PALINDROME"<<endl;
    cout<<"4.CONCATENATE"<<endl;
    cout<<"5.EXIT"<<endl;
    cout<<"\n"<<endl;

    cout<<"Enter the Choice: "<<endl;
    cin>>choice;
    
    
    switch(choice){

        case 1:
         StringCount(str);
         break;
         
        case 2:
         Reverse(str);
         break;

        case 3:
         Palindrome(str);
         break;

        case 4:
         cout<<"Enter the Second String"<<endl;
         cin>>str2;
         StringConcat(str,str2);
         break;

        default:
         exit(0);
     }
    }while(choice!=5);
  
  return 0;
}