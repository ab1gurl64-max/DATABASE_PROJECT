PRAGMA foreign_keys = ON;

--Customers 
INSERT INTO Customers (FirstName, LastName, Email, PhoneNumber, ShippingAddress) VALUES
('John', 'Doe', 'john.doe@example.com', '123-456-7890', '123 Main St, City, State 12345'),
('Jane', 'Smith', 'jane.smith@example.com', '098-765-4321', '456 Oak Ave, Town, State 67890'),
('Alice', 'Johnson', 'alice.johnson@example.com', '555-1234', '789 Pine Rd, Village, State 54321'),
('Bob', 'Williams', 'bob.williams@example.com', '555-5678', '321 Elm St, City, State 98765'),
('Charlie', 'Brown', 'charlie.brown@example.com', '555-9012', '654 Maple Dr, Town, State 13579');

INSERT INTO Orders (CustomerID, OrderDate, TotalAmount, OrderStatus) VALUES
(1, '2024-01-15 10:30:00', 59.99, 'Pending'),
(2, '2024-01-16 14:45:00', 29.99, 'Shipped'),
(3, '2024-01-17 09:20:00', 19.99, 'Delivered'),
(4, '2024-01-18 11:10:00', 49.99, 'Pending'),
(5, '2024-01-19 15:55:00', 39.99, 'Cancelled');

INSERT INTO Shipments (OrderID, ShipmentDate, DeliveryDate, DeliveryStatus, TrackingNumber) VALUES
(1, '2024-01-16 12:00:00', '2024-01-20 15:30:00', 'Delivered', 'TRACK123456'),
(2, '2024-01-17 10:15:00', NULL, 'In Transit', 'TRACK654321'),
(3, '2024-01-18 14:30:00', '2024-01-22 11:45:00', 'Delivered', 'TRACK987654'),
(4, '2024-01-19 09:50:00', NULL, 'In Transit', 'TRACK321987'),
(5, '2024-01-20 13:25:00', NULL, 'Pending', 'TRACK456789');

INSERT INTO Historical_Eras (EraName, StartYear, EndYear, Description) VALUES
('Renaissance', 1300, 1600, 'A period of great cultural and artistic achievement in Europe.'),
('Industrial Revolution', 1760, 1840, 'A period of major industrialization and technological advancement.'),
('Victorian Era', 1837, 1901, 'The period of Queen Victoria''s reign in the United Kingdom.'),
('Roaring Twenties', 1920, 1929, 'A decade of economic prosperity and cultural change in the United States.'),
('Digital Age', 1970, 2024, 'The era characterized by the rise of digital technology and the internet.');

INSERT INTO Books (Title, Author, Price, Description, AvailabilityStatus, PublicationYear, Genre, EraID) VALUES
('The Great Gatsby', 'F. Scott Fitzgerald', 10.99, 'A novel set in the Roaring Twenties.', 'Available', 1925, 'Fiction', 4),
('1984', 'George Orwell', 8.99, 'A dystopian novel about totalitarianism.', 'Available', 1949, 'Dystopian', 5),
('Pride and Prejudice', 'Jane Austen', 12.99, 'A classic romance novel.', 'Out of Stock', 1813, 'Romance', 3),
('To Kill a Mockingbird', 'Harper Lee', 9.99, 'A novel about racial injustice in the Deep South.', 'Available', 1960, 'Fiction', 5),
('The Catcher in the Rye', 'J.D. Salinger', 11.99, 'A story about teenage rebellion and alienation.', 'Available', 1951, 'Fiction', 5);

INSERT INTO OrderItems (OrderID, BookID, Quantity, UnitPrice) VALUES
(1, 1, 2, 10.99),
(1, 2, 1, 8.99),
(2, 3, 1, 12.99),
(3, 4, 3, 9.99),
(4, 5, 2, 11.99);