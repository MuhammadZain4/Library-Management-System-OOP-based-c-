#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class Book
{
    int book_id;
    string title;
    string author;
    int quantity;

public:
    Book()
    {
        book_id = 0;
        title = "";
        author = "";
        quantity = 0;
    }

    void input_detail()
    {
        cout << "Enter book id: ";
        cin >> book_id;
        cin.ignore();
        cout << "Enter title: ";
        getline(cin, title);
        cout << "Enter author name: ";
        getline(cin, author);
        cout << "Enter quantity: ";
        cin >> quantity;
    }

    void borrow_book()
    {
        if (quantity > 0)
        {
            quantity--;
            cout << "book borrowed succesfully" << endl;
        }
        else
        {
            cout << "Sorry!, this book is out of stock" << endl;
        }
    }

    void returnbook()
    {
        quantity++;
    }

    void display()
    {
        cout << "Book ID: " << book_id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Quantity: " << quantity << endl;
    }

    int get_bookid()
    {
        return book_id;
    }

    int getquantity()
    {
        return quantity;
    }

    string get_title() 
    {
        return title;
    }
    string get_author() 
    { 
        return author; 
    }

    
    void saveToFile(ofstream& fout)
    {
        fout << book_id << "," << title << "," << author << "," << quantity << endl;
    }

    void loadFromFile(int id, string t, string a, int q)
    {
        book_id = id;
        title = t;
        author = a;
        quantity = q;
    }
};

// ---------- File Functions ----------
void saveAllBooks(Book s[], int count)
{
    ofstream fout("books.txt");
    for (int i = 0; i < count; i++)
    {
        s[i].saveToFile(fout);
    }
    fout.close();
}

int loadAllBooks(Book s[])
{
    ifstream fin("books.txt");
    if (!fin.is_open()) return 0;

    int id, q;
    string t, a, line;
    int count = 0;

    while (getline(fin, line))
    {
        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);
        size_t p3 = line.find(",", p2 + 1);

        id = stoi(line.substr(0, p1));
        t = line.substr(p1 + 1, p2 - p1 - 1);
        a = line.substr(p2 + 1, p3 - p2 - 1);
        q = stoi(line.substr(p3 + 1));

        s[count].loadFromFile(id, t, a, q);
        count++;
    }
    fin.close();
    return count;
}

// ---------- Main ----------
int main()
{
    Book s[100];
    int choice;
    int count = 0;

    count = loadAllBooks(s);

    do
    {
        cout << "--------MENU--------" << endl;
        cout << "1: Add a new book: " << endl;
        cout << "2: View all books: " << endl;
        cout << "3: Borrow a book: " << endl;
        cout << "4: Return a book: " << endl;
        cout << "5: Exit program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            if (count < 100)
            {
                s[count].input_detail();
                count++;
                cout << "Book added succesfully" << endl;
                saveAllBooks(s, count); // save to file
            }
            else
            {
                cout << "Limit reached" << endl;
            }
        }

        if (choice == 2)
        {
            if (count == 0)
            {
                cout << "No book is available" << endl;
            }
            else
            {
                bool any = false;
                for (int i = 0; i < count; i++)
                {
                    if (s[i].getquantity() > 0)
                    {
                        s[i].display();
                        any = true;
                    }
                }
                if (!any)
                {
                    cout << "No book is available right now (all books borrowed)." << endl;
                }
            }
        }

        if (choice == 3)
        {
            if (count == 0)
            {
                cout << "no books is present to borrow" << endl;
            }
            else
            {
                int id;
                bool found = false;
                cout << "Enter book id you want to borrow: ";
                cin >> id;

                for (int i = 0; i < count; i++)
                {
                    if (s[i].get_bookid() == id)
                    {
                        s[i].borrow_book();
                        saveAllBooks(s, count);
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    cout << "This book is not present:" << endl;
                }
            }
        }

        if (choice == 4)
        {
            if (count == 0)
            {
                cout << "No book is available in the library" << endl;
            }
            else
            {
                int b;
                bool found = false;
                cout << "enter a book_id you want to return: ";
                cin >> b;
                for (int i = 0; i < count; i++)
                {
                    if (s[i].get_bookid() == b)
                    {
                        s[i].returnbook();
                        cout << "Thank You for returning book" << endl;
                        saveAllBooks(s, count);
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    cout << "This book is not in our libraray" << endl;
                }
            }
        }

    } while (choice != 5);

    cout << "Exit program" << endl;
}
