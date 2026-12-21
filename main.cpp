/*
* Program name: main.cpp
* Author: Abigail Huijon
* Date last updated: 12/20/2026
* Purpose: Connects to the Literary Time Machine database
*          and allows users to manage and retrieve data.
*/

#include <iostream>
#include <string>
#include <climits>
#include <cctype>
#include "sqlite3.h"

using namespace std;

//displays the main menu and handles the user's menu selection
int displaymenu() {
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

    //checks that the user enters a valid menu choice 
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

//collects customer information and inserts a new customer record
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

    //SQL statement to insert a new customer into the customer table
    string customerInsertion = "INSERT into Customers "
                                "(FirstName, LastName, Email, PhoneNumber, ShippingAddress) "
                                "VALUES (?, ?, ?, ?, ?);";

    //prepares the SQL statement before inserting the customer information
    sqlite3_stmt *stmt; 

   if (sqlite3_prepare_v2(db, customerInsertion.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   //binds the customer information to the SQL statement 
   sqlite3_bind_text(stmt, 1, firstName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, lastName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, phone.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, shippingAddress.c_str(), -1, SQLITE_TRANSIENT);

   //executes the SQL statement and displays the result
   if (sqlite3_step(stmt) == SQLITE_DONE) {
    cout << "\nCustomer added successfully!" << endl;
   }
   else {
    cout << "Error adding customer: " << sqlite3_errmsg(db) << endl;
   }

   //releases the prepard SQL statement 
   sqlite3_finalize(stmt);
}

//collects the book information and inserts a new book record 
void addBook(sqlite3 *db) {
    string title, author, description, availabilityStatus, genre;
    double price;
    int publicationYear;
    int eraID;

    cout << "Enter title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter availability status (Available or Unavailable): ";
    getline(cin, availabilityStatus);

    //converts the availabilty status to uppercase 
    for (int i = 0; i < availabilityStatus.length(); i++) {
        availabilityStatus[i] = toupper(static_cast<unsigned char>(availabilityStatus[i]));
    }

    //checks that the availability status is valid
    while(availabilityStatus != "AVAILABLE" && availabilityStatus != "UNAVAILABLE") {
        cout << "Please enter Available or Unavailable: ";
        getline(cin, availabilityStatus);

        for (int i = 0; i < availabilityStatus.length(); i++) {
            availabilityStatus[i] = toupper(static_cast<unsigned char>(availabilityStatus[i]));
        }
    }

    cout << "Enter genre: ";
    getline(cin, genre);

    cout << "Enter price: ";
    cin >> price;

    //checks that the price is a valid number greater than zero
    if (!cin || price <= 0) {
        cout << "Please enter a valid price greater than zero." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter publicationYear: ";
    cin >> publicationYear;

    //checks that the publication year is entered as a number
    if (!cin) {
        cout << "Please enter a valid publication year." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter era ID: ";
    cin >> eraID;

    //checks that the era ID is a positive number
    if (!cin || eraID <= 0) {
        cout << "Please enter a valid era ID." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cin.ignore(INT_MAX, '\n');

    cout << "Enter description: ";
    getline(cin, description);

    //SQL statement to insert a new book into the Books table
    string bookInsertion = "INSERT into Books "
                                "(Title, Author, Price, Description, AvailabilityStatus, PublicationYear, Genre, EraID) "
                                "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt;

    //prepares the SQL statement before inserting the book information
    if (sqlite3_prepare_v2(db, bookInsertion.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   //binds the book information to the SQL statement
    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, author.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_double(stmt, 3, price);
   sqlite3_bind_text(stmt, 4, description.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, availabilityStatus.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 6, publicationYear);
   sqlite3_bind_text(stmt, 7, genre.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 8, eraID);

   //executes the SQL statement and displays the result
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "\nBook added successfully!" << endl;
    }
    else {
        cout << "Error adding book: " << sqlite3_errmsg(db) << endl;
    }

    //releases the prepared SQL statement
    sqlite3_finalize(stmt);

}

//Displays the add records submenu and calls the functions
void addMenu(sqlite3 *db) {

    cout << "\nAdd Records" << endl;
    cout << "1. Add Customer" << endl;
    cout << "2. Add Book" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    

    int choice = 0;
    cin >> choice;
    
    //checks that the user enters a valid submenu choice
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

    //calls the function selected by the user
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

//collects updated customer information and updates the customer record
void updateCustomer(sqlite3 *db) {
    int customerID;
    string firstName;
    string lastName;
    string email;
    string phone;
    string shippingAddress;

    cout << "Enter customer's ID: ";
    cin >> customerID;

    //checks that the customer ID is a valid positive number
    if (!cin || customerID <= 0) {
        cout << "Please enter a valid customer ID." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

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

    //SQL statement to update the selected customer record
    string customerUpdate = "UPDATE Customers "
                            "SET FirstName = ?, LastName = ?, Email = ?, "
                                "PhoneNumber = ?, ShippingAddress = ? "
                            "WHERE CustomerID = ?;";

    sqlite3_stmt *stmt; //statement pointer to manage the prepared SQL statement

   if (sqlite3_prepare_v2(db, customerUpdate.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   //binds the updated customer information to the SQL statement
   sqlite3_bind_text(stmt, 1, firstName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, lastName.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, phone.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 5, shippingAddress.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 6, customerID);

   //executes the update and checks whether a customer was found
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        if (sqlite3_changes(db) > 0) {
            cout << "\nCustomer updated successfully!" << endl;
        }
        else {
            cout <<  "\nNo customer found with that ID." << endl;
        }
    }
    else {
        cout << "Error updating customer: " << sqlite3_errmsg(db) << endl;
    }

    //releases the prepared SQL statement
   sqlite3_finalize(stmt);

}

//collects updated book information and updates the matching book record
void updateBook(sqlite3 *db) {
    string title, author, description, availabilityStatus, genre;
    double price;
    int publicationYear;
    int eraID;
    int bookID;

    cout << "Enter bookID: ";
    cin >> bookID;

    //checks that the book ID is a valid positive number
    if (!cin || bookID <= 0) {
        cout << "Please enter a valid book ID." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cin.ignore(INT_MAX, '\n');

    cout << "Enter title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter availability status: ";
    getline(cin, availabilityStatus);

    //converts the availability status to uppercase
    for (int i = 0; i < availabilityStatus.length(); i++) {
        availabilityStatus[i] = toupper(static_cast<unsigned char>(availabilityStatus[i]));
    }

    //checks that the availability status is valid
    while (availabilityStatus != "AVAILABLE" && availabilityStatus != "UNAVAILABLE") {
        cout << "Please enter Available or Unavailable: ";
        getline(cin, availabilityStatus);

        for (int i = 0; i < availabilityStatus.length(); i++) {
            availabilityStatus[i] = toupper(static_cast<unsigned char>(availabilityStatus[i]));
        }
    }

    cout << "Enter genre: ";
    getline(cin, genre);

    cout << "Enter price: ";
    cin >> price;

    //checks that the price is a valid number greater than zero
    if (!cin || price <= 0) {
        cout << "Please enter a valid price greater than zero." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter publicationYear: ";
    cin >> publicationYear;

    //checks that the publication year is entered as a number
    if (!cin) {
        cout << "Please enter a valid publication year." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter era ID: ";
    cin >> eraID;

    //checks that the era ID is a positive number
    if (!cin || eraID <= 0) {
        cout << "Please enter a valid era ID." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cin.ignore(INT_MAX, '\n');

    cout << "Enter description: ";
    getline(cin, description);

    //SQL statement to update the selected book record
    string bookUpdate = "UPDATE Books "
                            "SET Title = ?, Author = ?, AvailabilityStatus = ?, "
                                "Genre = ?, Price = ?, PublicationYear = ?, EraID = ?, Description = ? "
                            "WHERE BookID = ?;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, bookUpdate.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
   }

   //binds the updated book information to SQL statement
    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 2, author.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 3, availabilityStatus.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_text(stmt, 4, genre.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_double(stmt, 5, price);
   sqlite3_bind_int(stmt, 6, publicationYear);
   sqlite3_bind_int(stmt, 7, eraID);
   sqlite3_bind_text(stmt, 8, description.c_str(), -1, SQLITE_TRANSIENT);
   sqlite3_bind_int(stmt, 9, bookID);

   //executes the update and checks whether a book was found
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        if (sqlite3_changes(db) > 0) {
            cout << "\nBook updated successfully!" << endl;
        }
        else {
            cout << "\nNo book found with that ID." << endl;
        }
    }
    else {
        cout << "Error updating book: " << sqlite3_errmsg(db) << endl;
    }

    //releases the prepared SQL statement
   sqlite3_finalize(stmt);

}

//displays the update records submenu and calls the selected function
void updateMenu(sqlite3 *db) {
    
    cout << "\nUpdate Records" << endl;
    cout << "1. Update Customer" << endl;
    cout << "2. Update Book" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice = 0;
    cin >> choice;
    
    //checks that the user enters a valid submenu choice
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

    //calls the function selected by the user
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

//deletes a shipment record using the shipment ID entered by the user
void deleteShipment(sqlite3 *db) {
    int shipmentID;
    cout << "Enter shipmentID: " << endl;
    cin >> shipmentID;

    //checks that the shipment ID is a valid positive number
    if (!cin || shipmentID <= 0) {
        cout << "Please enter a valid shipment ID." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    //SQL statement to delete the selected shipment record
    string shipmentDelete = "DELETE FROM Shipments "
                            "WHERE ShipmentID = ?;";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, shipmentDelete.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
		return;
    }

    sqlite3_bind_int(stmt, 1, shipmentID);

    //executes the deletion and checks whether a shipment was found
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        if(sqlite3_changes(db) > 0) {
            cout << "\nShipment deleted successfully!" << endl;
        }
        else {
            cout << "\nNo shipment found with that ID." << endl;
        }
    }
    else {
        cout << "Error deleting shipment: " << sqlite3_errmsg(db) << endl;
    }

    //releases the prepared SQL statement
    sqlite3_finalize(stmt);
}

//Displays the delete records submenu and calls the selected function
void deleteMenu(sqlite3 *db) {
    cout << "\nDelete Records" << endl;
    cout << "1. Delete Shipment" << endl;
    cout << "-1. Return to Main Menu" << endl;
    cout << "Enter your choice: ";

    int choice = 0;
    cin >> choice;
    
    //checks that the user enters a valid submenu choice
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

    //calls the function selected by the user
    switch (choice)
    {
        case 1:
            deleteShipment(db);
            break;
        case -1:
            return;
    }
}

//creates a new customer order using a database transaction
void createOrder(sqlite3 *db) {
    int customerID, orderID, bookID, quantity;
    double totalAmount, unitPrice;

    //Collects the customer ID, book ID, and quantity for the new order
    cout << "Enter customer's ID: ";
    cin >> customerID;

    if(!cin) {
        cout << "Invalid input. Please enter a number." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }


    cout << "Enter book's ID: ";
    cin >> bookID;

    if(!cin) {
        cout << "Invalid input. Please enter a number." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter quantity: ";
    cin >> quantity;

    if(!cin) {
        cout << "Invalid input. Please enter a number." << endl;
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    //checks that the IDs and quantity are positive numbers
    if (customerID <= 0 || bookID <= 0 || quantity <= 0) {
        cout << "Please enter valid IDs and a quantity greater than zero." << endl;
        return;
    }

    //starts a transaction so all order operations can be completed together
   if (sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, NULL) != SQLITE_OK) {
        cout << "Error starting transaction: " << sqlite3_errmsg(db) << endl;
        return;
   }

   //retrieves the price of the selected book from the Books table
   string getPrice = "SELECT Price FROM Books WHERE BookID = ?;";

   sqlite3_stmt *stmt;

   if (sqlite3_prepare_v2(db, getPrice.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "There was an error: " << sqlite3_errmsg(db) << endl; 
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
		return;
   }

   sqlite3_bind_int(stmt, 1, bookID);

   //stores the book price or cancels the transaction if the book does not exist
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

   //inserts a new order into the Orders table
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

    //Retrieves the ID of the newly created order
    orderID = sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);


    //inserts the selected book and quantity into the OrderItems table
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

    //calculates the order total using the book price and quantity
    totalAmount = quantity * unitPrice;

    //updates the order record with the calculated total amount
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

    //saves all database changes after the order operation succeed
    if (sqlite3_exec(db, "COMMIT;", NULL, NULL, NULL) != SQLITE_OK) {
        cout << "Error committing transaction: " << sqlite3_errmsg(db) << endl;
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        return;
    }

    cout << "\nOrder created successfully!" << endl;

}

//displays book information and its associated historical era using an INNER JOIN
void viewBooksAndEras(sqlite3 *db) {
    //retrieves book information together with the matching historical era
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

    //processes and displays each book returned by the query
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

    //releases the prepared SQL statement
    sqlite3_finalize(stmt);

}

//displays customer order history using multiple INNER JOIN operations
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

    //processes and displays each order item returned by the query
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

//opens the database connection, enables foreign keys, and runs the main program menu
int main () {
    sqlite3 *mydb; //handle for the database connection

	int rc; 

    //opens the literary time machine database file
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
    //enables foreign key enforcement to prevent references to nonexistent records
    sqlite3_exec(mydb, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);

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
    
    //closes the database connection before the program exits
    sqlite3_close(mydb);
    return 0;
}