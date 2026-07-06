/*
-------------------------------------------------------
Project : Smart Loan Management System
Language: C++
Author  : Sanjana Kumari
Concepts Used:
- Object Oriented Programming
- Inheritance
- Abstraction
- Polymorphism
- Virtual Functions
- File Handling
- Exception Handling
- Menu Driven Program

Description:
A console-based banking application that allows users to
manage customers, apply for different types of loans,
calculate EMI, store loan & customer records in files, and search
loan details using Loan ID or Customer ID.
-------------------------------------------------------
*/

#include<iostream>
#include<string>
#include<fstream>
#include<math.h>
#include<iomanip>
using namespace std;


class customer
{
private:
int customerId;
string name;
int age;
double salary;
float creditScore;

public:

//Takes customer information from user.
void getDetails()
{
cout<<"enter customer ID :"<<endl;
cin>>customerId;
cout<<"enter name :"<<endl;
cin>>name;
cout<<"enter age :"<<endl;
cin>>age;
try{
    if(age<0)
    {
        throw"age can't be negative";
    }
}
catch(const char &msg)
{
    cout<<msg<<endl;
    return;
}
cout<<"enter salary :"<<endl;
cin>>salary;
try{
    if(salary<0)
    {
        throw"salary can't be nagetive";
    }
}
catch(const char &msg){
    cout<<msg<<endl;
    return;
}
cout<<"enter credit score :"<<endl;
cin>>creditScore;
}

//Display user input
void display()
{
    cout<<"Customer ID :"<<customerId<<endl;
    cout<<"Customer name :"<<name<<endl;
cout<<"Customer age :"<<age<<endl;
cout<<"Customer salary :"<<salary<<endl;
cout<<"Customer credit score :"<<creditScore<<endl;
}

//Save customer data
void save()
{
    ofstream file("customer.txt" , ios::app);
    if(!file){
        cout<<"not open"<<endl;
    }
    file << customerId<<" "
 << name<<" "
<< age <<" "
<<salary<<" "
<<creditScore<<" "<<endl;
file.close();
cout<<"data saved successully"<<endl;
}

//Search using customer ID
bool search()
{
    int x ;
    bool found = false;
    
    cout<<"enter customer id to be search :"<<endl;
cin>>x;

 ifstream file("customer.txt");

while(file >>customerId >>name >>age>>salary>>creditScore){
    if(customerId == x)
    {
found = true;
cout<<"customer found"<<endl;
cout<<"customer id : "<<customerId<<endl;
cout<<"customer name : "<<name<<endl;
cout<<"customer age : "<<age<<endl;
cout<<"customer salary : "<<salary<<endl;
cout<<"customer credit score : "<<creditScore<<endl;
break;
    }
}
    if(!found){
        cout<<"customer not found"<<endl;
        return found;
    }

file.close();
return found;
}

//getters
int getID()
{
    return customerId;
}
int getAge()
{
    return age;
}
double getSal()
{
    return salary;
}
float getCredit()
{
    return creditScore;
}
};

//Base class for all loans
 class loan
 {
protected:
int loanId;
float amount;
float  intrest;
int month;
string loanType;

public:
//virtual funtion
virtual bool status(customer &c) = 0;

//Takes loan data from user
 void getInfo(){
cout<<"enter loan ID :"<<endl;
cin>>loanId;
cout<<"enter loan amount :"<<endl;
cin>>amount;
try{
    if(amount<0)
    {
        throw"amount can't be nagetive";
    }
}
catch(const char &msg){
    cout<<msg<<endl;
    return;
}
cout<<"enter loan intrest :"<<endl;
cin>>intrest;
cout<<"enter loan duration(in month) :"<<endl;
cin>>month;
cout<<"enter loan type :"<<endl;
cin>>loanType;
}

//Stores loan data
void loanSave(customer &d)
{
    ofstream file("loanData.txt", ios::app);
if(!file){
    cout<<"file not open"<<endl;
}
file<<fixed<<setprecision(2);
file << loanId<<" "
<<d.getID()<<" "
<<amount<<" "
<<intrest<<" "
<<month<<" "
<<loanType<<" "<<endl;
cout<<"Loan data saved successfully"<<endl;
file.close();
}
 
//Search using loan ID
void loanSearchById(customer &d){
    int u ;
    bool found = false;
    cout<<"enter loan ID to be searched :"<<endl;
    cin>>u;
    int cid = d.getID();

    ifstream file("loanData.txt");
    while(file>>loanId>>cid>>amount>>intrest>>month>>loanType){
        if(loanId == u)
        {
found = true;
cout<<"Loan details found"<<endl;
cout<<"loan ID is :"<<loanId <<endl;
cout<<"customer ID :"<<d.getID()<<endl;
cout<<"loan amount is :"<<amount <<endl;
cout<<"loan intrest :"<<intrest <<endl;
cout<<"duration of loan in month :"<<month <<endl;
cout<<"loan type :"<<loanType<<endl;
break;
        }
    }
if(!found)
 {
 cout<<"loan ID do not exist"<<endl;
    }
        file.close();
}

//Search using customer ID
void loanSearchByCId(customer &s)
{
    int u ;
    bool found = false;
    cout<<"enter Customer ID to be searched for loan details :"<<endl;
    cin>>u;

    int cid = s.getID();

    ifstream file("loanData.txt");
    
    while(file>>loanId>>cid>>amount>>intrest>>month>>loanType){
if(cid == u)
        {
found = true;
cout<<"Loan details found"<<endl;
cout<<"loan ID is :"<<loanId <<endl;
cout<<"customer ID :"<<cid<<endl;
cout<<"loan amount is :"<<amount <<endl;
cout<<"loan intrest :"<<intrest <<endl;
cout<<"duration of loan in month :"<<month <<endl;
cout<<"loan type :"<<loanType<<endl;
break;
        }
    }
if(!found) 
{
 cout<<"customer ID do not exist"<<endl;
    }
        file.close();
}

//EML calculation
 void EMI()
  {
float r = intrest/1200.0;;
float y = r + 1;
float z = pow(y, month);
float e = amount*r*z;
float d = z-1;
double emi = e/d;
double totalPayment = emi*month;
cout<<fixed<<setprecision(2);
cout<<"the EMI will be :"<<emi<<endl;
cout<<"total amount to be paid :"<<totalPayment<<endl;
}
};

//CAR LOAN
class carLoan: public loan
{
public:
bool status(customer &c) override
{
    bool eligiblity = false;
    cout<<"APPLYING FOR CAR LOAN"<<endl;
     cout<<"Checking eligibility..."<<endl;

if(c.getAge()>= 21 && c.getSal()>=30000 && c.getCredit()>=700 && amount<=1500000)
{
    cout<<"LOAN APPROVED!"<<endl;
    eligiblity = true;
    return eligiblity;
}
else 
{
    cout<<"LOAN REQUEST REJECTED"<<endl;
    if(c.getAge()<21)
    {
        cout<<"REASON : age must be atleast 21"<<endl;
    }
    if(c.getSal()<30000)
    {
        cout<<"REASON : salary is low "<<endl;
    }
    if(c.getCredit() < 700)
    {
        cout<<"REASON : credit score is low "<<endl;
    }
    if(amount > 1500000)
    {
        cout<<"REASON : amount is too high "<<endl;
    }
    return eligiblity;
 }
}
};

//HOME LOAN
class homeLoan: public loan
{
public:
bool status(customer &c) override
{
    bool eligiblity = false;
    cout<<"APPLYING FOR HOME LOAN"<<endl;
    cout<<"Checking eligibility..."<<endl;
if(c.getAge()>= 21 && c.getSal()>=50000 && c.getCredit()>=750 && amount<=9000000)
{
    cout<<"LOAN APPROVED!"<<endl;
    eligiblity = true;
    return eligiblity;
}
else
 {
    cout<<"LOAN REQUEST REJECTED"<<endl;
    if(c.getAge()<21)
    {
        cout<<"REASON : age must be atleast 21"<<endl;
    }
    if(c.getSal()<50000)
    {
        cout<<"REASON : salary is low "<<endl;
    }
    if(c.getCredit() < 750)
    {
        cout<<"REASON : credit score is low "<<endl;
    }
    if(amount > 9000000)
    {
        cout<<"REASON : amount is too high "<<endl;
    }
    return eligiblity;
 }
}
};

//PERSONAL LOAN
class personalLoan: public loan
{
public:
bool status(customer &c) override
{
    bool eligiblity = false;
    cout<<"APPLYING FOR PERSONAL LOAN"<<endl;
     cout<<"Checking eligibility..."<<endl;
    
if(c.getAge()>= 21 && c.getSal()>=25000 && c.getCredit()>=700 && amount<=1000000)
{
    cout<<"LOAN APPROVED!"<<endl;
    eligiblity = true;
return eligiblity;
}
else
 {
    cout<<"LOAN REQUEST REJECTED"<<endl;
    if(c.getAge()<21)
    {
        cout<<"REASON : age must be atleast 21"<<endl;
    }
    if(c.getSal()<25000)
    {
        cout<<"REASON : salary is low "<<endl;
    }
    if(c.getCredit() < 700)
    {
        cout<<"REASON : credit score is low "<<endl;
    }
    if(amount > 1000000)
    {
        cout<<"REASON : amount is too high "<<endl;
    }
    return eligiblity;
 }
}
};

//EDUCATION LOAN
class educationLoan: public loan
{
public:
bool status(customer &c) override
{
    bool eligiblity = false;
    cout<<"APPLYING FOR EDUCATION LOAN"<<endl;
 cout<<"Checking eligibility..."<<endl;
    
if(c.getAge()>= 18 && c.getAge()<=35 && c.getCredit()>=700 && amount<=1500000)
{
    cout<<"LOAN APPROVED!"<<endl;
    eligiblity = true;
    return eligiblity;
}
else
 {
    cout<<"LOAN REQUEST REJECTED"<<endl;
    if(c.getAge()<18)
    {
        cout<<"REASON : age must be atleast 21"<<endl;
    }
    if(c.getAge()>35)
    {
        cout<<"REASON : age must be under 35 "<<endl;
    }
    if(c.getCredit() < 700)
    {
        cout<<"REASON : credit score is low "<<endl;
    }
    if(amount > 1500000)
    {
        cout<<"REASON : amount is too high "<<endl;
    }
    return eligiblity;
 }
}
};



int main()
{
int choice;

//MENU
do
{
cout<<"WELCOME TO SMART LOAN MANAGEMENT SYSTEM"<<endl;
cout<<"1. Add new customer"<<endl;
cout<<"2. Search customer"<<endl;
cout<<"3. Apply for car loan"<<endl;
cout<<"4. Apply for home loan"<<endl;
cout<<"5. Apply for personal loan"<<endl;
cout<<"6. Apply for education loan"<<endl;
cout<<"7. Search loan info by loan ID"<<endl;
cout<<"8. Search loan info by customer ID"<<endl;
cout<<"9. Exit"<<endl;

cout<<"enter your choice :"<<endl;
    cin>>choice;
    switch(choice)
    {
    case 1:
      {  customer s1;
        s1.getDetails();
s1.display();
s1.save();
    break;
      }

case 2:
{
    customer s1;
    s1.search();
    break;
}

case 3:
{
    int c;
    cout<<"1. Already existed customer"<<endl;
    cout<<"2. New customer"<<endl;
    cout<<"enter your choice :"<<endl;
    cin>>c;
    switch(c)
    {
case 1:
{
    customer s1;
    carLoan c1;
    if( s1.search()==true)
    {
    c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
}
break;
}

case 2:
{
    customer s1;
    carLoan c1;
s1.getDetails();
s1.save();
c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
    break;
}

default:
{
    cout<<"invalid"<<endl;
    break;
}
} 
break;
}
case 4:
{
    int c;
    cout<<"1. Already existed customer"<<endl;
    cout<<"2. New customer"<<endl;
    cout<<"enter your choice :"<<endl;
    cin>>c;
    switch(c)
    {
case 1:{
    customer s1;
    homeLoan c1;
if( s1.search()==true)
{
    c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
}
break;
}

case 2:
{
    customer s1;
    homeLoan c1;
s1.getDetails();
s1.save();
c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
    break;
}

default:
{
    cout<<"invalid"<<endl;
    break;
}
}
break;
}
case 5:
{
    int c;
    cout<<"1. Already existed customer"<<endl;
    cout<<"2. New customer"<<endl;
    cout<<"enter your choice :"<<endl;
    cin>>c;
    switch(c)
    {
case 1:
{
    customer s1;
    personalLoan c1;
    if( s1.search()==true)
    {
    c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
}
break;
}

case 2:
{
    customer s1;
    personalLoan c1;
s1.getDetails();
s1.save();
c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
    break;
}

default:
{
    cout<<"invalid"<<endl;
    break;
}
}
break;
}
case 6:
{
    int c;
    cout<<"1. Already existed customer"<<endl;
    cout<<"2. New customer"<<endl;
    cout<<"enter your choice :"<<endl;
    cin>>c;
    switch(c)
    {
case 1:
{
    customer s1;
    educationLoan c1;
    if( s1.search()==true)
    {
    c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
}
break;
}

case 2:
{
    customer s1;
    educationLoan c1;
s1.getDetails();
s1.save();
c1.getInfo();
    if(c1.status(s1)== true)
    {
        c1.loanSave(s1);
        c1.EMI();
    }
    break;
}

default:
{
    cout<<"invalid"<<endl;
    break;
}
}
break;
}

case 7:
{
    customer s1;
    carLoan c1;
    c1.loanSearchById(s1);
    break;
}
case 8:
{
    customer s1;
    carLoan c1;
    c1.loanSearchByCId(s1);
    break;
}
case 9:
{
    cout<<"THANK YOU for using Smart Loan Eligibility System"<<endl;
    break;
}

    default:
    cout<<"invalid number !!"<<endl;
        break;
    
} 
}while (choice !=9);

return 0;
 
}



