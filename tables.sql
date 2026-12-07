PRAGMA foreign_keys = ON;

CREATE TABLE Customers (
    CustomerID INTEGER PRIMARY KEY,
    FirstName TEXT NOT NULL,
    LastName TEXT NOT NULL,
    Email TEXT UNIQUE NOT NULL,
    PhoneNumber TEXT,
    CreatedAt DATETIME DEFAULT CURRENT_TIMESTAMP,
    ShippingAddress TEXT
);

CREATE TABLE Orders (
    OrderID INTEGER PRIMARY KEY,
    CustomerID INTEGER NOT NULL,
    OrderDate DATETIME DEFAULT CURRENT_TIMESTAMP,
    TotalAmount REAL NOT NULL,
    OrderStatus TEXT DEFAULT 'Pending',
    FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID) 
);

CREATE TABLE Shipments (
    ShipmentID INTEGER PRIMARY KEY,
    OrderID INTEGER NOT NULL,
    ShipmentDate DATETIME DEFAULT CURRENT_TIMESTAMP,
    DeliveryDate DATETIME,
    DeliveryStatus TEXT DEFAULT 'In Transit',
    TrackingNumber TEXT UNIQUE NOT NULL,
    FOREIGN KEY (OrderID) REFERENCES Orders(OrderID)
);

CREATE TABLE Historical_Eras (
    EraID INTEGER PRIMARY KEY,
    EraName TEXT NOT NULL,
    StartYear INTEGER NOT NULL,
    EndYear INTEGER NOT NULL,
    Description TEXT NOT NULL
);

CREATE TABLE Books (
    BookID INTEGER PRIMARY KEY,
    Title TEXT NOT NULL,
    Author TEXT NOT NULL,
    Price REAL NOT NULL,
    Description TEXT NOT NULL,
    AvailabilityStatus TEXT NOT NULL,
    PublicationYear INTEGER NOT NULL,
    Genre TEXT NOT NULL,
    EraID INTEGER NOT NULL,
    FOREIGN KEY (EraID) REFERENCES Historical_Eras(EraID)
);

CREATE TABLE OrderItems (
    OrderItemID INTEGER PRIMARY KEY,
    OrderID INTEGER NOT NULL,
    BookID INTEGER NOT NULL,
    Quantity INTEGER NOT NULL,
    UnitPrice REAL NOT NULL,
    FOREIGN KEY (OrderID) REFERENCES Orders(OrderID),
    FOREIGN KEY (BookID) REFERENCES Books(BookID)
);

