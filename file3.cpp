#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;


class Book
{
  public:
    int id;
    char title[100];
    char author[100];
    bool issued;

    void input()
    {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 100);

        cout << "Enter Author Name: ";
        cin.getline(author, 100);

        issued = false;
    }

    void display()
    {
        cout << "\nBook ID : " << id;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;
        cout << "\nStatus  : " << (issued ? "Issued" : "Available");
        cout << "\n---------------------------";
    }
};

void addBook()
{
    Book b;

    ofstream file("library.dat", ios::binary | ios::app);

    b.input();

    file.write((char*)&b, sizeof(b)); 
    //object ki size

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks()
{
    Book b;

    ifstream file("library.dat", ios::binary);

    while(file.read((char*)&b, sizeof(b)))
    {
        b.display();
    }

    file.close();
}

void searchTitle()
{
    Book b;
    char search[100];
    bool found = false;

    cin.ignore();

    cout << "Enter Book Title: ";
    cin.getline(search,100);

    ifstream file("library.dat", ios::binary);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(strcmp(b.title,search)==0)
        {
            b.display();
            found=true;
        }
    }

    if(!found)
        cout<<"Book Not Found.";

    file.close();
}

void searchAuthor()
{
    Book b;
    char search[100];
    bool found=false;

    cin.ignore();

    cout<<"Enter Author Name: ";
    cin.getline(search,100);

    ifstream file("library.dat",ios::binary);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(strcmp(b.author,search)==0)
        {
            b.display();
            found=true;
        }
    }

    if(!found)
        cout<<"No Books Found.";

    file.close();
}

void issueBook()
{
    int id;
    Book b;

    cout<<"Enter Book ID: ";
    cin>>id;

    fstream file("library.dat",ios::binary|ios::in|ios::out);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(b.id==id)
        {
            if(b.issued)
            {
                cout<<"Book Already Issued.\n";
            }
            else
            {
                b.issued=true;

                int pos=file.tellg();

                file.seekp(pos-sizeof(b));

                file.write((char*)&b,sizeof(b));

                cout<<"Book Issued Successfully.\n";
            }

            file.close();
            return;
        }
    }

    cout<<"Book Not Found.\n";

    file.close();
}

void returnBook()
{
    int id;
    Book b;

    cout<<"Enter Book ID: ";
    cin>>id;

    fstream file("library.dat",ios::binary|ios::in|ios::out);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(b.id==id)
        {
            if(!b.issued)
            {
                cout<<"Book Already Available.\n";
            }
            else
            {
                b.issued=false;

                int pos=file.tellg();

                file.seekp(pos-sizeof(b));

                file.write((char*)&b,sizeof(b));

                cout<<"Book Returned Successfully.\n";
            }

            file.close();
            return;
        }
    }

    cout<<"Book Not Found.\n";

    file.close();
}

int main()
{
    int choice;

    do
    {
        cout<<"\n====== LIBRARY MANAGEMENT SYSTEM ======\n";
        cout<<"1. Add Book\n";
        cout<<"2. Display Books\n";
        cout<<"3. Search by Title\n";
        cout<<"4. Search by Author\n";
        cout<<"5. Issue Book\n";
        cout<<"6. Return Book\n";
        cout<<"7. Exit\n";

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchTitle();
            break;

        case 4:
            searchAuthor();
            break;

        case 5:
            issueBook();
            break;

        case 6:
            returnBook();
            break;

        case 7:
            cout<<"Thank You!\n";
            break;

        default:
            cout<<"Invalid Choice.\n";
        }

    }while(choice!=7);

    return 0;
}