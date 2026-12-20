/*
* Program name: main.cpp
* Author: Abigail Huijon
* Date last updated: 12/18/2026
* Purpose: Connects to the Literary Time Machine database
*          and allows users to manage and retrieve data.
*/

#include <iostream>
#include <string>
#include <climits>
#include "sqlite3.h"

using namespace std;

int displaymenu() {
    //display the main menu and handle user choices
    cout << "Please select an option (-1 to exit): " << endl;
    cout << endl << "1. Add Records " << endl;
    cout << "2. Update Records " << endl;
    cout << "3. Delete Records " << endl;
    cout << "4. Create a New Order (Transaction) " << endl;
    cout << "5. View Books and Historical Eras " << endl;
    cout << "6. View Customer Order History " << endl;
    cout << endl << "Enter your choice: " << endl;

    int choice = 0;
    cin >> choice;

    while ((!cin || choice < 1 || choice > 6) && choice != -1)
	{
		if (!cin)
		{
			cin.clear();
			cin.ignore(INT_MAX, '\n');
		}
		    cout << "That is not a valid choice." << endl << endl;
	
    cout << "Please select an option (-1 to exit): " << endl;
    cout << endl << "1. Add Records " << endl;
    cout << "2. Update Records " << endl;
    cout << "3. Delete Records " << endl;
    cout << "4. Create a New Order (Transaction) " << endl;
    cout << "5. View Books and Historical Eras " << endl;
    cout << "6. View Customer Order History " << endl;
    cout << endl << "Enter your choice: " << endl;
	cin >> choice;
	}
	return choice;
}

void addCustomer(sqlite3 *db) {

    string firstName;
    string lastName;
    string email;
    string phone;
    string shippingAddress;

    cout << "Enter customer's first name: ";
    cin >> firstName;

    cout << "Enter customer's last name: ";
    cin >> lastName;

    cout << "Enter customer's email: ";
    cin >> email;

    cout << "Enter customer's phone number: ";
    cin >> phone;

    cin.ignore(INT_MAX, '\n');

    cout << "Enter customer's shipping address: ";
    getline(cin, shippingAddress);

    string customerInsertion = "INSERT into Customers "
                                "(FirstName, LastName, Email, PhoneNumber, ShippingAddress) "
                                "VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt; //statement pointer to manage the prepared SQL statement

   if (sqlite3_prepare_v2(db, customerInsertion.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   sqlite3_bind_text(stmt, 1, firstName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, lastName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, phone.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, shippingAddress.c_str(), -1, SQLITE_TRANSIENT);

   if (sqlite3_step(stmt) == SQLITE_DONE) {
    cout << "\nCustomer added successfully!" << endl;
   }
   else {
    cout << "Error adding customer: " << sqlite3_errmsg(db) << endl;
   }

   sqlite3_finalize(stmt);
}

void addBook(sqlite3 *db) {
    string title, author, description, availabilityStatus, genre;
    double price;
    int publicationYear;
    int eraID;

    cout << "Enter title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter availability status: ";
    getline(cin, availabilityStatus);

    cout << "Enter genre: ";
    getline(cin, genre);

    cout << "Enter price: ";
    cin >> price;

    cout << "Enter publicationYear: ";
    cin >> publicationYear;

    cout << "Enter era ID: ";
    cin >> eraID;

    cin.ignore(INT_MAX, '\n');

    cout << "Enter description: ";
    getline(cin, description);


    string bookInsertion = "INSERT into Books "
                                "(Title, Author, Price, Description, AvailabilityStatus, PublicationYear, Genre, EraID) "
                                "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, bookInsertion.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, author.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_double(stmt, 3, price);
   sqlite3_bind_text(stmt, 4, description.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, availabilityStatus.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 6, publicationYear);
   sqlite3_bind_text(stmt, 7, genre.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 8, eraID);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
    cout << "\nBook added successfully!" << endl;
   }
   else {
    cout << "Error adding book: " << sqlite3_errmsg(db) << endl;
   }

   sqlite3_finalize(stmt);

}

void addMenu(sqlite3 *db) {

    cout << "\nAdd Records" << endl;
    cout << "1. Add Customer" << endl;
    cout << "2. Add Book" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    

    int choice = 0;
    cin >> choice;
    
     while ((!cin || choice < 1 || choice > 2) && choice != -1)
	{
		if (!cin)
		{
			cin.clear();
			cin.ignore(INT_MAX, '\n');
		}
		    cout << "That is not a valid choice." << endl << endl;

        cout << "\nAdd Records" << endl;
        cout << "1. Add Customer" << endl;
        cout << "2. Add Book" << endl;
        cout << "-1. Return to Main Menu" << endl;
        cout << "Enter your choice: ";
        
	cin >> choice;
	}

    if (choice != -1) {
        cin.ignore(INT_MAX, '\n');
    }

    switch (choice)
    {
        case 1:
            addCustomer(db);
            break;
        case 2:
            addBook(db);
            break;
        case -1:
            return;
    }

}


void updateCustomer(sqlite3 *db);
void updateBook(sqlite3 *db);
void updateMenu(sqlite3 *db) {
    
    cout << "\nUpdate Records" << endl;
    cout << "1. Update Customer" << endl;
    cout << "2. Update Book" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice = 0;
    cin >> choice;
    
    while ((!cin || choice < 1 || choice > 2) && choice != -1)
	{
		if (!cin)
		{
			cin.clear();
			cin.ignore(INT_MAX, '\n');
		}
		    cout << "That is not a valid choice." << endl << endl;

        cout << "\nUpdate Records" << endl;
        cout << "1. Update Customer" << endl;
        cout << "2. Update Book" << endl;
        cout << "-1. Return to Main Menu" << endl;
        cout << "Enter your choice: ";
        
	cin >> choice;
	}

    if (choice != -1) {
        cin.ignore(INT_MAX, '\n');
    }

    switch (choice)
    {
        case 1:
            updateCustomer(db);
            break;
        case 2:
            updateBook(db);
            break;
        case -1:
            return;
    }

}

void updateCustomer(sqlite3 *db) {
    int customerID;
    string firstName;
    string lastName;
    string email;
    string phone;
    string shippingAddress;

    cout << "Enter customer's ID: ";
    cin >> customerID;

    cin.ignore(INT_MAX, '\n');

    cout << "Enter customer's first name: ";
    getline(cin, firstName);

    cout << "Enter customer's last name: ";
    getline(cin, lastName);

    cout << "Enter customer's email: ";
    getline(cin, email);

    cout << "Enter customer's phone number: ";
    getline(cin, phone);

    cout << "Enter customer's shipping address: ";
    getline(cin, shippingAddress);

    string customerUpdate = "UPDATE Customers "
                            "SET FirstName = ?, LastName = ?, Email = ?, "
                                "PhoneNumber = ?, ShippingAddress = ? "
                            "WHERE CustomerID = ?;";

    sqlite3_stmt *stmt; //statement pointer to manage the prepared SQL statement

   if (sqlite3_prepare_v2(db, customerUpdate.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   sqlite3_bind_text(stmt, 1, firstName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, lastName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, phone.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, shippingAddress.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 6, customerID);

   if (sqlite3_step(stmt) == SQLITE_DONE) {
    cout << "\nCustomer added successfully!" << endl;
   }
   else {
    cout << "Error adding customer: " << sqlite3_errmsg(db) << endl;
   }

   sqlite3_finalize(stmt);

}

void updateBook(sqlite3 *db) {
    string title, author, description, availabilityStatus, genre;
    double price;
    int publicationYear;
    int eraID;
    int bookID;

    cout << "Enter bookID: ";
    cin >> bookID;

    cin.ignore(INT_MAX, '\n');

    cout << "Enter title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter availability status: ";
    getline(cin, availabilityStatus);

    cout << "Enter genre: ";
    getline(cin, genre);

    cout << "Enter price: ";
    cin >> price;

    cout << "Enter publicationYear: ";
    cin >> publicationYear;

    cout << "Enter era ID: ";
    cin >> eraID;

    cin.ignore(INT_MAX, '\n');

    cout << "Enter description: ";
    getline(cin, description);


    string bookUpdate = "UPDATE Books "
                            "SET Title = ?, Author = ?, AvailabilityStatus = ?, "
                                "Genre = ?, Price = ?, PublicationYear = ?, EraID = ?, Description = ? "
                            "WHERE BookID = ?;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, bookUpdate.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, author.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, availabilityStatus.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, genre.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_double(stmt, 5, price);
   sqlite3_bind_int(stmt, 6, publicationYear);
   sqlite3_bind_int(stmt, 7, eraID);
   sqlite3_bind_text(stmt, 8, description.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 9, bookID);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
    cout << "\nBook updated successfully!" << endl;
   }
   else {
    cout << "Error updating book: " << sqlite3_errmsg(db) << endl;
   }

   sqlite3_finalize(stmt);

}

void deleteShipment(sqlite3 *db) {
    int shipmentID;
    cout << "Enter shipmentID: " << endl;
    cin >> shipmentID;

    string shipmentDelete = "DELETE FROM Shipments "
                            "WHERE ShipmentID = ?;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, shipmentDelete.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
    }

    sqlite3_bind_int(stmt, 1, shipmentID);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "\nShipment deleted successfully!" << endl;
    }
    else {
        cout << "Error deleting shipment: " << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);
}

void deleteMenu(sqlite3 *db) {
    cout << "\nDelete Records" << endl;
    cout << "1. Delete Shipment" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice = 0;
    cin >> choice;
    
    while ((!cin || choice != 1) && choice != -1)
	{
		if (!cin)
		{
			cin.clear();
			cin.ignore(INT_MAX, '\n');
		}
		    cout << "That is not a valid choice." << endl << endl;

        cout << "\nDelete Records" << endl;
        cout << "1. Delete Shipment" << endl;
        cout << "-1. Return to Main Menu" << endl;
        cout << "Enter your choice: ";
        
	cin >> choice;
    }

     if (choice != -1) {
        cin.ignore(INT_MAX, '\n');
    }

    switch (choice)
    {
        case 1:
            deleteShipment(db);
            break;
        case -1:
            return;
    }
}

void createOrder(sqlite3 *db) {
    int customerID, orderID, bookID, quantity;
    double totalAmount, unitPrice;

    //asking for order information
    cout << "Enter customer's ID: ";
    cin >> customerID;

    cout << "Enter book's ID: ";
    cin >> bookID;

    cout << "Enter quantity: ";
    cin >> quantity;

    if (customerID <= 0 || bookID <= 0 || quantity <= 0) {
        cout << "Please enter valid IDs and a quantity greater than zero." << endl;
        return;
    }

   if (sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, NULL) != SQLITE_OK) {
        cout << "Error starting transaction: " << sqlite3_errmsg(db) << endl;
        return;
   }

   string getPrice = "SELECT Price FROM Books WHERE BookID = ?;";

   sqlite3_stmt *stmt;

   if (sqlite3_prepare_v2(db, getPrice.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
		return;
   }

   sqlite3_bind_int(stmt, 1, bookID);

   if (sqlite3_step(stmt) == SQLITE_ROW) {
        unitPrice = sqlite3_column_double(stmt,0);
   }
   else {
        cout << "Error: Book not found: " << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
   }

   sqlite3_finalize(stmt);

   string insertOrder = "INSERT INTO Orders (CustomerID, TotalAmount, OrderStatus) "
                        "VALUES (?, ?, ?);";

    if (sqlite3_prepare_v2(db, insertOrder.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "Error creating order: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    sqlite3_bind_int(stmt, 1, customerID);
    sqlite3_bind_double(stmt, 2, 0.0);
    sqlite3_bind_text(stmt, 3, "Pending", -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "\nOrder record created successfully!" << endl;
    }
    else {
        cout << "Error creating order: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    //id of newly created order
    orderID = sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);

    string insertItem = "INSERT INTO OrderItems (OrderID, BookID, Quantity, UnitPrice) "
                    "VALUES (?, ?, ?, ?);";

    if (sqlite3_prepare_v2(db, insertItem.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "Error inserting order item: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    sqlite3_bind_int(stmt, 1, orderID);
    sqlite3_bind_int(stmt, 2, bookID);
    sqlite3_bind_int(stmt, 3, quantity);
    sqlite3_bind_double(stmt, 4, unitPrice);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "\nOrder item inserted successfully!" <<  endl;
    }
    else {
        cout << "Error inserting order item: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    sqlite3_finalize(stmt);

    totalAmount = quantity * unitPrice;

    string updateTotal = "UPDATE Orders SET TotalAmount = ? WHERE OrderID = ?;";

    if (sqlite3_prepare_v2(db, updateTotal.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "Error updating order total: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    sqlite3_bind_double(stmt, 1, totalAmount);
    sqlite3_bind_int(stmt, 2, orderID);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "\nOrder total updated successfully!" << endl;
    }
    else {
        cout << "Error updating order total: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    sqlite3_finalize(stmt);

    if (sqlite3_exec(db, "COMMIT;", NULL, NULL, NULL) != SQLITE_OK) {
        cout << "Error committing transaction: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    cout << "\nOrder created successfully!" << endl;

}


void viewBooksAndEras(sqlite3 *db) {
    string bookQuery = "SELECT Books.Title, Books.Author, Books.Price, "
                        "Historical_Eras.EraName "
                        "FROM Books "
                        "JOIN Historical_Eras "
                        "ON Books.EraID = Historical_Eras.EraID;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, bookQuery.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        string title;
        string author;
        double price;
        string eraName;

        title = (const char*)sqlite3_column_text(stmt, 0);
        author = (const char*)sqlite3_column_text(stmt, 1);
        price = sqlite3_column_double(stmt, 2);
        eraName = (const char*)sqlite3_column_text(stmt, 3);

        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Price: $" << price << endl;
        cout << "Historical Era: " << eraName << endl;
        cout << "-----------------------------" << endl;
    }

    sqlite3_finalize(stmt);

}

void viewCustomerOrderHistory(sqlite3 *db) {
     string historyQuery = "SELECT Customers.FirstName, Customers.LastName, "
                          "Orders.OrderID, Books.Title, "
                          "OrderItems.Quantity, Orders.TotalAmount "
                          "FROM Customers "
                          "JOIN Orders ON Customers.CustomerID = Orders.CustomerID "
                          "JOIN OrderItems ON Orders.OrderID = OrderItems.OrderID "
                          "JOIN Books ON OrderItems.BookID = Books.BookID "
                          "ORDER BY Orders.OrderID;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, historyQuery.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl;
        return;
    }

     while (sqlite3_step(stmt) == SQLITE_ROW) {

        string firstName;
        string lastName;
        int orderID;
        string title;
        int quantity;
        double totalAmount;

        firstName = (const char*)sqlite3_column_text(stmt, 0);
        lastName = (const char*)sqlite3_column_text(stmt, 1);
        orderID = sqlite3_column_int(stmt, 2);
        title = (const char*)sqlite3_column_text(stmt, 3);
        quantity = sqlite3_column_int(stmt, 4);
        totalAmount = sqlite3_column_double(stmt, 5);

        cout << "Customer: " << firstName << " " << lastName << endl;
        cout << "Order ID: " << orderID << endl;
        cout << "Book: " << title << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Order Total: $" << totalAmount << endl;
        cout << "-----------------------------" << endl;
    }

    sqlite3_finalize(stmt);
}


int main () {
    sqlite3 *mydb; //handle for the database connection

	int rc; 

	rc = sqlite3_open("Literary_Time_Machine.db", &mydb); //open the database connection to the db file
	
	//check if the database connection was successful
	if (rc != SQLITE_OK)
	{
		cout << "Cannot open database: " << sqlite3_errmsg(mydb) << endl;
		sqlite3_close(mydb);
		return 1;
	}
	else {
		cout << "Successfully opened database Literary_Time_Machine.db" << endl;
	}
    cout << "Welcome to the Literary Time Machine" << endl;
    int choice = displaymenu();
    

    while (choice != -1) {
        switch (choice) {
        case 1: 
            addMenu(mydb);
            break;
        case 2:
            updateMenu(mydb);
            break;
        case 3:
            deleteMenu(mydb);
            break;
        case 4:
            createOrder(mydb);
            break;
        case 5:
            viewBooksAndEras(mydb);
            break;
        case 6:
            viewCustomerOrderHistory(mydb);
            break;
        case -1:
            //exit 
            break;
        default: 
            //invalid choice
            break;
        }
        if (choice != -1) {
            cout << "\n\n";
            choice = displaymenu();
        }
    }
    


    sqlite3_close(mydb);
    return 0;
}