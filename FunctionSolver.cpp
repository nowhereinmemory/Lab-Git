#include <iostream>
#include <iomanip>
#include <fstream>
#include <cmath>
#include <cctype>
#include <string>
#include <vector>
#include <limits>
using namespace std;

struct Params
{
    int n;
    double a, b, h;
};

struct Point
{
    double x, y;
};


void checkValidInput(istream& in)
{
    if (in.fail())
        throw "Incorrect input";
    int next = in.peek();
    if (next != EOF && !isspace(next))
        throw "Incorrect input";
}

void checkValidParams(int n)
{
    if (n < 3)
        throw "Input correct data: n must be >= 3";
}

void checkValidInterval(double a, double b, double h)
{
    if (a > b)
        throw "Input correct data: a must be <= b";
    if (h <= 0)
        throw "Input correct data: h must be > 0";
}

double calculate(int n, double x)
{
    double y = 0;
    if (x <= 0)
    {
        for (int i = 2; i <= n - 1; i++)
            y += (x - 1) / i;
    }
    else
    {
        for (int i = 0; i <= n - 1; i++)
            for (int j = 0; j <= i; j++)
                y += (i + 1) / (j + x);
    }
    return y;
}

double getPoint(double a, double h, int k)
{
    double x = a + k * h;
    if (fabs(x) < h * 1e-9)
        x = 0;
    return x;
}

template <typename T>
T readValue(const char* prompt)
{
    T value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        try
        {
            checkValidInput(cin);
            return value;
        }
        catch (const char* ex)
        {
            if (cin.eof())
                throw;
            cout << ex << ", try again" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

Params inputParams()
{
    Params p;
    p.n = readValue<int>("Input n>=3, n=");
    checkValidParams(p.n);
    p.a = readValue<double>("Input a=");
    p.b = readValue<double>("Input b=");
    p.h = readValue<double>("Input step h=");
    checkValidInterval(p.a, p.b, p.h);
    return p;
}

Params loadParams(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin)
        throw "Cannot open input file";
    Params p;
    fin >> p.n;
    checkValidInput(fin);
    fin >> p.a;
    checkValidInput(fin);
    fin >> p.b;
    checkValidInput(fin);
    fin >> p.h;
    checkValidInput(fin);
    checkValidParams(p.n);
    checkValidInterval(p.a, p.b, p.h);
    return p;
}

vector<Point> calculateTable(const Params& p)
{
    vector<Point> table;
    int steps = (int)floor((p.b - p.a) / p.h + 1e-9);
    for (int k = 0; k <= steps; k++)
    {
        double x = getPoint(p.a, p.h, k);
        table.push_back({ x, calculate(p.n, x) });
    }
    return table;
}

void printTable(ostream& out, const Params& p, const vector<Point>& table)
{
    Point minP = table[0], maxP = table[0];
    out << "n = " << p.n << ", [" << p.a << "; " << p.b << "], h = " << p.h << endl;
    out << setw(10) << "x" << setw(14) << "y" << endl;
    for (const Point& t : table)
    {
        out << setw(10) << t.x << setw(14) << t.y << endl;
        if (t.y < minP.y) minP = t;
        if (t.y > maxP.y) maxP = t;
    }
    out << "min y = " << minP.y << " at x = " << minP.x << endl;
    out << "max y = " << maxP.y << " at x = " << maxP.x << endl;
}

void saveTable(const Params& p, const vector<Point>& table)
{
    char answer = readValue<char>("Save results to file? (y/n): ");
    if (answer != 'y' && answer != 'Y')
        return;
    string fileName = readValue<string>("Output file name: ");
    ofstream fout(fileName, ios::app);
    if (!fout)
        throw "Cannot open output file";
    printTable(fout, p, table);
    fout << endl;
    cout << "Results are saved to " << fileName << endl;
}

void processTable(const Params& p)
{
    vector<Point> table = calculateTable(p);
    printTable(cout, p, table);
    saveTable(p, table);
}

int main()
{
    while (true)
    {
        try
        {
            cout << endl
                 << "1 - Calculate y for one x" << endl
                 << "2 - Calculate y on [a, b] (keyboard)" << endl
                 << "3 - Calculate y on [a, b] (parameters from file)" << endl
                 << "0 - Exit" << endl;
            int choice = readValue<int>("Select menu item: ");
            if (choice == 0)
                return 0;
            else if (choice == 1)
            {
                int n = readValue<int>("Input n>=3, n=");
                checkValidParams(n);
                double x = readValue<double>("Input x=");
                cout << "x= " << x << ";  y= " << calculate(n, x) << endl;
            }
            else if (choice == 2)
                processTable(inputParams());
            else if (choice == 3)
                processTable(loadParams(readValue<string>("Input file name: ")));
            else
                cout << "Unknown menu item" << endl;
        }
        catch (const char* ex)
        {
            cout << ex << endl;
            if (cin.eof())
                return -1;
        }
    }
}
