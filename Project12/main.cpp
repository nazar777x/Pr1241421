
#include <iostream>
#include <fstream>
using namespace std;

const char* FILENAME = "D://PointDatabase.txt";

struct Point
{
    int x;
    int y;
    int z;

    void Fill()
    {
        cout << "Enter X: "; cin >> x;
        cout << "Enter Y: "; cin >> y;
        cout << "Enter Z: "; cin >> z;
    }

    void Show()
    {
        cout << "X: " << x << ". Y: "
            << y << ". Z: " << z << endl;
    }

    void SaveToFile()
    {
        ofstream out(FILENAME, ios_base::app);

        out << x;
        out << ":";
        out << y;
        out << ":";
        out << z;
        out << "|";

        out.close();
    }

    void FillFromFile(int xF, int yF, int zF)
    {
        x = xF;
        y = yF;
        z = zF;
    }
};

int Menu()
{
    int choice;

    cout << "1. Add point " << endl;
    cout << "2. Show points " << endl;
    cout << "3. Exit " << endl;

    cin >> choice;

    return choice;
}

enum MENU { ADD = 1, SHOW, EXIT };

void AddPoint(Point*& points, int& size)
{
    Point* temp = new Point[size + 1];

    for (int i = 0; i < size; i++)
    {
        temp[i] = points[i];
    }

    temp[size].Fill();

    delete[] points;
    points = temp;
    size++;

    points[size - 1].SaveToFile();
}

void ShowAll(Point* points, int size)
{
    for (int i = 0; i < size; i++)
    {
        points[i].Show();
    }
}

void ReadFromFile(Point*& points, int& size)
{
    ifstream file_in(FILENAME, ios_base::in);

    if (!file_in.is_open())
    {
        return;
    }

    int x, y, z;
    char separator;

    while (file_in >> x >> separator >> y >> separator >> z >> separator)
    {
        Point read_point;
        read_point.FillFromFile(x, y, z);

        Point* temp = new Point[size + 1];

        for (int i = 0; i < size; i++)
        {
            temp[i] = points[i];
        }

        temp[size] = read_point;

        delete[] points;
        points = temp;
        size++;
    }

    file_in.close();
}

int main()
{
    int size = 0;

    Point* points = new Point[size];

    ReadFromFile(points, size);

    bool isExit = false;
    int choice;

    while (!isExit)
    {
        choice = Menu();

        switch (choice)
        {
        case MENU::ADD:
            AddPoint(points, size);
            break;

        case MENU::SHOW:
            ShowAll(points, size);
            break;

        case MENU::EXIT:
            isExit = true;
            break;

        default:
            cout << "Wrong choice" << endl;
            break;
        }
    }

    delete[] points;
}
