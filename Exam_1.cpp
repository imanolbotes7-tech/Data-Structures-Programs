#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void gotoxy(int x, int y)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void pauseScreen(int x, int y)
{
	gotoxy(x, y);
	cout << "Press Enter to continue...";
	cin.sync();
	string dummy;
	getline(cin >> ws, dummy);
}

struct Product
{
	int id;
	string name;
	double price;
	int quantity;
};

class ProductCatalog
{
private:
	Product* items;
	int capacity;
	int count;

	void resize()
	{
		int newCapacity = capacity * 2;
		Product* newItems = new Product[newCapacity];

		for (int i = 0; i < count; ++i)
		{
			newItems[i] = items[i];
		}

		delete[] items;
		items = newItems;
		capacity = newCapacity;
	}

public:
	ProductCatalog()
		: items(new Product[4]), capacity(4), count(0)
	{
	}

	~ProductCatalog()
	{
		delete[] items;
	}

	ProductCatalog(const ProductCatalog&) = delete;
	ProductCatalog& operator=(const ProductCatalog&) = delete;

	bool insertSorted(const Product& p)
	{
		if (binarySearchById(p.id) != -1)
		{
			return false;
		}

		if (count == capacity)
		{
			resize();
		}

		int insertionIndex = 0;
		while (insertionIndex < count && items[insertionIndex].id < p.id)
		{
			++insertionIndex;
		}

		for (int i = count; i > insertionIndex; --i)
		{
			items[i] = items[i - 1];
		}

		items[insertionIndex] = p;
		++count;
		return true;
	}

	int binarySearchById(int id) const
	{
		int first = 0;
		int last = count - 1;

		while (first <= last)
		{
			int middle = first + (last - first) / 2;

			if (items[middle].id == id)
			{
				return middle;
			}

			if (items[middle].id < id)
			{
				first = middle + 1;
			}
			else
			{
				last = middle - 1;
			}
		}

		return -1;
	}

	int linearSearchByName(const string& name) const
	{
		for (int i = 0; i < count; ++i)
		{
			if (items[i].name == name)
			{
				return i;
			}
		}

		return -1;
	}

	const Product& getProductAt(int index) const
	{
		return items[index];
	}

	int getCount() const
	{
		return count;
	}

	int getCapacity() const
	{
		return capacity;
	}
};

void clearBadInput()
{
	cin.clear();
	string discard;
	getline(cin, discard);
}

void waitForEnter(int x, int y)
{
	gotoxy(x, y);
	cout << "Press Enter to return to menu...";
	string temp;
	getline(cin, temp);
}

void viewSortedCatalog(const ProductCatalog& catalog)
{
	system("cls");
	gotoxy(10, 2);
	cout << "===== Sorted Product Catalog =====";

	if (catalog.getCount() == 0)
	{
		gotoxy(10, 4);
		cout << "Catalog is empty.";
		waitForEnter(10, 6);
		return;
	}

	int row = 4;
	for (int i = 0; i < catalog.getCount(); ++i)
	{
		const Product& product = catalog.getProductAt(i);
		gotoxy(10, row++);
		cout << "ID: " << product.id
			<< " | Name: " << product.name
			<< " | Price: $" << product.price
			<< " | Qty: " << product.quantity;
	}

	waitForEnter(10, row + 1);
}

void menu(ProductCatalog& catalog)
{
	int choice = 0;

	do
	{
		system("cls");
		gotoxy(10, 2);  cout << "===== Product Catalog Menu =====";
		gotoxy(10, 4);  cout << "1. Insert product";
		gotoxy(10, 5);  cout << "2. View sorted catalog";
		gotoxy(10, 6);  cout << "3. Binary search by ID";
		gotoxy(10, 7);  cout << "4. Linear search by name";
		gotoxy(10, 8);  cout << "5. Exit";
		gotoxy(10, 10); cout << "Enter your choice: ";

		if (!(cin >> choice))
		{
			clearBadInput();
			gotoxy(10, 12);
			cout << "Invalid input. Please enter 1-5.";
			waitForEnter(10, 13);
			continue;
		}
		clearBadInput(); // Consume leftover newline

		switch (choice)
		{
		case 1:
		{
			system("cls");
			gotoxy(10, 2); cout << "===== Insert New Product =====";

			Product product;
			gotoxy(10, 4); cout << "Enter product ID: ";
			if (!(cin >> product.id))
			{
				clearBadInput();
				gotoxy(10, 6); cout << "Invalid ID.";
				waitForEnter(10, 8);
				break;
			}
			clearBadInput();

			gotoxy(10, 5); cout << "Enter product name: ";
			getline(cin, product.name);

			gotoxy(10, 6); cout << "Enter product price: $";
			if (!(cin >> product.price) || product.price < 0)
			{
				clearBadInput();
				gotoxy(10, 8); cout << "Invalid price.";
				waitForEnter(10, 10);
				break;
			}
			clearBadInput();

			gotoxy(10, 7); cout << "Enter product quantity: ";
			if (!(cin >> product.quantity) || product.quantity < 0)
			{
				clearBadInput();
				gotoxy(10, 9); cout << "Invalid quantity.";
				waitForEnter(10, 11);
				break;
			}
			clearBadInput();

			int oldCap = catalog.getCapacity();
			gotoxy(10, 9);
			if (catalog.insertSorted(product))
			{
				cout << "Product inserted successfully!";
				if (catalog.getCapacity() > oldCap)
				{
					gotoxy(10, 10);
					cout << "[Array resized from " << oldCap << " to " << catalog.getCapacity() << "]";
				}
			}
			else
			{
				cout << "Error: Product ID " << product.id << " already exists.";
			}

			waitForEnter(10, 12);
			break;
		}
		case 2:
			viewSortedCatalog(catalog);
			break;
		case 3:
		{
			system("cls");
			gotoxy(10, 2); cout << "===== Binary Search by ID =====";

			int id;
			gotoxy(10, 4); cout << "Enter ID to search for: ";
			if (!(cin >> id))
			{
				clearBadInput();
				gotoxy(10, 6); cout << "Invalid ID.";
				waitForEnter(10, 8);
				break;
			}
			clearBadInput();

			int index = catalog.binarySearchById(id);
			gotoxy(10, 6);
			if (index == -1)
			{
				cout << "Product not found (-1).";
			}
			else
			{
				const Product& product = catalog.getProductAt(index);
				cout << "Found at index " << index << ": " << product.name
					<< " ($" << product.price << ", Qty: " << product.quantity << ")";
			}

			waitForEnter(10, 8);
			break;
		}
		case 4:
		{
			system("cls");
			gotoxy(10, 2); cout << "===== Linear Search by Name =====";

			string name;
			gotoxy(10, 4); cout << "Enter name to search for: ";
			getline(cin, name);

			int index = catalog.linearSearchByName(name);
			gotoxy(10, 6);
			if (index == -1)
			{
				cout << "Product not found (-1).";
			}
			else
			{
				const Product& product = catalog.getProductAt(index);
				cout << "Found at index " << index << ": ID " << product.id
					<< " ($" << product.price << ", Qty: " << product.quantity << ")";
			}

			waitForEnter(10, 8);
			break;
		}
		case 5:
			system("cls");
			gotoxy(10, 2);
			cout << "Exiting program..." << endl;
			break;
		default:
			gotoxy(10, 12);
			cout << "Invalid option. Please choose 1-5.";
			waitForEnter(10, 13);
		}
	} while (choice != 5);
}

int main()
{
	ProductCatalog catalog;
	menu(catalog);
	return 0;
}