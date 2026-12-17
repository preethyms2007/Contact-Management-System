File name: ContactManagementSystem.cpp


Code


#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <cctype>
using namespace std;


struct Contact
{
    string name;
    string phone;
    string email;
};


vector<Contact> contacts;


void saveContacts()
{
    ofstream file("contacts.txt");


    for (const auto &c : contacts)
    {
        file << c.name << "|"
             << c.phone << "|"
             << c.email << "\n";
    }


    file.close();
}


void loadContacts()
{
    ifstream file("contacts.txt");
    string line;


    while (getline(file, line))
    {
        size_t first = line.find('|');
        size_t second = line.find('|', first + 1);


        if (first == string::npos ||
            second == string::npos)
            continue;


        Contact c;
        c.name = line.substr(0, first);
        c.phone = line.substr(first + 1,
                              second - first - 1);
        c.email = line.substr(second + 1);


        contacts.push_back(c);
    }


    file.close();
}


string toLowerCase(string value)
{
    transform(value.begin(), value.end(),
              value.begin(),
              [](unsigned char ch)
              {
                  return static_cast<char>(tolower(ch));
              });


    return value;
}


bool validPhone(string phone)
{
    if (phone.length() != 10)
        return false;


    for (char ch : phone)
    {
        if (!isdigit(static_cast<unsigned char>(ch)))
            return false;
    }


    return true;
}


void addContact()
{
    Contact c;


    cin.ignore(numeric_limits<streamsize>::max(), '\n');


    cout << "\nEnter name: ";
    getline(cin, c.name);


    if (c.name.empty())
    {
        cout << "Name cannot be empty!\n";
        return;
    }


    cout << "Enter phone number: ";
    getline(cin, c.phone);


    if (!validPhone(c.phone))
    {
        cout << "Phone number must contain exactly 10 digits!\n";
        return;
    }


    for (const auto &existing : contacts)
    {
        if (existing.phone == c.phone)
        {
            cout << "Phone number already exists!\n";
            return;
        }
    }


    cout << "Enter email: ";
    getline(cin, c.email);


    contacts.push_back(c);


    sort(contacts.begin(), contacts.end(),
         [](const Contact &a, const Contact &b)
         {
             return toLowerCase(a.name) <
                    toLowerCase(b.name);
         });


    saveContacts();


    cout << "Contact added successfully!\n";
}


void viewContacts()
{
    if (contacts.empty())
    {
        cout << "\nNo contacts found!\n";
        return;
    }


    sort(contacts.begin(), contacts.end(),
         [](const Contact &a, const Contact &b)
         {
             return toLowerCase(a.name) <
                    toLowerCase(b.name);
         });


    cout << "\n========== CONTACT LIST ==========\n";
    cout << "Name\t\tPhone\t\tEmail\n";
    cout << "-----------------------------------------------\n";


    for (const auto &c : contacts)
    {
        cout << c.name << "\t\t"
             << c.phone << "\t"
             << c.email << "\n";
    }
}


void searchContact()
{
    string key;


    cin.ignore(numeric_limits<streamsize>::max(), '\n');


    cout << "\nEnter name or phone to search: ";
    getline(cin, key);


    string searchKey = toLowerCase(key);
    bool found = false;


    for (const auto &c : contacts)
    {
        if (toLowerCase(c.name).find(searchKey)
                != string::npos ||
            c.phone.find(key) != string::npos)
        {
            cout << "\nContact Found!\n";
            cout << "Name: " << c.name << "\n";
            cout << "Phone: " << c.phone << "\n";
            cout << "Email: " << c.email << "\n";


            found = true;
        }
    }


    if (!found)
        cout << "Contact not found!\n";
}


void deleteContact()
{
    string phone;


    cout << "\nEnter phone number of contact to delete: ";
    cin >> phone;


    for (auto it = contacts.begin();
         it != contacts.end(); ++it)
    {
        if (it->phone == phone)
        {
            char confirm;


            cout << "Contact: " << it->name << "\n";
            cout << "Are you sure you want to delete? (Y/N): ";
            cin >> confirm;


            if (confirm == 'Y' || confirm == 'y')
            {
                contacts.erase(it);
                saveContacts();
                cout << "Contact deleted successfully!\n";
            }
            else
            {
                cout << "Deletion cancelled.\n";
            }


            return;
        }
    }


    cout << "Contact not found!\n";
}


int main()
{
    loadContacts();


    int choice;


    do
    {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";


        cout << "\nEnter your choice: ";
        cin >> choice;


        switch (choice)
        {
            case 1:
                addContact();
                break;


            case 2:
                viewContacts();
                break;


            case 3:
                searchContact();
                break;


            case 4:
                deleteContact();
                break;


            case 5:
                saveContacts();
                cout << "Thank you for using Contact Management System!\n";
                break;


            default:
                cout << "Invalid choice! Please try again.\n";
        }


    } while (choice != 5);


    return 0;
}