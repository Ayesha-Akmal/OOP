#include <iostream>
using namespace std;
class LibraryResource {
protected:
    int resourceID;
    string title;
    string author;
    bool isAvailable;

public:
    LibraryResource(int id = 0, string t = "", string a = "", bool avail = true)
    {
        resourceID = id;
        title = t;
        author = a;
        isAvailable = avail;
    }
    int getID() 
    {
        return resourceID;
    }
    bool getAvailability()
    {
        return isAvailable;
    }
    void setAvailability(bool isAvailable) 
    {
        this->isAvailable = isAvailable;
    }
    virtual void displayDetails()
    {
        cout << "ID: " << resourceID<< ", Title: " << title<< ", Author: " << author<< ", Available: " << (isAvailable ? "Yes" : "No") << endl;
    }

    virtual int calculateLateFee(int daysLate) 
    {
        return 0;
    }
};
class Book : public LibraryResource {
    string ISBN;
    int pageCount;

public:
    Book(int id = 0, string t = "", string a = "", string isbn = "", int pages = 0): LibraryResource(id, t, a) 
    {
        ISBN = isbn;
        pageCount = pages;
    }
    int calculateLateFee(int daysLate)
    {
        return daysLate * 5;
    }
    void displayDetails() 
    {
        LibraryResource::displayDetails();
        cout << "ISBN: " << ISBN << ", Pages: " << pageCount << endl;
    }
};
class Magazine : public LibraryResource 
{
    int issueNumber;
public:
    Magazine(int id = 0, string t = "", string a = "", int issue = 0): LibraryResource(id, t, a) 
    {
        issueNumber = issue;
    }
    int calculateLateFee(int daysLate)
    {
        return daysLate * 3;
    }
    void displayDetails() 
    {
        LibraryResource::displayDetails();
        cout << "Issue Number: " << issueNumber << endl;
    }
};
class DVD : public LibraryResource 
{
    int duration;
public:
    DVD(int id = 0, string t = "", string a = "", int dur = 0): LibraryResource(id, t, a) 
    {
        duration = dur;
    }
    int calculateLateFee(int daysLate) 
    {
        return daysLate * 10;
    }
    void displayDetails() 
    {
        LibraryResource::displayDetails();
        cout << "Duration: " << duration << " mins" << endl;
    }
};
class LibraryMember {
    int memberID;
    string name;
    LibraryResource borrowedItems[10];                                       // composition
    int itemCount;
public:
    LibraryMember(int id = 0, string n = "") 
    {
        memberID = id;
        name = n;
        itemCount = 0;
    }
    int getID() 
    { 
        return memberID; 
    }
    void borrowResource(LibraryResource res)
    {
        if (!res.getAvailability())
        {
            cout << "Resource already borrowed!\n";
            return;
        }
        if (itemCount >= 10) 
        {
            cout << "Borrowing limit reached!\n";
            return;
        }
        res.setAvailability(false);
        borrowedItems[itemCount++] = res;
        cout << "Resource borrowed successfully!\n";
    }
    void returnResource(int resourceID)
    {
        for (int i = 0; i < itemCount; i++) 
        {
            if (borrowedItems[i].getID() == resourceID)
            {
                for (int j = i; j < itemCount - 1; j++) 
                {
                    borrowedItems[j] = borrowedItems[j + 1];
                }
                itemCount--;
                cout << "Returned successfully!\n";
                return;
            }
        }
        cout << "Resource not found!\n";
    }
    void displayBorrowedItems() 
    {
        if (itemCount == 0)
        {
            cout << "No borrowed items\n";
            return;
        }
        for (int i = 0; i < itemCount; i++) 
        {
            borrowedItems[i].displayDetails();
        }
    }
    int calculateTotalLateFee(int daysLate)
    {
        int total = 0;
        for (int i = 0; i < itemCount; i++)
        {
            total += borrowedItems[i].calculateLateFee(daysLate);
        }
        return total;
    }
    friend void adminView(class Library&);
};
class Library 
{
    LibraryResource resources[50];
    LibraryMember members[50];
    int resCount;
    int memCount;
public:
    Library() 
    {
        resCount = 0;
        memCount = 0;
    }
    Library* addResource(LibraryResource res)
    {
        if (resCount < 50)
        {
            this->resources[resCount++] = res;
        }
        return this;
    }
    void addMember(LibraryMember mem) 
    {
        if (memCount < 50) {
            members[memCount++] = mem;
        }
    }
    LibraryResource* findResource(int id)
    {
        for (int i = 0; i < resCount; i++)
        {
            if (resources[i].getID() == id)
                return &resources[i];
        }
        return NULL;
    }
    LibraryMember* findMember(int id)
    {
        for (int i = 0; i < memCount; i++)
        {
            if (members[i].getID() == id)
                return &members[i];
        }
        return NULL;
    }
    void displayResources()
    {
        for (int i = 0; i < resCount; i++)
        {
            resources[i].displayDetails();
        }
    }
    friend void adminView(Library&);
};
void adminView(Library& lib) 
{
    cout << "\n--- ADMIN VIEW ---\n";
    cout << "\nResources:\n";
    for (int i = 0; i < lib.resCount; i++) 
    {
        lib.resources[i].displayDetails();
    }
    cout << "\nMembers:\n";
    for (int i = 0; i < lib.memCount; i++) 
    {
        cout << "Member ID: " << lib.members[i].memberID
            << ", Name: " << lib.members[i].name << endl;

        lib.members[i].displayBorrowedItems();
    }
}
int main()
{
    Library lib;
    int choice;
    do 
    {
        cout << "1.Add Resource\n2.Add Member\n3.Borrow\n4.Return\n5.Show Resources\n6.Show Member Items\n7.Late Fee\n8.Admin View\n9.Exit\nChoice: ";
        cin >> choice;
        if (choice == 1)
        {
            int type, id;
            string title, author;
            cout << "1.Book 2.Magazine 3.DVD: ";
            cin >> type;
            cout << "Enter ID Title Author: ";
            cin >> id >> title >> author;
            if (type == 1)
            {
                string isbn; int pages;
                cout << "Enter ISBN and Pages: ";
                cin >> isbn >> pages;
                lib.addResource(Book(id, title, author, isbn, pages));
            }
            else if (type == 2)
            {
                int issue;
                cout << "Enter Issue Number: ";
                cin >> issue;
                lib.addResource(Magazine(id, title, author, issue));
            }
            else
            {
                int dur;
                cout << "Enter Duration: ";
                cin >> dur;
                lib.addResource(DVD(id, title, author, dur));
            }
        }
        else if (choice == 2)
        {
            int id; string name;
            cout << "Enter Member ID and Name: ";
            cin >> id >> name;
            lib.addMember(LibraryMember(id, name));
        }

        else if (choice == 3)
        {
            int mid, rid;
            cout << "Enter MemberID and ResourceID: ";
            cin >> mid >> rid;

            LibraryMember* m = lib.findMember(mid);
            LibraryResource* r = lib.findResource(rid);
            if (m && r)
            {
                m->borrowResource(*r);
                r->setAvailability(false);
            }
            else
            {
                cout << "Invalid ID\n";
            }
        }
        else if (choice == 4)
        {
            int mid, rid;
            cout << "Enter MemberID and ResourceID: ";
            cin >> mid >> rid;
            LibraryMember* m = lib.findMember(mid);
            LibraryResource* r = lib.findResource(rid);
            if (m && r)
            {
                m->returnResource(rid);
                r->setAvailability(true);
            }
        }
        else if (choice == 5)
        {
            lib.displayResources();
        }
        else if (choice == 6)
        {
            int id;
            cout << "Enter Member ID: ";
            cin >> id;
            LibraryMember* m = lib.findMember(id);
            if (m) m->displayBorrowedItems();
            else cout << "Member not found\n";
        }
        else if (choice == 7)
        {
            int id, days;
            cout << "Enter Member ID and Days Late: ";
            cin >> id >> days;
            LibraryMember* m = lib.findMember(id);
            if (m)
                cout << "Total Fee: " << m->calculateTotalLateFee(days) << endl;
        }
        else if (choice == 8)
        {
            adminView(lib);
        }
        else
            cout << "INVALID CHOICE" << endl;
    } while (choice != 9);
    return 0;
}